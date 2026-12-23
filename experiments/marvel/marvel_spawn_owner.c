#include "marvel_spawn_owner.h"

MarvelSpawnOuterResult marvel_spawn_outer_player_gate(MarvelSceneIdentity receiver,
                                                       MarvelSceneIdentity participant,
                                                       const MarvelSpawnOuterOps *ops)
{
    bool present;
    if (!receiver || !participant || !ops || !ops->receiver_contains_player ||
        !ops->receiver_contains_player(ops->ctx, receiver, participant, &present))
        return MARVEL_SPAWN_OUTER_UNAVAILABLE;
    if (present)
        return MARVEL_SPAWN_OUTER_REJECTED;

    bool ready;
    if (!ops->can_currently_spawn ||
        !ops->can_currently_spawn(ops->ctx, receiver, participant, &ready))
        return MARVEL_SPAWN_OUTER_UNAVAILABLE;
    return ready ? MARVEL_SPAWN_OUTER_READY : MARVEL_SPAWN_OUTER_REJECTED;
}

MarvelSpawnStatus marvel_spawn_participant(const MarvelSpawnRequest *request,
                                          const MarvelSpawnOps *ops)
{
    if (!request || !request->participant || !ops || !ops->read_template ||
        !ops->read_live_body_list_exists || !ops->spawn_and_adopt || !ops->write_fixed_index ||
        !ops->publish_live_body || !ops->virtual_spawn_in ||
        !ops->post_spawn_body_reset_if_present || !ops->read_current_hero_index ||
        !ops->read_live_body_count || !ops->read_live_body_at || !ops->set_original_virtual_active)
        return MARVEL_SPAWN_NOT_ADMITTED;

    const MarvelSpawnRequest captured = *request;
    const MarvelSceneIdentity participant = captured.participant;
    for (unsigned attempt = 0; attempt < MARVEL_SCENE_HEROES_PER_SEAT; ++attempt) {
        /* Two calls, each with its own live ContainsKey and Count sample.
           Preserve the branch and index across effectful pool adoption. */
        bool existing;
        unsigned fixed = 0;
        MarvelSceneIdentity actor_template = 0;
        if (!ops->read_live_body_list_exists(ops->ctx, participant, &existing) ||
            (existing && !ops->read_live_body_count(ops->ctx, participant, &fixed)) ||
            fixed >= MARVEL_SCENE_HEROES_PER_SEAT ||
            !ops->read_template(ops->ctx, participant, fixed, &actor_template) || !actor_template)
            return attempt == 0 ? MARVEL_SPAWN_NOT_ADMITTED : MARVEL_SPAWN_INCOMPLETE;

        MarvelSceneIdentity actor = 0;
        if (!ops->spawn_and_adopt(ops->ctx, actor_template, captured.position, &actor) || !actor ||
            !ops->write_fixed_index(ops->ctx, actor, fixed) ||
            !ops->publish_live_body(ops->ctx, participant, actor, fixed, existing) ||
            !ops->virtual_spawn_in(ops->ctx, actor, &captured) ||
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
            !actor || !ops->set_original_virtual_active(ops->ctx, actor, i == current))
            return MARVEL_SPAWN_INCOMPLETE;
    }
}
