#ifndef MARVEL_STAGE01_SPAWN_HEIGHT_PROVIDER_H
#define MARVEL_STAGE01_SPAWN_HEIGHT_PROVIDER_H

#include "marvel_scene_identity.h"
#include "marvel_tstg_spawn_in_height.h"

typedef struct {
    const Scene *active_room;
    const MarvelSceneIdentityOwner *room_ids;
    const Player *native_player;
    const MarvelTstgFloorView *active_floor;
} MarvelStage01SpawnHeightProvider;

/* Native implementation of the already-reached ordinary SpawnIn height
 * operand. The real product owner supplies this scope for the same active
 * room, live placed Player and terrain generation. In this scope the native
 * object's physical pos.x/y are the original Position2D operands. Hold the
 * scope and terrain across the identity owner's synchronous lifetime visit.
 * Exact identity resolution pins the existing object; do not retarget using
 * the selected roster, create a Player, or call stock playerSpawn.
 *
 * A product SpawnIn context may delegate its sample_height_at_live_xy
 * callback here using its own matching provider. This installs nothing. */
static inline bool marvel_stage01_spawn_height_from_registered_player(
    const MarvelStage01SpawnHeightProvider *provider,
    MarvelSceneIdentity actor, float *height)
{
    if (!provider || !actor || !height)
        return false;

    const Scene *room = provider->active_room;
    const MarvelSceneIdentityOwner *ids = provider->room_ids;
    const Player *player = provider->native_player;
    const MarvelTstgFloorView *floor = provider->active_floor;
    SceneObject *object = NULL;

    if (!room || !ids || !player || !floor || ids->scene != room ||
        !marvel_scene_identity_resolve(ids, actor, &object) ||
        provider->active_room != room || provider->room_ids != ids ||
        provider->native_player != player || provider->active_floor != floor ||
        object != &player->c.obj || object->kind != OBJ_PLAYER)
        return false;

    const float x = object->pos.x;
    const float y = object->pos.y;
    return marvel_tstg_spawn_in_height(player, room, floor, x, y, height);
}

#endif
