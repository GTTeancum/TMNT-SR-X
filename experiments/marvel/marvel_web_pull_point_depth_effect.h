#ifndef MARVEL_WEB_PULL_POINT_DEPTH_EFFECT_H
#define MARVEL_WEB_PULL_POINT_DEPTH_EFFECT_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_WEB_POINT_DEPTH_NO_STORE,
    MARVEL_WEB_POINT_DEPTH_SAME_VALUE_STORE,
    MARVEL_WEB_POINT_DEPTH_CHANGED_VALUE_STORE
} MarvelWebPointDepthEffect;

/* A positively resolved covered pixel of the native direct aligned or
 * affine point path. Pass bits are effective per-pixel outcomes (true
 * also means a legitimately bypassed test); never pass unknown outcomes.
 * The attachment/write-mask bits and encoded depth words are observations
 * from that same target and paint. This classifies the destination depth
 * store only, not target dirty flags, whole-depth hints, RGBA or ordering. */
static inline MarvelWebPointDepthEffect marvel_web_pull_point_depth_effect(
    bool has_depth_attachment, bool depth_write_mask,
    bool depth_accepts, bool alpha_accepts,
    uint32_t old_depth, uint32_t draw_depth)
{
    if (!has_depth_attachment || !depth_write_mask || !depth_accepts || !alpha_accepts)
        return MARVEL_WEB_POINT_DEPTH_NO_STORE;
    return old_depth == draw_depth
        ? MARVEL_WEB_POINT_DEPTH_SAME_VALUE_STORE
        : MARVEL_WEB_POINT_DEPTH_CHANGED_VALUE_STORE;
}

#endif
