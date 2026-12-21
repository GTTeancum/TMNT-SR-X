#ifndef MARVEL_CHARACTER_INFO_LOOKUP_H
#define MARVEL_CHARACTER_INFO_LOOKUP_H

#include <stdint.h>
#include "marvel_spawn_in_policy.h"

/* Use inside the live read_character_info adapter for an actual typed
 * HeroInfo. These callbacks borrow the actual record/catalog owner;
 * the SetPlayerInfo publisher retains the selected CharacterInfo when it
 * caches the result. This is not the cooked row ID or fixed hero slot. */
typedef struct MarvelCharacterInfoLookupOps {
    void *ctx;
    /* Read the actual manager then its Characters once, before the hero's
     * CharacterIndex. Retain that same list through the synchronous call. */
    bool (*read_manager_catalog)(void *, MarvelSceneIdentity *catalog);
    bool (*read_character_index)(void *, MarvelSceneIdentity hero_info, int32_t *);
    bool (*read_catalog_count)(void *, MarvelSceneIdentity catalog, int32_t *);
    bool (*read_catalog_item)(void *, MarvelSceneIdentity catalog, int32_t index,
                              MarvelSceneIdentity *);
} MarvelCharacterInfoLookupOps;

/* Successful null is an original absence, not a failed catalog bind. */
static inline bool marvel_lookup_fixed_character_info(const MarvelCharacterInfoLookupOps *o,
    MarvelSceneIdentity hero_info, MarvelSceneIdentity *out)
{
    MarvelSceneIdentity catalog, row;
    int32_t index, count;
    if (!o || !hero_info || !out || !o->read_manager_catalog ||
        !o->read_manager_catalog(o->ctx, &catalog) || !o->read_character_index ||
        !o->read_character_index(o->ctx, hero_info, &index))
        return false;
    if (index < 0) {
        *out = 0;
        return true;
    }
    if (!catalog || !o->read_catalog_count ||
        !o->read_catalog_count(o->ctx, catalog, &count) || count < 0)
        return false;
    if (index >= count) {
        *out = 0;
        return true;
    }
    if (!o->read_catalog_item ||
        !o->read_catalog_item(o->ctx, catalog, index, &row))
        return false;
    *out = row; /* actual null item is not filtered or relabelled */
    return true;
}

#endif
