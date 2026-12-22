#ifndef MARVEL_HERO_SLOT_USE_H
#define MARVEL_HERO_SLOT_USE_H

#include "marvel_fixed_hero_slot.h"

typedef struct {
    MarvelHeroSlotRef actual_record;
    int32_t character_index;
    int32_t live_character_catalog_count;
} MarvelHeroSlotUseValues;

/* Value decision for GamePlayerHeroInfo.SlotUsed. Only consume source
 * observations already qualified for this actual fixed record and the
 * live ordered CharacterManager catalog. This helper does not perform
 * the source reads, require a new catalog read, or assert their order.
 * Nonnull means a completed qualified pair, even for a negative index:
 * zero-initialized values, stale catalog data, or a source path without
 * a real Count observation are not such a pair.
 *
 * An observed negative/out-of-range CharacterIndex (including the
 * initial sentinel) is unused. Missing observations are unavailable,
 * not unused. Count is not the participant's Heroes.Count, attached
 * body count, pad count, or a saved catalog. Disabled, HP and actor
 * presence are independent predicates. Do not use this to reject
 * lookup or retention of the existing fixed record itself. */
static inline bool marvel_hero_slot_used_from_observed_catalog(
    const MarvelHeroSlotUseValues *observed, bool *used)
{
    if (!observed || !observed->actual_record.seat || !used ||
        observed->live_character_catalog_count < 0)
        return false;

    *used=observed->character_index >= 0 &&
          observed->character_index < observed->live_character_catalog_count;
    return true;
}

#endif
