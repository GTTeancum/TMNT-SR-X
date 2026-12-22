#ifndef MARVEL_SECONDARY_PLAYER_SCENE_LOOKUP_H
#define MARVEL_SECONDARY_PLAYER_SCENE_LOOKUP_H

#include "marvel_scene_participants.h"

/* The indexed part of SecondaryPlayer, for the admitted two-hero scene
 * path only. The caller supplies the executing Player's actual PlayerInfo
 * identity, that seat's selected CurrentHeroIndex and actual HeroLimit,
 * and the true current Scene's complete, retained Marvel registry for
 * this lookup. Values must come from the matching original getter visit;
 * this leaf neither obtains them nor establishes getter evaluation order.
 *
 * Do not pass the executing body's fixed index or a representative,
 * controller slot, or default limit. The result can be the executing
 * reserve actor itself. A zero result is a genuine indexed lookup miss
 * only with this qualified registry; no alternate search or substitute.
 * Return false without writing out for an unsupported owner or domain. */
static inline bool marvel_secondary_player_scene_lookup(
    const MarvelSceneParticipants *live_scene, MarvelSceneIdentity participant,
    int32_t current_hero_index, int32_t hero_limit, MarvelSceneIdentity *out)
{
    if (!live_scene || !participant || !out ||
        live_scene->count > MARVEL_SCENE_SEATS ||
        hero_limit != 2 || hero_limit > MARVEL_SCENE_HEROES_PER_SEAT ||
        current_hero_index < 0 || current_hero_index >= hero_limit)
        return false;

    const unsigned slot=(unsigned)((current_hero_index+1)%hero_limit);
    *out=marvel_scene_actor_at(live_scene, participant, slot);
    return true;
}

#endif
