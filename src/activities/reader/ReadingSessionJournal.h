#pragma once
#include <cstdint>

#include "ReadingStatsUtils.h"

// An outbox alongside existing stats. Cumulative checkpoints keep one session
// identity across retries; only explicit acknowledgment permits removal.
namespace ReadingSessionJournal {
struct Record {
  char id[33]{};
  char document[33]{};
  uint64_t startedAt = 0;
  uint64_t endedAt = 0;
  uint32_t seconds = 0;
  int16_t utcOffsetMinutes = 0;
};
using Upload = bool (*)(void*, const Record&);
bool uploadPending(Upload upload, void* context);

// What a visitor did with one record: sent (remove it), keep it for a later
// pass and go on, or stop the pass here (the record stays).
enum class Visit : uint8_t { Sent, Keep, Stop };
using Visitor = Visit (*)(void*, const Record&);
// Why a pass left records behind, for callers that report it.
struct PassSummary {
  uint32_t sent = 0;
  uint32_t kept = 0;
  uint32_t unreadable = 0;  // retained: the record cannot be read
  uint32_t future = 0;      // retained: it ends after now (the clock was corrected)
  bool stopped = false;
  bool removeFailed = false;
  bool iterationFailed = false;
};
// uploadPending with a three-way answer per record. Returns uploadPending's
// result: false when anything was retained, the pass stopped or storage failed.
bool visitPending(Visitor visitor, void* context, PassSummary* summary = nullptr);
// Removes one record (and any interrupted-write copies) after the server
// acknowledged it outside a visit, for callers that send records in batches.
// True when nothing of it is left.
bool remove(const char* id);
bool save(const Record& record);

class Session {
  Record pending{};
  ReadingStatsDateTime intervalStart{};
  uint8_t intervalOffset = 255;
  uint32_t checkpointSeconds = 0;
  uint32_t checkpointRevision = 0;

 public:
  void start(const ReadingStatsDateTime& local, uint8_t offset) {
    intervalStart = local;
    intervalOffset = offset;
  }
  uint32_t revision() const { return checkpointRevision; }
  bool checkpoint();
  bool checkpointIfDue();
  // Uses the same accepted page intervals as the existing daily counters.
  // Suppresses periodic writes only; ending a discontinuous session still
  // preserves its record before reusing the bounded in-memory slot.
  bool accept(const char* bookPath, const ReadingStatsDateTime& end, uint8_t offset, uint32_t seconds,
              bool allowCheckpoint = true);
  bool flush();
};
}  // namespace ReadingSessionJournal
