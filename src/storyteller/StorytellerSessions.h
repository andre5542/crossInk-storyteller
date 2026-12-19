#pragma once

#include "network/StatsUploadClient.h"

/**
 * Reading time for a Storyteller server's reading stats (the fork's
 * /api/v3/stats API, docs/reading-stats-sync.md in andre5542/storyteller).
 *
 * The reader already keeps each reading session in ReadingSessionJournal's
 * outbox (/.crosspoint/reading_sessions). When the sync server is
 * Storyteller, the stats part of a sync sends those sessions here instead of
 * to CrossPoint Sync's counters:
 *
 *   GET /api/v2/server/capabilities   is "stats" there? (once per boot)
 *   PUT /api/v3/stats/sessions        up to 8 sessions per request
 *
 * A session keeps the id the journal gave it, written as a UUID, so a session
 * sent twice (a lost answer, a later checkpoint of the same session) is
 * counted once. The book comes from the Storyteller download map. Sessions
 * of a book the map doesn't know yet stay for a later sync; sessions the
 * server turns down leave the outbox, since sending them again can't help.
 */
namespace StorytellerSessions {
using Result = StatsUploadClient::Result;

Result upload();
// Exposed for tests: 32 hex digits -> 8-4-4-4-12 (37 bytes with the terminator).
bool formatSessionUuid(const char* hex, char* out, size_t capacity);
// Exposed for tests: one session object of PUT /api/v3/stats/sessions's
// "sessions" array. False when it does not fit.
bool sessionItem(char* out, size_t capacity, const char* sessionUuid, const char* bookUuid, const char* format,
                 const char* deviceId, const char* started, const char* ended, uint32_t seconds,
                 int16_t utcOffsetMinutes);
}  // namespace StorytellerSessions
