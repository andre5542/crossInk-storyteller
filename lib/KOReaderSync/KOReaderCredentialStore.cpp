#include "KOReaderCredentialStore.h"

#include <Logging.h>
#include <MD5Builder.h>
#include <ObfuscationUtils.h>

#include <string_view>

namespace {
// Default sync server URL. crosspoint-sync speaks the full KOSync protocol, so
// pointing at any other kosync server (e.g. https://sync.koreader.rocks:443)
// still works via the custom server URL setting.
constexpr char DEFAULT_SERVER_URL[] = "https://sync.crosspointreader.com";

// Storyteller's KOSync-compatible server on the local network (its default
// port), used when the server type is Storyteller and no URL is set.
constexpr char STORYTELLER_DEFAULT_SERVER_URL[] = "http://storyteller.local:8001";

// Default before config version 2. Configs saved without a version stamp and an
// empty serverUrl were implicitly syncing here — they get pinned on upgrade.
constexpr char LEGACY_DEFAULT_SERVER_URL[] = "https://sync.koreader.rocks:443";

// Bumped when a change to defaults would alter behavior for existing configs.
constexpr uint8_t CONFIG_VERSION = 3;
}  // namespace

void KOReaderCredentialStore::toJson(JsonDocument& doc) const {
  doc["cfgVersion"] = CONFIG_VERSION;
  // Serialize fields directly: public getters lazy-load and saveToFile() already
  // holds the store mutex. Calling a getter here could recursively load while locked.
  doc["username"] = username;
  doc["password_obf"] = obfuscation::obfuscateToBase64(password);
  doc["serverUrl"] = serverUrl;
  doc["serverType"] = static_cast<uint8_t>(serverType);
  if (!storytellerToken.empty()) doc["token_obf"] = obfuscation::obfuscateToBase64(storytellerToken);
  auto headers = doc["headers"].to<JsonArray>();
  for (const auto& header : customHeaders) {
    auto entry = headers.add<JsonObject>();
    entry["name"] = header.name;
    entry["value_obf"] = obfuscation::obfuscateToBase64(header.value);
  }
  doc["matchMethod"] = static_cast<uint8_t>(matchMethod);
  doc["sendMetadata"] = sendMetadata;
  doc["syncStats"] = syncStats;
  doc["syncClippings"] = syncClippings;
  if (serverSupport != SyncServerSupport::UNKNOWN && !serverSupportUrl.empty()) {
    doc["serverSupport"] = static_cast<uint8_t>(serverSupport);
    doc["serverSupportUrl"] = serverSupportUrl;
  }
  // Older firmware reads only syncBehavior.
  doc["syncBehavior"] = static_cast<uint8_t>(getSyncBehavior());
  doc["syncNewer"] = static_cast<uint8_t>(syncNewer);
  doc["syncOlder"] = static_cast<uint8_t>(syncOlder);
  doc["autoSyncTriggers"] = autoSyncTriggers;
  // Older firmware reads only autoSync (open and close together).
  doc["autoSync"] = (autoSyncTriggers & AUTO_SYNC_OPEN_CLOSE) != 0;
}

