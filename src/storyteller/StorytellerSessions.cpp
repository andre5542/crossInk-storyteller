#include "storyteller/StorytellerSessions.h"

#include <ArduinoJson.h>
#include <HalStorage.h>
#include <JsonFileReader.h>
#include <KOReaderCredentialStore.h>
#include <Logging.h>
#include <Memory.h>
#include <StorytellerSync.h>
#include <SyncLog.h>

#include <cstdio>
#include <cstring>

#include "activities/reader/ReadingSessionJournal.h"

namespace StorytellerSessions {
namespace {
constexpr const char* TAG = "StorytellerStats";
constexpr const char* RESPONSE_PATH = "/.crosspoint/storyteller_stats.tmp";
// One session in, one result out.
constexpr size_t MAX_PUT_RESPONSE = 1024;
constexpr size_t MAX_CAPABILITIES_RESPONSE = 4096;
// A session's JSON is about 350 bytes; the body buffer lives on the heap for
// the length of one upload so the sync task's small stack is left alone.
constexpr size_t BODY_CAPACITY = 640;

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

using Visit = ReadingSessionJournal::Visit;

// Why a pass stopped, for sync.log (fixed words only, no server text).
enum class Stop : uint8_t { None, BookLookup, Body, Request, Answer, Status };

struct UploadContext {
  char* body;
  char deviceId[64];
  Result result = Result::Ok;
  Stop stop = Stop::None;
  uint32_t dropped = 0;
};

Visit stopWith(UploadContext& ctx, const Result result, const Stop why) {
  ctx.result = result;
  ctx.stop = why;
  return Visit::Stop;
}

// One journal record: sent (or turned down for good) leaves the outbox; a
// book the download map doesn't know yet stays for a later sync.
Visit uploadRecord(void* opaque, const ReadingSessionJournal::Record& record) {
  auto& ctx = *static_cast<UploadContext*>(opaque);
  char bookUuid[37] = {};
  char format[StorytellerSync::DOWNLOAD_FORMAT_LEN] = {};
  // The download map knows the book by its document hash once the reader has
  // synced it; no title search here, since the journal keeps no title. Until
  // then the session waits: a book from Storyteller gets its hash in the map
  // at its first progress or clippings sync.
  const auto found = StorytellerSync::findBook(record.document, std::string{}, std::string{}, bookUuid, format);
  if (found == KOReaderSyncClient::BOOK_NOT_FOUND) {
    LOG_INF(TAG, "Session %s: book %s is not in the Storyteller map yet, kept", record.id, record.document);
    return Visit::Keep;
  }
  if (found != KOReaderSyncClient::OK) return stopWith(ctx, resultFor(found), Stop::BookLookup);

  char sessionUuid[37];
  char started[32];
  char ended[32];
  if (!formatSessionUuid(record.id, sessionUuid, sizeof(sessionUuid))) {
    ++ctx.dropped;
    return Visit::Sent;
  }
  StorytellerSync::formatTimestamp(static_cast<time_t>(record.startedAt), started, sizeof(started));
  StorytellerSync::formatTimestamp(static_cast<time_t>(record.endedAt), ended, sizeof(ended));
  // Reading the read-aloud copy is still reading.
  const char* sessionFormat = strcmp(format, "readaloud") == 0 ? "readaloud" : "ebook";
  if (!sessionBody(ctx.body, BODY_CAPACITY, sessionUuid, bookUuid, sessionFormat, ctx.deviceId, started, ended,
                   record.seconds, record.utcOffsetMinutes))
    return stopWith(ctx, Result::InvalidResponse, Stop::Body);

  auto result = call("PUT", "/api/v3/stats/sessions", ctx.body, MAX_PUT_RESPONSE);
  if (result != Result::Ok) {
    Storage.remove(RESPONSE_PATH);
    if (result == Result::Unsupported) support = Support::No;
    return stopWith(ctx, result, Stop::Request);
  }
  JsonDocument filter;
  filter["results"][0]["status"] = true;
  filter["results"][0]["error"] = true;
  JsonDocument json;
  result = readResponse(json, filter);
  if (result != Result::Ok) return stopWith(ctx, result, Stop::Answer);
  const char* status = json["results"][0]["status"] | "";
  if (strcmp(status, "created") == 0 || strcmp(status, "updated") == 0 || strcmp(status, "unchanged") == 0)
    return Visit::Sent;
  if (strcmp(status, "rejected") == 0) {
    LOG_ERR(TAG, "Storyteller turned down session %s: %s", sessionUuid, json["results"][0]["error"] | "");
    ++ctx.dropped;
    return Visit::Sent;
  }
  return stopWith(ctx, Result::InvalidResponse, Stop::Status);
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

bool sessionBody(char* out, const size_t capacity, const char* sessionUuid, const char* bookUuid, const char* format,
                 const char* deviceId, const char* started, const char* ended, const uint32_t seconds,
                 const int16_t utcOffsetMinutes) {
  // Every value is fixed-format (hex ids, ISO times, a URL made by
  // deviceUrl), so none needs JSON escaping.
  const int n = snprintf(out, capacity,
                         "{\"sessions\":[{\"uuid\":\"%s\",\"book\":\"%s\",\"kind\":\"read\",\"format\":\"%s\","
                         "\"device\":{\"id\":\"%s\",\"name\":\"CrossInk\"},\"started\":\"%s\",\"ended\":\"%s\","
                         "\"seconds\":%lu,\"utcOffset\":%d}]}",
                         sessionUuid, bookUuid, format, deviceId, started, ended, static_cast<unsigned long>(seconds),
                         static_cast<int>(utcOffsetMinutes));
  return n > 0 && static_cast<size_t>(n) < capacity;
}

Result upload() {
  StatsUploadClient::lastHttpCode = 0;
  auto result = checkSupport();
  if (result != Result::Ok) return result;
  // Freed on return; see BODY_CAPACITY.
  auto body = makeUniqueNoThrow<char[]>(BODY_CAPACITY);
  if (!body) {
    LOG_ERR(TAG, "No memory for the session upload buffer");
    return Result::LowMemory;
  }
  UploadContext context{};
  context.body = body.get();
  StorytellerSync::deviceUrl(context.deviceId, sizeof(context.deviceId));
  ReadingSessionJournal::PassSummary pass;
  ReadingSessionJournal::visitPending(uploadRecord, &context, &pass);
  // Sessions the reader keeps for later (a book not in the map yet, a session
  // that ends after now because the clock was set back, a file it cannot
  // read) are not this sync's failure: everything that can go now went.
  // Only a stop or a storage error is.
  result = context.result;
  if (result == Result::Ok && (pass.removeFailed || pass.iterationFailed)) result = Result::InvalidResponse;
  char outcome[160];
  snprintf(outcome, sizeof(outcome),
           "storyteller-sessions sent=%lu dropped=%lu kept=%lu future=%lu unreadable=%lu stop=%s%s%s",
           static_cast<unsigned long>(pass.sent), static_cast<unsigned long>(context.dropped),
           static_cast<unsigned long>(pass.kept), static_cast<unsigned long>(pass.future),
           static_cast<unsigned long>(pass.unreadable), stopWord(context.stop),
           pass.removeFailed ? " remove-failed" : "", pass.iterationFailed ? " folder-failed" : "");
  LOG_INF(TAG, "%s", outcome);
  SyncLog::record("STATS", "/api/v3/stats/sessions", StatsUploadClient::lastHttpCode, outcome);
  return result;
}

}  // namespace StorytellerSessions
