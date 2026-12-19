#include "storyteller/StorytellerSessions.h"

#include <ArduinoJson.h>
#include <HalStorage.h>
#include <JsonFileReader.h>
#include <KOReaderCredentialStore.h>
#include <Logging.h>
#include <Memory.h>
#include <StorytellerSync.h>
#include <SyncLog.h>

#include <strings.h>

#include <cstdio>
#include <cstring>

#include "activities/reader/ReadingSessionJournal.h"

namespace StorytellerSessions {
namespace {
constexpr const char* TAG = "StorytellerStats";
constexpr const char* RESPONSE_PATH = "/.crosspoint/storyteller_stats.tmp";
constexpr size_t MAX_CAPABILITIES_RESPONSE = 4096;
// Sessions per request. Each request costs the reader a TLS handshake, so a
// backlog (every session read since stats tracking began) goes in batches
// rather than one request per session. A session's JSON is about 350 bytes;
// the body and the batch live on the heap for one upload, and request() copies
// the body once more, so the batch stays small for the C3 under TLS.
constexpr size_t BATCH = 8;
constexpr size_t ITEM_CAPACITY = 400;
constexpr size_t BODY_CAPACITY = BATCH * ITEM_CAPACITY + 32;
// One result per session sent, each about 80 bytes.
constexpr size_t MAX_PUT_RESPONSE = 2048;
// Books looked up in the download map during one upload. Sessions come from
// a few books, and each lookup reads the whole map from the card.
constexpr size_t BOOK_CACHE = 8;

enum class Support : uint8_t { Unknown, Yes, No };
// Asked once per boot; a sync always runs in a fresh network boot.
Support support = Support::Unknown;

Result resultFor(const StorytellerSync::Error error) {
  switch (error) {
    case KOReaderSyncClient::OK:
      return Result::Ok;
    case KOReaderSyncClient::NETWORK_ERROR:
      return Result::Network;
    case KOReaderSyncClient::NO_CREDENTIALS:
    case KOReaderSyncClient::AUTH_FAILED:
    case KOReaderSyncClient::INVALID_AUTH_RESPONSE:
      return Result::Auth;
    case KOReaderSyncClient::LOW_MEMORY:
      return Result::LowMemory;
    case KOReaderSyncClient::BOOK_NOT_FOUND:
      return Result::Skipped;
    case KOReaderSyncClient::JSON_ERROR:
    case KOReaderSyncClient::RESPONSE_TOO_LARGE:
    case KOReaderSyncClient::STORAGE_ERROR:
      return Result::InvalidResponse;
    default:
      return Result::Server;
  }
}

Result resultForStatus(const int status) {
  StatsUploadClient::lastHttpCode = status;
  if (status >= 200 && status < 300) return Result::Ok;
  if (status <= 0) return Result::Network;
  if (status == 401 || status == 403) return Result::Auth;
  // An upstream Storyteller server, or one from before reading stats.
  if (status == 404 || status == 405) return Result::Unsupported;
  LOG_ERR(TAG, "Storyteller answered HTTP %d", status);
  return Result::Server;
}

Result call(const char* method, const char* pathAndQuery, const char* body, const size_t maxBytes) {
  StorytellerSync::Error error = KOReaderSyncClient::OK;
  const int status = StorytellerSync::request(method, pathAndQuery, body ? std::string(body) : std::string{},
                                              RESPONSE_PATH, maxBytes, error);
  StatsUploadClient::lastHttpCode = status;
  if (error != KOReaderSyncClient::OK) return resultFor(error);
  return resultForStatus(status);
}

Result readResponse(JsonDocument& json, const JsonDocument& filter) {
  FsFile file;
  if (!Storage.openFileForRead(TAG, RESPONSE_PATH, file)) {
    LOG_ERR(TAG, "Cannot open the server's answer");
    return Result::InvalidResponse;
  }
  serialization::JsonFileReader reader(file);
  const auto error = deserializeJson(json, reader, DeserializationOption::Filter(filter));
  const bool closed = file.close();
  Storage.remove(RESPONSE_PATH);
  if (error || reader.failed() || !closed) {
    LOG_ERR(TAG, "Cannot read the server's answer: %s", error.c_str());
    return error == DeserializationError::NoMemory ? Result::LowMemory : Result::InvalidResponse;
  }
  return Result::Ok;
}

Result checkSupport() {
  if (support == Support::Yes) return Result::Ok;
  if (support == Support::No) return Result::Unsupported;
  if (!Storage.ensureDirectoryExists("/.crosspoint")) return Result::InvalidResponse;
  const auto result = call("GET", "/api/v2/server/capabilities", nullptr, MAX_CAPABILITIES_RESPONSE);
  if (result == Result::Unsupported) {
    support = Support::No;
    return result;
  }
  if (result != Result::Ok) {
    Storage.remove(RESPONSE_PATH);
    return result;
  }
  JsonDocument filter;
  filter["stats"]["version"] = true;
  JsonDocument json;
  const auto read = readResponse(json, filter);
  if (read != Result::Ok) return read;
  const unsigned version = json["stats"]["version"] | 0U;
  support = version >= 1 ? Support::Yes : Support::No;
  if (support == Support::No) LOG_INF(TAG, "This Storyteller server has no reading stats");
  return support == Support::Yes ? Result::Ok : Result::Unsupported;
}

using Record = ReadingSessionJournal::Record;
using Visit = ReadingSessionJournal::Visit;

// Why an upload stopped, for sync.log (fixed words only, no server text).
enum class Stop : uint8_t { None, BookLookup, Body, Request, Answer, Status, Remove };

struct Book {
  char document[33] = {};
  char uuid[37] = {};
  char format[StorytellerSync::DOWNLOAD_FORMAT_LEN] = {};
  bool found = false;
};

struct Pending {
  Record record;
  char uuid[37] = {};      // record.id written as a UUID
  char bookUuid[37] = {};  // copied: the book cache may reuse its slot
  bool readaloud = false;
};

struct UploadContext {
  Book books[BOOK_CACHE];
  size_t bookCount = 0;
  size_t nextBook = 0;
  Pending* batch = nullptr;  // BATCH entries
  size_t queued = 0;
  Result result = Result::Ok;
  Stop stop = Stop::None;
  uint32_t sent = 0;
  uint32_t dropped = 0;
  uint32_t requests = 0;
};

// The Storyteller book behind a document, from the download map, remembered
// for the rest of the upload. Null when the lookup failed (ctx says why).
const Book* lookUp(UploadContext& ctx, const char* document) {
  for (size_t i = 0; i < ctx.bookCount; ++i)
    if (strcmp(ctx.books[i].document, document) == 0) return &ctx.books[i];
  Book fresh;
  snprintf(fresh.document, sizeof(fresh.document), "%s", document);
  // No title search: the journal keeps no title. A book from Storyteller
  // gets its hash in the map at its first progress or clippings sync.
  const auto found = StorytellerSync::findBook(document, std::string{}, std::string{}, fresh.uuid, fresh.format);
  if (found != KOReaderSyncClient::OK && found != KOReaderSyncClient::BOOK_NOT_FOUND) {
    ctx.result = resultFor(found);
    ctx.stop = Stop::BookLookup;
    return nullptr;
  }
  fresh.found = found == KOReaderSyncClient::OK;
  // Round-robin once full: a backlog rarely spans more books than the cache.
  const size_t slot = ctx.bookCount < BOOK_CACHE ? ctx.bookCount++ : ctx.nextBook++ % BOOK_CACHE;
  ctx.books[slot] = fresh;
  return &ctx.books[slot];
}

// Collects up to BATCH sendable sessions; a book the map doesn't know yet
// stays for a later sync. Stops the pass once the batch is full.
Visit collect(void* opaque, const Record& record) {
  auto& ctx = *static_cast<UploadContext*>(opaque);
  if (ctx.queued >= BATCH) return Visit::Stop;
  const Book* book = lookUp(ctx, record.document);
  if (!book) return Visit::Stop;
  if (!book->found) {
    LOG_INF(TAG, "Session %s: book %s is not in the Storyteller map yet, kept", record.id, record.document);
    return Visit::Keep;
  }
  Pending& pending = ctx.batch[ctx.queued++];
  pending.record = record;
  memcpy(pending.bookUuid, book->uuid, sizeof(pending.bookUuid));
  // Reading the read-aloud copy is still reading.
  pending.readaloud = strcmp(book->format, "readaloud") == 0;
  return Visit::Keep;
}

bool fail(UploadContext& ctx, const Result result, const Stop why) {
  ctx.result = result;
  ctx.stop = why;
  return false;
}

// Sends the collected batch and removes every session the server answered
// for. A session it turned down is removed too: sending it again can't help.
bool sendBatch(UploadContext& ctx, char* body, const char* deviceId) {
  size_t length = static_cast<size_t>(snprintf(body, BODY_CAPACITY, "{\"sessions\":["));
  for (size_t i = 0; i < ctx.queued; ++i) {
    Pending& pending = ctx.batch[i];
    const Record& record = pending.record;
    if (!formatSessionUuid(record.id, pending.uuid, sizeof(pending.uuid)))
      return fail(ctx, Result::InvalidResponse, Stop::Body);
    char started[32];
    char ended[32];
    StorytellerSync::formatTimestamp(static_cast<time_t>(record.startedAt), started, sizeof(started));
    StorytellerSync::formatTimestamp(static_cast<time_t>(record.endedAt), ended, sizeof(ended));
    const char* format = pending.readaloud ? "readaloud" : "ebook";
    if (i > 0) body[length++] = ',';
    if (!sessionItem(body + length, BODY_CAPACITY - length - 3, pending.uuid, pending.bookUuid, format, deviceId,
                     started, ended, record.seconds, record.utcOffsetMinutes))
      return fail(ctx, Result::InvalidResponse, Stop::Body);
    length += strlen(body + length);
  }
  body[length++] = ']';
  body[length++] = '}';
  body[length] = '\0';

  ++ctx.requests;
  auto result = call("PUT", "/api/v3/stats/sessions", body, MAX_PUT_RESPONSE);
  if (result != Result::Ok) {
    Storage.remove(RESPONSE_PATH);
    if (result == Result::Unsupported) support = Support::No;
    return fail(ctx, result, Stop::Request);
  }
  JsonDocument filter;
  filter["results"][0]["uuid"] = true;
  filter["results"][0]["status"] = true;
  filter["results"][0]["error"] = true;
  JsonDocument json;
  result = readResponse(json, filter);
  if (result != Result::Ok) return fail(ctx, result, Stop::Answer);
  if (!json["results"].is<JsonArrayConst>()) return fail(ctx, Result::InvalidResponse, Stop::Answer);
  size_t answered = 0;
  for (JsonObjectConst item : json["results"].as<JsonArrayConst>()) {
    const char* uuid = item["uuid"] | "";
    const char* status = item["status"] | "";
    const bool accepted =
        strcmp(status, "created") == 0 || strcmp(status, "updated") == 0 || strcmp(status, "unchanged") == 0;
    const bool rejected = strcmp(status, "rejected") == 0;
    if (!accepted && !rejected) continue;
    for (size_t i = 0; i < ctx.queued; ++i) {
      if (strcasecmp(ctx.batch[i].uuid, uuid) != 0) continue;
      if (rejected) {
        LOG_ERR(TAG, "Storyteller turned down session %s: %s", uuid, item["error"] | "");
        ++ctx.dropped;
      } else {
        ++ctx.sent;
      }
      if (!ReadingSessionJournal::remove(ctx.batch[i].record.id))
        return fail(ctx, Result::InvalidResponse, Stop::Remove);
      ++answered;
      break;
    }
  }
  // Every session must come back answered; a short answer stops here and
  // the rest go again next time (the server counts a resent session once).
  if (answered != ctx.queued) return fail(ctx, Result::InvalidResponse, Stop::Status);
  return true;
}

const char* stopWord(const Stop stop) {
  switch (stop) {
    case Stop::BookLookup:
      return "book-lookup";
    case Stop::Body:
      return "body";
    case Stop::Request:
      return "request";
    case Stop::Answer:
      return "answer";
    case Stop::Status:
      return "status";
    case Stop::Remove:
      return "remove";
    default:
      return "none";
  }
}
}  // namespace

bool formatSessionUuid(const char* hex, char* out, const size_t capacity) {
  if (!hex || capacity < 37 || strlen(hex) != 32) return false;
  for (size_t i = 0; i < 32; ++i) {
    const char c = hex[i];
    if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f'))) return false;
  }
  snprintf(out, capacity, "%.8s-%.4s-%.4s-%.4s-%.12s", hex, hex + 8, hex + 12, hex + 16, hex + 20);
  return true;
}

bool sessionItem(char* out, const size_t capacity, const char* sessionUuid, const char* bookUuid, const char* format,
                 const char* deviceId, const char* started, const char* ended, const uint32_t seconds,
                 const int16_t utcOffsetMinutes) {
  // Every value is fixed-format (hex ids, ISO times, a URL made by
  // deviceUrl), so none needs JSON escaping.
  const int n = snprintf(out, capacity,
                         "{\"uuid\":\"%s\",\"book\":\"%s\",\"kind\":\"read\",\"format\":\"%s\","
                         "\"device\":{\"id\":\"%s\",\"name\":\"CrossInk\"},\"started\":\"%s\",\"ended\":\"%s\","
                         "\"seconds\":%lu,\"utcOffset\":%d}",
                         sessionUuid, bookUuid, format, deviceId, started, ended, static_cast<unsigned long>(seconds),
                         static_cast<int>(utcOffsetMinutes));
  return n > 0 && static_cast<size_t>(n) < capacity;
}

Result upload() {
  StatsUploadClient::lastHttpCode = 0;
  auto result = checkSupport();
  if (result != Result::Ok) return result;
  // Freed on return; see BATCH.
  auto body = makeUniqueNoThrow<char[]>(BODY_CAPACITY);
  auto batch = makeUniqueNoThrow<Pending[]>(BATCH);
  auto context = makeUniqueNoThrow<UploadContext>();
  if (!body || !batch || !context) {
    LOG_ERR(TAG, "No memory for the session upload buffers");
    return Result::LowMemory;
  }
  UploadContext& ctx = *context;
  ctx.batch = batch.get();
  char deviceId[64];
  StorytellerSync::deviceUrl(deviceId, sizeof(deviceId));

  // Each pass collects up to BATCH sessions and sends them in one request;
  // the next pass picks up where the removals left off.
  ReadingSessionJournal::PassSummary pass;
  uint32_t kept = 0;
  for (;;) {
    ctx.queued = 0;
    ReadingSessionJournal::visitPending(collect, &ctx, &pass);
    kept = pass.kept;
    if (ctx.stop != Stop::None) break;
    if (ctx.queued == 0) break;
    const bool full = ctx.queued >= BATCH;
    if (!sendBatch(ctx, body.get(), deviceId)) break;
    // A pass that wasn't stopped by a full batch has seen every session.
    if (!full) break;
  }
  // Sessions the reader keeps for later (a book not in the map yet, a session
  // that ends after now because the clock was set back, a file it cannot
  // read) are not this sync's failure: everything that can go now went.
  // Only a stop or a storage error is.
  result = ctx.result;
  if (result == Result::Ok && (pass.removeFailed || pass.iterationFailed)) result = Result::InvalidResponse;
  char outcome[160];
  snprintf(outcome, sizeof(outcome),
           "storyteller-sessions sent=%lu dropped=%lu kept=%lu future=%lu unreadable=%lu requests=%lu stop=%s%s",
           static_cast<unsigned long>(ctx.sent), static_cast<unsigned long>(ctx.dropped),
           static_cast<unsigned long>(kept), static_cast<unsigned long>(pass.future),
           static_cast<unsigned long>(pass.unreadable), static_cast<unsigned long>(ctx.requests),
           stopWord(ctx.stop), pass.iterationFailed ? " folder-failed" : "");
  LOG_INF(TAG, "%s", outcome);
  SyncLog::record("STATS", "/api/v3/stats/sessions", StatsUploadClient::lastHttpCode, outcome);
  return result;
}
}  // namespace StorytellerSessions
