#ifndef MARVEL_STAGE01_PUBLISH_PLACED_PLAYER_H
#define MARVEL_STAGE01_PUBLISH_PLACED_PLAYER_H

#include "player.h"
#include "marvel_scene_identity.h"

typedef struct {
    const Scene *active_room;
    const MarvelSceneIdentityOwner *room_ids;
    MarvelSceneParticipants *room_participants;
    const Player *placed_player;
} MarvelStage01PlacedPlayerPublication;

/* Native part of the original publish_live_body visit, after placement,
 * physical Scene insertion and the actual actor PlayerIndex write, before
 * virtual SpawnIn. The owner supplies the genuine current Scene registry
 * and actor incarnation and keeps them retained and serialized for this
 * visit. actual_fixed is the real fixed index from that same placement,
 * not current selected hero or a controller port.
 *
 * Keep the original earlier ContainsKey branch and captured slot. On the
 * new-key branch new_player_id is the actual participant's live sort key
 * obtained by its original provider. On the existing branch the stored
 * key suffices and this input is not read. A moved branch/slot cannot be
 * repaired by replaying materialization. Nothing here positions, creates,
 * physically adds, activates, resets, or dispatches SpawnIn on a Player. */
static inline bool marvel_stage01_publish_placed_player(
    const MarvelStage01PlacedPlayerPublication *owner,
    MarvelSceneIdentity participant, MarvelSceneIdentity actor,
    unsigned captured_fixed, unsigned actual_fixed, bool previously_present,
    const int32_t *new_player_id)
{
    if (!owner || !participant || !actor ||
        captured_fixed >= MARVEL_SCENE_HEROES_PER_SEAT ||
        captured_fixed != actual_fixed)
        return false;

    const Scene *room = owner->active_room;
    const MarvelSceneIdentityOwner *ids = owner->room_ids;
    MarvelSceneParticipants *live = owner->room_participants;
    const Player *player = owner->placed_player;
    SceneObject *object = NULL;

    if (!room || !ids || !live || !player || ids->scene != room ||
        !marvel_scene_identity_resolve(ids, actor, &object) ||
        owner->active_room != room || owner->room_ids != ids ||
        owner->room_participants != live || owner->placed_player != player ||
        object != &player->c.obj || object->kind != OBJ_PLAYER ||
        player->c.scene != room || live->count > MARVEL_SCENE_SEATS)
        return false;

    const MarvelSceneSeat *seat = NULL;
    for (unsigned i = 0; i < live->count; ++i) {
        const MarvelSceneSeat *candidate = &live->seats[i];
        if (!candidate->participant ||
            candidate->count > MARVEL_SCENE_HEROES_PER_SEAT)
            return false;
        if (candidate->participant == participant) {
            if (seat)
                return false;
            seat = candidate;
        }
    }
    if ((seat != NULL) != previously_present)
        return false;
    if (seat ? seat->count != captured_fixed : captured_fixed != 0 || !new_player_id)
        return false;

    const int32_t player_id = seat ? seat->player_id : *new_player_id;
    return marvel_scene_bind_actor(
        live, participant, player_id, captured_fixed, actor);
}

#endif
