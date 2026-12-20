#include "marvel_spawn_owner.h"

MarvelSpawnStatus marvel_spawn_participant(MarvelSceneParticipants *registry,
                                          const MarvelSpawnRequest *request, const MarvelSpawnOps *ops)
{
    if (!registry || !request || !request->participant || !ops || !ops->read_template ||
        !ops->spawn_and_adopt || !ops->write_fixed_index || !ops->virtual_spawn_in ||
        !ops->post_spawn_body_reset_if_present || !ops->read_current_hero_index ||
        !ops->read_live_body_count || !ops->read_live_body_at || !ops->set_raw_active ||
        registry->count >= MARVEL_SCENE_SEATS ||
        marvel_scene_actor_at(registry, request->participant, 0))
        return MARVEL_SPAWN_NOT_ADMITTED;

    const MarvelSceneIdentity participant = request->participant;
    for (unsigned i = 0; i < MARVEL_SCENE_HEROES_PER_SEAT; ++i) {
        MarvelSceneIdentity actor_template = 0;
        if (!ops->read_template(ops->ctx, participant, i, &actor_template) || !actor_template)
            return i == 0 ? MARVEL_SPAWN_NOT_ADMITTED : MARVEL_SPAWN_INCOMPLETE;
        MarvelSceneIdentity actor = 0;
        if (!ops->spawn_and_adopt(ops->ctx, actor_template, request->position, &actor) || !actor ||
            !ops->write_fixed_index(ops->ctx, actor, i) ||
            !marvel_scene_bind_actor(registry, participant, request->player_id, i, actor) ||
            !ops->virtual_spawn_in(ops->ctx, actor, request) ||
            !ops->post_spawn_body_reset_if_present(ops->ctx, actor))
            return MARVEL_SPAWN_INCOMPLETE;
    }

    unsigned current;
    if (!ops->read_current_hero_index(ops->ctx, participant, &current))
        return MARVEL_SPAWN_INCOMPLETE;
    for (unsigned i = 0;; ++i) {
        unsigned live_count;
        /* The Active setter may change the Scene or participant body list.
           Read Count and resolve the item independently, on every pass. */
        if (!ops->read_live_body_count(ops->ctx, participant, &live_count) ||
            live_count > MARVEL_SCENE_HEROES_PER_SEAT)
            return MARVEL_SPAWN_INCOMPLETE;
        if (i >= live_count)
            return MARVEL_SPAWN_COMPLETE;

        MarvelSceneIdentity actor;
        if (!ops->read_live_body_at(ops->ctx, participant, i, &actor) ||
            !actor || !ops->set_raw_active(ops->ctx, actor, i == current))
            return MARVEL_SPAWN_INCOMPLETE;
    }
}