bool KOReaderCredentialStore::fromJson(JsonVariantConst doc) {
  std::string user = doc["username"] | "";

  bool needsResave = false;
  obfuscation::DecodeStatus status = obfuscation::DecodeStatus::INVALID;
  std::string pass = obfuscation::deobfuscateFromBase64(doc["password_obf"] | "", &status);
  if (status == obfuscation::DecodeStatus::LEGACY && !pass.empty()) {
    needsResave = true;
  }
  if (status == obfuscation::DecodeStatus::INVALID || status == obfuscation::DecodeStatus::EMPTY || pass.empty()) {
    pass = doc["password"] | "";
    if (!pass.empty()) needsResave = true;
  }
  if (status == obfuscation::DecodeStatus::INVALID && pass.empty()) {
    LOG_ERR("KRS", "Ignoring unreadable KOReader password");
  }

  setCredentials(user, pass);
  setServerUrl(doc["serverUrl"] | "");

  // The default server changed in config v2 (sync.koreader.rocks -> crosspoint-sync).
  // A pre-v2 config with credentials and no explicit URL was actively syncing
  // against the old default — pin that URL so the upgrade doesn't switch servers
  // out from under the user. Fresh setups get the new default.
  const uint8_t cfgVersion = doc["cfgVersion"] | (uint8_t)1;
  if (cfgVersion < 2) {
    if (getServerUrl().empty() && hasCredentials()) {
      LOG_DBG("KRS", "Pre-v2 config used the old default server; pinning %s", LEGACY_DEFAULT_SERVER_URL);
      setServerUrl(LEGACY_DEFAULT_SERVER_URL);
    }
    needsResave = true;  // stamp cfgVersion so this migration runs once
  }

  const auto type = doc["serverType"];
  if (cfgVersion < 3 || type.isNull()) {
    serverType = usesCrossPointSyncServer() ? KOReaderServerType::CROSSPOINT : KOReaderServerType::KOSYNC;
    needsResave = true;
  } else if (type.is<unsigned>() && type.as<unsigned>() < KOREADER_SERVER_TYPE_COUNT) {
    serverType = static_cast<KOReaderServerType>(type.as<unsigned>());
  } else {
    serverType = KOReaderServerType::KOSYNC;
    needsResave = true;
  }
  customHeaders = {};
  size_t headerIndex = 0;
  for (JsonObjectConst entry : doc["headers"].as<JsonArrayConst>()) {
    if (headerIndex == customHeaders.size()) break;
    setCustomHeader(headerIndex++, entry["name"] | "", obfuscation::deobfuscateFromBase64(entry["value_obf"] | ""));
  }

  uint8_t method = doc["matchMethod"] | (uint8_t)0;
  if (method <= static_cast<uint8_t>(DocumentMatchMethod::BINARY)) {
    setMatchMethod(static_cast<DocumentMatchMethod>(method));
  } else {
    LOG_DBG("KRS", "Invalid matchMethod %u in JSON, resetting to FILENAME", method);
    setMatchMethod(DocumentMatchMethod::FILENAME);
  }
  setSendMetadata(doc["sendMetadata"] | usesCrossPointSyncServer());
  setSyncStats(doc["syncStats"] | false);
  setSyncClippings(doc["syncClippings"] | false);
  const uint8_t support = doc["serverSupport"] | (uint8_t)0;
  serverSupportUrl = doc["serverSupportUrl"] | "";
  serverSupport = support <= static_cast<uint8_t>(SyncServerSupport::UNSUPPORTED)
                      ? static_cast<SyncServerSupport>(support)
                      : SyncServerSupport::UNKNOWN;

  const JsonVariantConst newerValue = doc["syncNewer"];
  const JsonVariantConst olderValue = doc["syncOlder"];
  if (!newerValue.isNull() && !olderValue.isNull()) {
    const uint8_t newer = newerValue | static_cast<uint8_t>(KOReaderSyncStrategy::PROMPT);
    const uint8_t older = olderValue | static_cast<uint8_t>(KOReaderSyncStrategy::NEVER);
    if (newer >= KOREADER_SYNC_STRATEGY_COUNT || older >= KOREADER_SYNC_STRATEGY_COUNT) {
      LOG_DBG("KRS", "Invalid sync strategy %u/%u in JSON, resetting", newer, older);
      needsResave = true;
    }
    setSyncNewer(static_cast<KOReaderSyncStrategy>(newer));
    setSyncOlder(static_cast<KOReaderSyncStrategy>(older));
  } else {
    // A file from before the two settings: carry the old choice over.
    const JsonVariantConst behaviorValue = doc["syncBehavior"];
    uint8_t behavior = behaviorValue | static_cast<uint8_t>(KOReaderSyncBehavior::ASK_EVERY_TIME);
    if (behavior > static_cast<uint8_t>(KOReaderSyncBehavior::SMART)) {
      LOG_DBG("KRS", "Invalid syncBehavior %u in JSON, resetting to ASK_EVERY_TIME", behavior);
      behavior = static_cast<uint8_t>(KOReaderSyncBehavior::ASK_EVERY_TIME);
    }
    setSyncBehavior(static_cast<KOReaderSyncBehavior>(behavior));
    needsResave = true;
  }
  // A file from before the triggers: autoSync meant open and close.
  const JsonVariantConst triggers = doc["autoSyncTriggers"];
  if (triggers.is<uint8_t>()) {
    autoSyncTriggers = triggers.as<uint8_t>() & (AUTO_SYNC_OPEN_CLOSE | AUTO_SYNC_WAKE_SLEEP);
  } else {
    autoSyncTriggers = (doc["autoSync"] | false) ? AUTO_SYNC_OPEN_CLOSE : 0;
  }

  // After the URL and type: their setters clear the token.
  storytellerToken = obfuscation::deobfuscateFromBase64(doc["token_obf"] | "");

  if (needsResave) {
    LOG_DBG("KRS", "Resaving KOReader credentials to update format");
    requestResave();
  }

  return true;
}

