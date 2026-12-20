#ifndef MARVEL_ROOM_EXIT_PAIR_BODY_H
#define MARVEL_ROOM_EXIT_PAIR_BODY_H
#include <limits.h>
#include "cooked_stage01_roles.h"
#include "stock_displacement.h"

/* Source #13574/#17528: only the state represented by the existing
 * RigidBody pair view, on first construction of an actual owned door.
 * The owner must then attach this exact body and invoke the shared
 * Position setter with live XYZ. Never use on Reset, reuse, or a packed
 * world-space rectangle. The detached has_scene bit is not a Scene
 * observation. No links, receipt, cache or Scene writes here. */
static inline bool marvel_room_exit_prepare_pair_body(
    const MarvelCookedRoomExitTrigger *source,
    MarvelSoloBody *body, MarvelStockDisplacement *motion)
{
    if (!source || !body || !motion)
        return false;
#if INT_MAX < INT32_MAX
    if (source->x < INT_MIN || source->x > INT_MAX ||
        source->y < INT_MIN || source->y > INT_MAX ||
        source->width < INT_MIN || source->width > INT_MAX ||
        source->height < INT_MIN || source->height > INT_MAX)
        return false;
#endif
    const MarvelRingPoint one = {1.0f, 1.0f, 1.0f};
    *body = (MarvelSoloBody){
        .box = {(int)source->x, (int)source->y, (int)source->width, (int)source->height},
        .mask = UINT16_MAX, .collide_with_tiles = UINT16_MAX,
        .enabled = true, .wall_bound_x = true, .wall_bound_y = true,
        .camera_top = true, .camera_bottom = true
    };
    *motion = (MarvelStockDisplacement){
        .factor = 1.0f, .acceleration_factor = one, .max_speed_factor = one,
        .previous_gravity_accel_factor = one, .previous_gravity_max_factor = one
    };
    return true;
}
#endif
