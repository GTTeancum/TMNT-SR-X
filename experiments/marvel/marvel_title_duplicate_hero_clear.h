#ifndef MARVEL_TITLE_DUPLICATE_HERO_CLEAR_H
#define MARVEL_TITLE_DUPLICATE_HERO_CLEAR_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_DUPLICATE_HERO_CLEAR_UNAVAILABLE,
    MARVEL_DUPLICATE_HERO_CLEAR_INCOMPLETE,
    MARVEL_DUPLICATE_HERO_CLEAR_FORWARDED
} MarvelDuplicateHeroClearResult;

typedef struct {
    void *ctx;
    /* Actual CharacterIndex setter of this same retained GamePlayerHeroInfo
       for the higher PlayerID participant, not a raw field or a selected body operation. */
    bool (*write_original_character_index)(void *, MarvelHeroIdentity hero, int32_t);
} MarvelDuplicateHeroClearOps;

/* One actual already-qualified hero row of the higher PlayerID participant
   in the disallowed cross-seat duplicate branch of ValidateSelection. Forward the
   original Int32.MaxValue sentinel through its CharacterIndex setter.
   This is not Continue's 255 or an ordinary record Reset's -1.
   No duplicate detection, further roster visits or panel refresh.
   The original setter keeps its own effects; no additional save/actor
   effects here and no retry after an attempted assignment. */
static inline MarvelDuplicateHeroClearResult marvel_title_clear_original_duplicate_hero(
    const MarvelDuplicateHeroClearOps *ops, MarvelHeroIdentity qualified_hero)
{
    if (!ops || !qualified_hero || !ops->write_original_character_index)
        return MARVEL_DUPLICATE_HERO_CLEAR_UNAVAILABLE;
    return ops->write_original_character_index(ops->ctx, qualified_hero, INT32_MAX)
        ? MARVEL_DUPLICATE_HERO_CLEAR_FORWARDED : MARVEL_DUPLICATE_HERO_CLEAR_INCOMPLETE;
}

#endif