void KOReaderCredentialStore::setCredentials(const std::string& user, const std::string& pass) {
  ensureLoaded();
  // New credentials replace a linked Storyteller account; the token would
  // otherwise keep winning over them (sync tries the token first).
  if (user != username || pass != password) storytellerToken.clear();
  username = user;
  password = pass;
}

std::string KOReaderCredentialStore::getMd5Password() const {
  ensureLoaded();
  if (password.empty()) {
    return "";
  }

  // Calculate MD5 hash of password using ESP32's MD5Builder
  MD5Builder md5;
  md5.begin();
  md5.add(password.c_str());
  md5.calculate();

  return md5.toString().c_str();
}

bool KOReaderCredentialStore::hasCredentials() const {
  ensureLoaded();
  if (serverType == KOReaderServerType::STORYTELLER && !storytellerToken.empty()) return true;
  return !username.empty() && !password.empty();
}

void KOReaderCredentialStore::setStorytellerToken(const std::string& token) {
  ensureLoaded();
  storytellerToken = token;
}

namespace {
// The same server whether or not the address ends in a slash.
std::string_view withoutTrailingSlashes(std::string_view url) {
  while (!url.empty() && url.back() == '/') url.remove_suffix(1);
  return url;
}
}  // namespace

void KOReaderCredentialStore::setServerUrl(const std::string& url) {
  ensureLoaded();
  if (withoutTrailingSlashes(url) != withoutTrailingSlashes(serverUrl)) storytellerToken.clear();
  serverUrl = url;
}

std::string KOReaderCredentialStore::getBaseUrl() const {
  ensureLoaded();
  std::string url;
  if (serverUrl.empty()) {
    url = serverType == KOReaderServerType::STORYTELLER ? STORYTELLER_DEFAULT_SERVER_URL : DEFAULT_SERVER_URL;
  } else if (serverUrl.find("://") == std::string::npos) {
    // Normalize URL: add http:// if no protocol specified (local servers typically don't have SSL)
    url = "http://" + serverUrl;
  } else {
    url = serverUrl;
  }

  // Strip trailing slashes to avoid double-slash in API paths
  while (!url.empty() && url.back() == '/') {
    url.pop_back();
  }

  return url;
}

bool KOReaderCredentialStore::usesCrossPointSyncServer() const { return getBaseUrl() == DEFAULT_SERVER_URL; }

SyncServerSupport KOReaderCredentialStore::getServerSupport() const {
  ensureLoaded();
  // Storyteller has no CrossPoint stats or clippings API.
  if (serverType == KOReaderServerType::STORYTELLER) return SyncServerSupport::UNSUPPORTED;
  const std::string base = getBaseUrl();
  if (base == DEFAULT_SERVER_URL) return SyncServerSupport::SUPPORTED;
  // A changed URL (from the device or the web portal) invalidates what was learned.
  return base == serverSupportUrl ? serverSupport : SyncServerSupport::UNKNOWN;
}

void KOReaderCredentialStore::setServerSupport(const SyncServerSupport support) {
  ensureLoaded();
  std::string base = getBaseUrl();
  if (base == DEFAULT_SERVER_URL) return;  // Always supported; nothing to learn or persist.
  if (support == serverSupport && base == serverSupportUrl) return;
  serverSupport = support;
  serverSupportUrl = std::move(base);
  LOG_INF("KRS", "Sync server extensions: %s",
          support == SyncServerSupport::SUPPORTED     ? "supported"
          : support == SyncServerSupport::UNSUPPORTED ? "unsupported"
                                                      : "unknown");
  if (!saveToFile()) LOG_ERR("KRS", "Cannot save sync server support");
}

bool KOReaderCredentialStore::getSyncStats() const {
  ensureLoaded();
  return syncStats && !statsUnsupported();
}

bool KOReaderCredentialStore::statsUnsupported() const {
  ensureLoaded();
  // Storyteller takes reading sessions through its own stats API (StorytellerSessions).
  return serverType != KOReaderServerType::STORYTELLER && getServerSupport() == SyncServerSupport::UNSUPPORTED;
}

