#ifndef MARVEL_ROOM_EXIT_PAIR_BODY_H
#define MARVEL_ROOM_EXIT_PAIR_BODY_H
#include <limits.h>
#include <stdint.h>
#include "cooked_stage01_roles.h"
#include "stock_displacement.h"

/* These are fixed nonempty object spans on the native flat-address target.
 * This checks addresses, not the caller's actual allocation or lifetime. */
static inline bool marvel_room_exit_seed_spans_disjoint(
    const void *first, size_t first_size, const void *second, size_t second_size)
{
    const uintptr_t a = (uintptr_t)first, b = (uintptr_t)second;
    if (!first_size || !second_size ||
        first_size - 1 > UINTPTR_MAX - a || second_size - 1 > UINTPTR_MAX - b)
        return false;
    return a < b ? b - a >= first_size : a - b >= second_size;
}

/* Source #13574/#17528: only the state represented by the existing
 * RigidBody pair view, on first construction of an actual owned door.
 * The owner must then attach this exact body and invoke the shared
 * Position setter with live XYZ. Never use on Reset, reuse, or a packed
 * world-space rectangle. The detached has_scene bit is not a Scene
 * observation. Caller retains distinct readable source and writable, aligned
 * body and motion backing; address checks cannot establish those lifetimes.
 * No links, receipt, cache or Scene writes here. */
static inline bool marvel_room_exit_prepare_pair_body(
    const MarvelCookedRoomExitTrigger *source,
    MarvelSoloBody *body, MarvelStockDisplacement *motion)
{
    if (!source || !body || !motion ||
        !marvel_room_exit_seed_spans_disjoint(source,sizeof *source,body,sizeof *body) ||
        !marvel_room_exit_seed_spans_disjoint(source,sizeof *source,motion,sizeof *motion) ||
        !marvel_room_exit_seed_spans_disjoint(body,sizeof *body,motion,sizeof *motion))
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
