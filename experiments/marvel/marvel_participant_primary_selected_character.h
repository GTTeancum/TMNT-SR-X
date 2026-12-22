#ifndef MARVEL_PARTICIPANT_PRIMARY_SELECTED_CHARACTER_H
#define MARVEL_PARTICIPANT_PRIMARY_SELECTED_CHARACTER_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_PRIMARY_SELECTED_CHARACTER_UNAVAILABLE,
    MARVEL_PRIMARY_SELECTED_CHARACTER_INCOMPLETE,
    MARVEL_PRIMARY_SELECTED_CHARACTER_OBSERVED
} MarvelPrimarySelectedCharacterResult;

typedef struct {
    void *ctx;
    /* Actual retained participant.Heroes[index] access for this source
       visit. Retain the real returned HeroInfo through its value read. */
    bool (*read_original_fixed_hero)(void *, MarvelHeroIdentity participant,
                                     uint32_t fixed_index, MarvelHeroIdentity *);
    /* Actual selected-character value from that fixed original record.
       Preserve source getter semantics, not a catalog/actor lookup. */
    bool (*read_original_selected_character)(void *, MarvelHeroIdentity hero, int32_t *);
} MarvelPrimarySelectedCharacterOps;

/* Actual GamePlayerInfo.SelectedCharacter primary value only. The
   original reads fixed Heroes[0], even after an ordinary hero swap.
   This does not implement a secondary accessor, selected/active actor
   lookup, SlotUsed, or downstream Story XP/score/save behavior. Output
   remains unchanged if a genuine owner or value is unavailable. */
static inline MarvelPrimarySelectedCharacterResult marvel_read_primary_selected_character(
    const MarvelPrimarySelectedCharacterOps *ops, MarvelHeroIdentity participant,
    int32_t *out_character)
{
    if (!ops || !participant || !out_character || !ops->read_original_fixed_hero ||
        !ops->read_original_selected_character)
        return MARVEL_PRIMARY_SELECTED_CHARACTER_UNAVAILABLE;

    MarvelHeroIdentity hero = 0;
    int32_t observed = 0;
    if (!ops->read_original_fixed_hero(ops->ctx, participant, 0u, &hero) || !hero ||
        !ops->read_original_selected_character(ops->ctx, hero, &observed))
        return MARVEL_PRIMARY_SELECTED_CHARACTER_INCOMPLETE;

    *out_character = observed;
    return MARVEL_PRIMARY_SELECTED_CHARACTER_OBSERVED;
}

#endif
