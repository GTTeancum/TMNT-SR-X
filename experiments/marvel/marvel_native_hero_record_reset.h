#ifndef MARVEL_NATIVE_HERO_RECORD_RESET_H
#define MARVEL_NATIVE_HERO_RECORD_RESET_H

#include "marvel_fixed_hero_slot.h"

typedef enum {
    MARVEL_HERO_RECORD_RESET_UNAVAILABLE,
    MARVEL_HERO_RECORD_RESET_INCOMPLETE,
    MARVEL_HERO_RECORD_RESET_COMPLETE
} MarvelNativeHeroRecordResetResult;

typedef struct {
    void *ctx;
    /* These are the same record's original property setters, not runtime
       actor/player selection setters or writes to a save/catalog record. */
    bool (*set_character_index)(void *, MarvelHeroIdentity hero, int32_t);
    bool (*set_palette_index)(void *, MarvelHeroIdentity hero, int32_t);
} MarvelNativeHeroRecordResetOps;

/* Exact GamePlayerHeroInfo.Reset for one genuinely retained runtime row.
   Invalid CharacterIndex(-1) is an authored setter argument: don't substitute
   0, allocate a new record, or use valid-character HP/ammo initialization.
   Keep the same row across both calls. Failure can leave the first write;
   never run a fallback or retry. */
static inline MarvelNativeHeroRecordResetResult marvel_native_hero_record_reset(
    const MarvelNativeHeroRecordResetOps *ops, MarvelHeroIdentity hero)
{
    if (!ops || !hero || !ops->set_character_index || !ops->set_palette_index)
        return MARVEL_HERO_RECORD_RESET_UNAVAILABLE;
    if (!ops->set_character_index(ops->ctx, hero, -1) ||
        !ops->set_palette_index(ops->ctx, hero, 1))
        return MARVEL_HERO_RECORD_RESET_INCOMPLETE;
    return MARVEL_HERO_RECORD_RESET_COMPLETE;
}

#endif