bool KOReaderCredentialStore::getSyncClippings() const {
  ensureLoaded();
  return syncClippings && !clippingsUnsupported();
}

bool KOReaderCredentialStore::clippingsUnsupported() const {
  ensureLoaded();
  return serverType != KOReaderServerType::STORYTELLER && getServerSupport() == SyncServerSupport::UNSUPPORTED;
}

bool KOReaderCredentialStore::clippingsServerReady() const {
  ensureLoaded();
  return serverType == KOReaderServerType::STORYTELLER || getServerSupport() == SyncServerSupport::SUPPORTED;
}

void KOReaderCredentialStore::setSyncStats(const bool enabled) {
  ensureLoaded();
  syncStats = enabled;
}

void KOReaderCredentialStore::setSyncClippings(const bool enabled) {
  ensureLoaded();
  syncClippings = enabled;
}

void KOReaderCredentialStore::setMatchMethod(DocumentMatchMethod method) {
  ensureLoaded();
  matchMethod = method;
}

void KOReaderCredentialStore::setSendMetadata(bool enabled) {
  ensureLoaded();
  sendMetadata = enabled;
}

void KOReaderCredentialStore::setSyncBehavior(const KOReaderSyncBehavior behavior) {
  ensureLoaded();
  if (behavior == KOReaderSyncBehavior::SMART) {
    syncNewer = KOReaderSyncStrategy::SILENT;
    syncOlder = KOReaderSyncStrategy::NEVER;
  } else {
    syncNewer = KOReaderSyncStrategy::PROMPT;
    syncOlder = KOReaderSyncStrategy::PROMPT;
  }
}

KOReaderSyncBehavior KOReaderCredentialStore::getSyncBehavior() const {
  ensureLoaded();
  return syncNewer == KOReaderSyncStrategy::SILENT && syncOlder == KOReaderSyncStrategy::NEVER
             ? KOReaderSyncBehavior::SMART
             : KOReaderSyncBehavior::ASK_EVERY_TIME;
}

void KOReaderCredentialStore::setSyncNewer(const KOReaderSyncStrategy strategy) {
  ensureLoaded();
  syncNewer = static_cast<uint8_t>(strategy) < KOREADER_SYNC_STRATEGY_COUNT ? strategy : KOReaderSyncStrategy::PROMPT;
}

void KOReaderCredentialStore::setSyncOlder(const KOReaderSyncStrategy strategy) {
  ensureLoaded();
  syncOlder = static_cast<uint8_t>(strategy) < KOREADER_SYNC_STRATEGY_COUNT ? strategy : KOReaderSyncStrategy::NEVER;
}

KOReaderSyncDecision KOReaderCredentialStore::decide(const float local, const float remote) const {
  ensureLoaded();
  const bool serverAhead = remote > local;
  switch (serverAhead ? syncNewer : syncOlder) {
    case KOReaderSyncStrategy::SILENT:
      return KOReaderSyncDecision::USE_SERVER;
    case KOReaderSyncStrategy::PROMPT:
      return KOReaderSyncDecision::ASK;
    case KOReaderSyncStrategy::NEVER:
      // Never moving back still sends the reader's further position; never
      // moving forward leaves the newer server position for its own device.
      return serverAhead ? KOReaderSyncDecision::KEEP_LOCAL : KOReaderSyncDecision::KEEP_LOCAL_AND_SYNC;
  }
  return KOReaderSyncDecision::ASK;
}

void KOReaderCredentialStore::setAutoSyncTriggers(const uint8_t triggers) {
  ensureLoaded();
  autoSyncTriggers = triggers & (AUTO_SYNC_OPEN_CLOSE | AUTO_SYNC_WAKE_SLEEP);
}

void KOReaderCredentialStore::setServerType(KOReaderServerType type) {
  ensureLoaded();
  const auto next = static_cast<unsigned>(type) < KOREADER_SERVER_TYPE_COUNT ? type : KOReaderServerType::KOSYNC;
  if (next != serverType) storytellerToken.clear();
  serverType = next;
}

bool KOReaderCredentialStore::setCustomHeader(size_t index, const std::string& name, const std::string& value) {
  ensureLoaded();
  if (index >= customHeaders.size() || !isValidHttpHeader(name, value)) {
    LOG_ERR("KRS", "Invalid custom HTTP header");
    return false;
  }
  customHeaders[index] = {name, name.empty() ? std::string{} : value};
  return true;
}
