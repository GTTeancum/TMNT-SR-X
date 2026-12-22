#ifndef MARVEL_CHARACTER_MANAGER_LOAD_ROW_H
#define MARVEL_CHARACTER_MANAGER_LOAD_ROW_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_CHARACTER_LOAD_ROW_UNAVAILABLE,
    MARVEL_CHARACTER_LOAD_ROW_INCOMPLETE,
    MARVEL_CHARACTER_LOAD_ROW_SKIPPED_NULL,
    MARVEL_CHARACTER_LOAD_ROW_SKIPPED_DISABLED,
    MARVEL_CHARACTER_LOAD_ROW_APPENDED
} MarvelCharacterLoadRowResult;

typedef struct {
    void *ctx;
    /* Actual authored Disabled property on this loaded CharacterInfo.
       Use its real value, not unlock/readiness or missing render art. */
    bool (*read_original_disabled)(void *, MarvelHeroIdentity character_info, bool *);
    /* Append the same actual CharacterInfo to the original manager's
       catalog list. Provider owns its real identity and reference lifetime. */
    bool (*append_original_character)(void *, MarvelHeroIdentity manager,
                                      MarvelHeroIdentity character_info);
} MarvelCharacterLoadRowOps;

/* One original catalog-constructor row after the genuine typed load
   returned. A successful null is a skip, not an unavailable load. A true
   disabled property skips without append. Only an actual enabled loaded
   row is appended to the original retained manager. Preserve visit
   order upstream; do not load, filter on later readiness, sort, or
   claim an actual finalized catalog ordinal. An incomplete attempt may
   already have source effects and must not be replayed. */
static inline MarvelCharacterLoadRowResult marvel_character_manager_admit_original_row(
    const MarvelCharacterLoadRowOps *ops, MarvelHeroIdentity manager,
    bool genuine_load_returned, MarvelHeroIdentity character_info)
{
    if (!ops || !manager || !genuine_load_returned)
        return MARVEL_CHARACTER_LOAD_ROW_UNAVAILABLE;
    if (!character_info)
        return MARVEL_CHARACTER_LOAD_ROW_SKIPPED_NULL;
    if (!ops->read_original_disabled)
        return MARVEL_CHARACTER_LOAD_ROW_UNAVAILABLE;

    bool disabled = false;
    if (!ops->read_original_disabled(ops->ctx, character_info, &disabled))
        return MARVEL_CHARACTER_LOAD_ROW_INCOMPLETE;
    if (disabled)
        return MARVEL_CHARACTER_LOAD_ROW_SKIPPED_DISABLED;
    if (!ops->append_original_character ||
        !ops->append_original_character(ops->ctx, manager, character_info))
        return MARVEL_CHARACTER_LOAD_ROW_INCOMPLETE;
    return MARVEL_CHARACTER_LOAD_ROW_APPENDED;
}

#endif
