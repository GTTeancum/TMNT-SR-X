#ifndef MARVEL_PARTICIPANT_SPAWN_READY_H
#define MARVEL_PARTICIPANT_SPAWN_READY_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef enum {
    MARVEL_SPAWN_READY_ROW_UNAVAILABLE,
    MARVEL_SPAWN_READY_ROW_UNUSED,
    MARVEL_SPAWN_READY_ROW_USED
} MarvelSpawnReadyRowUse;

typedef struct {
    MarvelSpawnReadyRowUse use;
    int32_t palette_index; /* actual signed palette, required only for USED */
} MarvelSpawnReadyRow;

/* Value projection only for the genuine registered GamePlayerInfo's
 * complete fixed-record visitation and its actual signed HeroLimit.
 * Sources supply authentic SlotUsed and, for used rows, palette reads
 * from the same record/visit. A zero-initialized row is unavailable.
 * This does not authorize a count, palette, or provider read at a new phase,
 * filter the roster by body, HP or Disabled, or grant actual spawn.
 * Only positive limits and qualifying counts within that limit are
 * admitted; no decision about over-limit records or other source paths.
 * The result cell is separate from the retained observation view. */
static inline bool marvel_participant_spawn_ready_from_observations(
    const MarvelSpawnReadyRow *rows, size_t row_count,
    int32_t hero_limit, bool *out_ready)
{
    if (!out_ready || hero_limit <= 0 || row_count > INT32_MAX ||
        row_count > SIZE_MAX / sizeof(*rows) || (row_count && !rows))
        return false;

    int32_t qualifying = 0;
    for (size_t i = 0; i < row_count; ++i) {
        const MarvelSpawnReadyRow *const row = &rows[i];
        if (row->use == MARVEL_SPAWN_READY_ROW_UNUSED)
            continue;
        if (row->use != MARVEL_SPAWN_READY_ROW_USED)
            return false;
        if (row->palette_index >= 0) {
            if (qualifying == hero_limit)
                return false;
            ++qualifying;
        }
    }

    *out_ready = qualifying == hero_limit;
    return true;
}

#endif
