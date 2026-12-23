#ifndef MARVEL_HERO_CHARACTER_INDEX_HP_RESTORE_H
#define MARVEL_HERO_CHARACTER_INDEX_HP_RESTORE_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_HERO_INDEX_HP_RESTORE_UNAVAILABLE,
    MARVEL_HERO_INDEX_HP_RESTORE_INCOMPLETE,
    MARVEL_HERO_INDEX_HP_RESTORE_FORWARDED
} MarvelHeroIndexHPRestoreResult;

typedef struct {
    void *ctx;
    /* Read the original then-current MaxHP operand for this retained
       HeroInfo. True fills its actual signed value, not an actor limit. */
    bool (*read_original_row_max_hp)(void *, MarvelHeroIdentity row, int32_t *);
    /* Perform the original HP restore operation on that same row.
       This boundary does not select its field/property implementation. */
    bool (*restore_original_row_hp)(void *, MarvelHeroIdentity row, int32_t max_hp);
} MarvelHeroIndexHPRestoreOps;

/* Only where a valid original CharacterIndex assignment on an existing
   GamePlayerHeroInfo actually reaches its HP restore. Keep that real
   row retained throughout. Do not use for an invalid assigned index,
   hero swap, player reset, actor heal, or a newly allocated record.
   Does not specify where the separate MaxAmmo update occurs. No
   clamp/floor/value substitution, notifications or other added effects.
   FORWARDED only says the genuine operation returned; an attempted
   provider failure is incomplete and does not authorize replay. */
static inline MarvelHeroIndexHPRestoreResult marvel_hero_character_index_restore_hp(
    const MarvelHeroIndexHPRestoreOps *ops, MarvelHeroIdentity original_row)
{
    if (!ops || !original_row || !ops->read_original_row_max_hp)
        return MARVEL_HERO_INDEX_HP_RESTORE_UNAVAILABLE;

    int32_t max_hp = 0;
    if (!ops->read_original_row_max_hp(ops->ctx, original_row, &max_hp) ||
        !ops->restore_original_row_hp ||
        !ops->restore_original_row_hp(ops->ctx, original_row, max_hp))
        return MARVEL_HERO_INDEX_HP_RESTORE_INCOMPLETE;

    return MARVEL_HERO_INDEX_HP_RESTORE_FORWARDED;
}

#endif
