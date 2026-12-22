#ifndef MARVEL_PARTICIPANT_FULLY_DEAD_H
#define MARVEL_PARTICIPANT_FULLY_DEAD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    bool has_actual_hp;
    int32_t hp;
} MarvelParticipantHeroHp;

/* GamePlayerInfo.FullyDead over already-observed signed HP of this actual
 * retained roster: any living record prevents FullyDead, including an
 * inactive reserve. Do not drop records based on Disabled, SlotUsed,
 * current focus, physical presence or health attachment. This does not
 * perform or schedule original getters. Supply a complete genuine nonempty
 * roster extent; unobserved slots stay unqualified, not zero HP. Empty
 * roster and missing owner are not source outcomes claimed by this leaf.
 * The result cell is separate from the retained observation view. */
static inline bool marvel_participant_fully_dead_from_observations(
    const MarvelParticipantHeroHp *rows, size_t row_count, bool *out_fully_dead)
{
    if (!rows || !out_fully_dead || !row_count || row_count > INT32_MAX ||
        row_count > SIZE_MAX / sizeof(*rows))
        return false;
    bool fully_dead = true;
    for (size_t i = 0; i < row_count; ++i) {
        if (!rows[i].has_actual_hp)
            return false;
        if (rows[i].hp > 0)
            fully_dead = false;
    }
    *out_fully_dead = fully_dead;
    return true;
}

#endif
