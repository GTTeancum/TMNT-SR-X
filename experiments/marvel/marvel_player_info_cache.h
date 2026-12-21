#ifndef MARVEL_PLAYER_INFO_CACHE_H
#define MARVEL_PLAYER_INFO_CACHE_H

#include <stdint.h>
#include "marvel_spawn_in_policy.h"

/* Narrow reference-assignment prefix of the real product SetPlayerInfo.
 * The actual actor and participant owners retain all published references
 * across callbacks. These are references, not resource snapshots or native
 * pointer casts. A successful zero identity is genuine null. */
typedef struct MarvelPlayerInfoCacheOps {
    void *ctx;
    bool (*write_player_info)(void *, MarvelSceneIdentity actor, MarvelSceneIdentity participant);
    bool (*read_backing_player_info)(void *, MarvelSceneIdentity actor, MarvelSceneIdentity *);
    bool (*read_live_player_info)(void *, MarvelSceneIdentity actor, MarvelSceneIdentity *);
    bool (*read_heroes)(void *, MarvelSceneIdentity participant, MarvelSceneIdentity *);
    bool (*read_actor_player_index)(void *, MarvelSceneIdentity actor, uint8_t *);
    bool (*read_hero_limit)(void *, MarvelSceneIdentity participant, int32_t *);
    bool (*read_hero_item)(void *, MarvelSceneIdentity heroes, int32_t index, MarvelSceneIdentity *);
    bool (*write_hero_info)(void *, MarvelSceneIdentity actor, bool alternate, MarvelSceneIdentity);
    bool (*read_cached_hero_info)(void *, MarvelSceneIdentity actor, bool alternate, MarvelSceneIdentity *);
    bool (*read_character_info)(void *, MarvelSceneIdentity hero_info, MarvelSceneIdentity *);
    bool (*write_character_info)(void *, MarvelSceneIdentity actor, bool alternate, MarvelSceneIdentity);
} MarvelPlayerInfoCacheOps;

/* Use inside, not instead of, the actual virtual SetPlayerInfo callback.
 * On success continue into the native palette/health/attack/Activate steps.
 * False after a successful prefix is incomplete ownership, not a retry or
 * rollback. Do not use a reserve/preflight cache or active seat selection. */
static inline bool marvel_player_info_cache_refs(const MarvelPlayerInfoCacheOps *o,
    MarvelSceneIdentity actor, MarvelSceneIdentity participant)
{
    MarvelSceneIdentity info, heroes, hero, character_info;
    uint8_t index;
    if (!o || !actor || !o->write_player_info ||
        !o->write_player_info(o->ctx, actor, participant) ||
        !o->read_backing_player_info ||
        !o->read_backing_player_info(o->ctx, actor, &info))
        return false;
    if (!info)
        return true; /* no implicit clear of the four cached references */

    if (!o->read_backing_player_info(o->ctx, actor, &info) || !info ||
        !o->read_heroes || !o->read_heroes(o->ctx, info, &heroes) ||
        !o->read_actor_player_index ||
        !o->read_actor_player_index(o->ctx, actor, &index) ||
        !heroes || !o->read_hero_item ||
        !o->read_hero_item(o->ctx, heroes, index, &hero) ||
        !o->write_hero_info || !o->write_hero_info(o->ctx, actor, false, hero))
        return false;

    if (!o->read_backing_player_info(o->ctx, actor, &info) || !info ||
        !o->read_heroes(o->ctx, info, &heroes) ||
        !o->read_actor_player_index(o->ctx, actor, &index))
        return false;

    /* The property is U1; IL widens before adding, so 255 becomes 256.
     * The second Heroes collection is already captured and the signed
     * divisor comes from a separate live PlayerInfo getter. */
    const int32_t alternate_index = (int32_t)index + 1;
    int32_t limit;
    if (!o->read_live_player_info || !o->read_live_player_info(o->ctx, actor, &info) ||
        !info || !o->read_hero_limit || !o->read_hero_limit(o->ctx, info, &limit) ||
        !limit || !heroes ||
        !o->read_hero_item(o->ctx, heroes, alternate_index % limit, &hero) ||
        !o->write_hero_info(o->ctx, actor, true, hero))
        return false;

    for (unsigned alternate = 0; alternate < 2; ++alternate) {
        if (!o->read_cached_hero_info ||
            !o->read_cached_hero_info(o->ctx, actor, alternate != 0, &hero) ||
            !hero || !o->read_character_info ||
            !o->read_character_info(o->ctx, hero, &character_info) ||
            !o->write_character_info ||
            !o->write_character_info(o->ctx, actor, alternate != 0, character_info))
            return false;
    }
    return true;
}

#endif
