#ifndef MARVEL_GAME_PARTICIPANT_ROSTER_READY_H
#define MARVEL_GAME_PARTICIPANT_ROSTER_READY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    MARVEL_GAME_ROSTER_SLOT_UNQUALIFIED,
    MARVEL_GAME_ROSTER_SLOT_ACTUAL_UNUSED,
    MARVEL_GAME_ROSTER_SLOT_ACTUAL_USED
} MarvelGameRosterSlotObservation;

typedef struct {
    const MarvelGameRosterSlotObservation *heroes;
    size_t hero_count;
} MarvelGameRosterParticipantObservation;

typedef struct {
    const MarvelGameRosterParticipantObservation *participants;
    size_t participant_count;
} MarvelGameRosterObservation;

/* GameInfo.EveryoneReady value only. This is one qualified, complete
 * view of the actual registered player list and each true typed, nonempty
 * Heroes list, with genuine SlotUsed observations on all actual rows.
 * The caller owns stable spans and live provenance, including a genuine
 * empty registered list. Null/unavailable views or unsupported shapes
 * do not invent ordinary false. This does not assert getter or list
 * traversal order in the source, or behavior of a missing/empty Heroes
 * list. Actual empty registry is not ready; otherwise every row must be
 * used. No active actor lookup, HeroLimit, palette, health, per-panel
 * Ready, launch/host permission, or other stage policy. */
static inline bool marvel_game_participant_roster_ready_from_observations(
    const MarvelGameRosterObservation *roster, bool *out_ready)
{
    if (!roster || !out_ready || roster->participant_count > SIZE_MAX/sizeof(*roster->participants) ||
        (roster->participant_count && !roster->participants))
        return false;

    bool ready = roster->participant_count != 0;
    for (size_t i=0; i<roster->participant_count; ++i) {
        const MarvelGameRosterParticipantObservation *const p = &roster->participants[i];
        if (!p->heroes || !p->hero_count || p->hero_count > SIZE_MAX/sizeof(*p->heroes))
            return false;
        for (size_t h=0; h<p->hero_count; ++h) {
            const MarvelGameRosterSlotObservation use = p->heroes[h];
            if (use == MARVEL_GAME_ROSTER_SLOT_ACTUAL_UNUSED)
                ready = false;
            else if (use != MARVEL_GAME_ROSTER_SLOT_ACTUAL_USED)
                return false;
        }
    }
    *out_ready = ready;
    return true;
}

#endif
