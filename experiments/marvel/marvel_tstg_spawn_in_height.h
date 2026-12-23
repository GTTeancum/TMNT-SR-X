#ifndef MARVEL_TSTG_SPAWN_IN_HEIGHT_H
#define MARVEL_TSTG_SPAWN_IN_HEIGHT_H

#include "player.h"
#include "marvel_tstg_world_floor.h"

/* Consume the original SpawnIn GetHeightAtPos operand. The live owner
 * supplies the actual retained Player, the actual active Scene, and its
 * admitted packed floor view. position_x and position_y are the physical
 * Position2D operands obtained from this same Player for this exact visit,
 * not requested spawn coordinates, host-camera position, cached floor,
 * or a new position read made by this helper. Maintain the actor, active
 * room, and borrowed terrain generation through the query. Equal pointers
 * alone cannot prove that ownership or lifetime.
 *
 * This point sample has no force/start, Active, Z, or body-size gate.
 * Reached failure leaves height untouched and does not imply a flat floor
 * or authorize repeating SpawnIn. Success publishes the actual signed
 * height as float; this does not set the drop flag or move the actor. */
static inline bool marvel_tstg_spawn_in_height(
    const Player *actual_player, const Scene *actual_active_scene,
    const MarvelTstgFloorView *admitted_active_floor,
    float position_x, float position_y, float *height)
{
    MarvelTstgFloorSample sample;

    if (!actual_player || !actual_active_scene || !admitted_active_floor ||
        !height || actual_player->c.scene != actual_active_scene ||
        actual_active_scene->map != admitted_active_floor->map ||
        !marvel_tstg_world_floor(
            admitted_active_floor, position_x, position_y, &sample))
        return false;

    *height = (float)sample.height;
    return true;
}

#endif
