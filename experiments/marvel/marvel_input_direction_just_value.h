#ifndef MARVEL_INPUT_DIRECTION_JUST_VALUE_H
#define MARVEL_INPUT_DIRECTION_JUST_VALUE_H

#include "marvel_input_action_catalog.h"

typedef enum {
    MARVEL_MENU_JUST_RIGHT,
    MARVEL_MENU_JUST_LEFT,
    MARVEL_MENU_JUST_UP,
    MARVEL_MENU_JUST_DOWN
} MarvelMenuJustSide; /* Semantic fields, not catalog/list ordinals. */

typedef struct {
    float x, y;
} MarvelMenuJustDirection;

typedef bool (*MarvelMenuReadActualSideJustValue)(void *, MarvelInputDirectionObject,
                                                 MarvelMenuJustSide, int32_t, uint64_t, float *);

/* Actual resolved ordinary ActionType 0 MenuMove GetDirection(true)
 * visit only. The caller has already resolved the typed direction and
 * its actual source call. Preserve the original controller kind/handle
 * and same real direction owner through all actual side GetValue(true)
 * reads; success fills each output. Do not cache, coalesce shared
 * refs, use declaration order as visit order, or poll new input.
 *
 * No caller IsSmooth/flag decisions, alternate direction types, slot
 * defaults, raw layout/calibration, or direction normalization. A
 * failed read may follow actual repeat effects; out stays unchanged
 * but this visit cannot be replayed as a fallback. */
static inline bool marvel_input_menu_direction_read_just_value(
    void *ctx, MarvelMenuReadActualSideJustValue read, MarvelInputDirectionObject direction,
    int32_t original_kind, uint64_t original_handle, MarvelMenuJustDirection *out)
{
    float right, left, up, down;
    if (!read || !direction.value || !out ||
        !read(ctx, direction, MARVEL_MENU_JUST_RIGHT, original_kind, original_handle, &right) ||
        !read(ctx, direction, MARVEL_MENU_JUST_LEFT, original_kind, original_handle, &left) ||
        !read(ctx, direction, MARVEL_MENU_JUST_UP, original_kind, original_handle, &up) ||
        !read(ctx, direction, MARVEL_MENU_JUST_DOWN, original_kind, original_handle, &down))
        return false;

    const float x=right-left, y=up-down;
    *out=(MarvelMenuJustDirection){x, y};
    return true;
}

#endif
