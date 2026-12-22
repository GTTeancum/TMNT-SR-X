#ifndef MARVEL_TITLE_DUPLICATE_HERO_SUFFIX_H
#define MARVEL_TITLE_DUPLICATE_HERO_SUFFIX_H

#include "marvel_title_duplicate_hero_clear.h"

typedef enum {
    MARVEL_DUPLICATE_HERO_SUFFIX_UNAVAILABLE,
    MARVEL_DUPLICATE_HERO_SUFFIX_INCOMPLETE,
    MARVEL_DUPLICATE_HERO_SUFFIX_RETURNED
} MarvelDuplicateHeroSuffixResult;

typedef enum {
    MARVEL_DUPLICATE_HERO_NEXT_UNAVAILABLE,
    MARVEL_DUPLICATE_HERO_NEXT_END,
    MARVEL_DUPLICATE_HERO_NEXT_ROW
} MarvelDuplicateHeroNext;

typedef struct {
    void *ctx;
    const MarvelDuplicateHeroClearOps *clear;
    /* Advance only the actual remaining HeroInfo visits for the
       matched higher-PlayerID participant. ROW fills that visit's
       real retained record; END is the genuine suffix end. */
    MarvelDuplicateHeroNext (*next_original_remaining_row)(
        void *, MarvelHeroIdentity higher_participant, MarvelHeroIdentity *row);
    /* Actual update of every panel attached to this visit's affected
       PlayerID, using the original container and participant. No
       screen rebuild, current body lookup, or unrelated panel update. */
    bool (*update_original_affected_panels)(
        void *, MarvelHeroIdentity container, MarvelHeroIdentity higher_participant);
} MarvelDuplicateHeroSuffixOps;

/* Actual ValidateSelection matched higher-PlayerID branch only. Both
   the initial matched row and exact suffix position must be original
   and already known to the provider. Keep the same container and
   participant through every call and each row through its setter.
   No re-matching, mode/permit observation, new traversal order or
   deduplication. Original setters keep their own side effects.
   No retry or fallback after an attempted setter or panel update. */
static inline MarvelDuplicateHeroSuffixResult marvel_title_clear_original_duplicate_suffix(
    const MarvelDuplicateHeroSuffixOps *ops, MarvelHeroIdentity container,
    MarvelHeroIdentity higher_participant, MarvelHeroIdentity matching_row)
{
    if (!ops || !container || !higher_participant || !matching_row)
        return MARVEL_DUPLICATE_HERO_SUFFIX_UNAVAILABLE;

    const MarvelDuplicateHeroClearResult first =
        marvel_title_clear_original_duplicate_hero(ops->clear, matching_row);
    if (first == MARVEL_DUPLICATE_HERO_CLEAR_UNAVAILABLE)
        return MARVEL_DUPLICATE_HERO_SUFFIX_UNAVAILABLE;
    if (first != MARVEL_DUPLICATE_HERO_CLEAR_FORWARDED ||
        !ops->next_original_remaining_row)
        return MARVEL_DUPLICATE_HERO_SUFFIX_INCOMPLETE;

    for (;;) {
        MarvelHeroIdentity row = 0;
        const MarvelDuplicateHeroNext next =
            ops->next_original_remaining_row(ops->ctx, higher_participant, &row);
        if (next == MARVEL_DUPLICATE_HERO_NEXT_END)
            break;
        if (next != MARVEL_DUPLICATE_HERO_NEXT_ROW || !row ||
            marvel_title_clear_original_duplicate_hero(ops->clear, row) !=
                MARVEL_DUPLICATE_HERO_CLEAR_FORWARDED)
            return MARVEL_DUPLICATE_HERO_SUFFIX_INCOMPLETE;
    }

    return ops->update_original_affected_panels &&
           ops->update_original_affected_panels(ops->ctx, container, higher_participant)
        ? MARVEL_DUPLICATE_HERO_SUFFIX_RETURNED : MARVEL_DUPLICATE_HERO_SUFFIX_INCOMPLETE;
}

#endif
