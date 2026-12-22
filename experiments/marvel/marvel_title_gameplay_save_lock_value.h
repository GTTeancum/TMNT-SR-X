#ifndef MARVEL_TITLE_GAMEPLAY_SAVE_LOCK_VALUE_H
#define MARVEL_TITLE_GAMEPLAY_SAVE_LOCK_VALUE_H

#include <stdbool.h>
#include <stdint.h>

typedef struct {
    bool actual_save_observed, actual_save_present;
    bool actual_range_observed, actual_index_in_range;
    bool actual_lockstate_observed;
    int32_t actual_lockstate;
} MarvelTitleGameplaySaveLockFacts;

/* Read-only value for the original gameplay Save branch already admitted
 * by the actual CharacterInfo owner. This does not choose that branch or
 * establish permission to access a character. Observations belong to
 * this selected CharacterInfo and its actual panel Save at this visit,
 * not a cached grid flag, default zero, or actor HP. No source getters,
 * save mutation, confirm latch, or caller behavior is implemented here.
 * False is unavailable and leaves out unchanged. */
static inline bool marvel_title_gameplay_save_lock_value(
    const MarvelTitleGameplaySaveLockFacts *facts, bool *out)
{
    if (!facts || !out || !facts->actual_save_observed)
        return false;
    if (!facts->actual_save_present) {
        *out = false;
        return true;
    }
    if (!facts->actual_range_observed)
        return false;
    if (!facts->actual_index_in_range) {
        *out = false;
        return true;
    }
    if (!facts->actual_lockstate_observed)
        return false;

    *out = facts->actual_lockstate == 0;
    return true;
}

#endif
