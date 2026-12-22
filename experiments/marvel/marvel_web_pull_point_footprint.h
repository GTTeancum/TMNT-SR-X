#ifndef MARVEL_WEB_PULL_POINT_FOOTPRINT_H
#define MARVEL_WEB_PULL_POINT_FOOTPRINT_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_WEB_POINT_UNQUALIFIED,
    MARVEL_WEB_POINT_EMPTY,
    MARVEL_WEB_POINT_BOUNDED
} MarvelWebPointFootprintResult;

typedef struct {
    uint32_t first, end; /* half-open texel interval in the actual backing */
} MarvelWebPointFootprint;

/* One axis of the qualified Xbox direct nearest route: actual integral
 * zero-angle, zero-pivot 1:1 submission, ordinary atlas orientation and
 * an exact endpoint representation in its power-of-two backing. Caller
 * proves this path/state and supplies the final submitted origin, not the
 * actor position or an inferred SpriteEffects destination. authored_first
 * is the actual submitted crop's first texel in this native backing,
 * not an uncooked atlas origin. No asset read,
 * draw, original FNA raster claim, or result on EMPTY/UNQUALIFIED. */
static inline MarvelWebPointFootprintResult marvel_web_pull_point_footprint(
    int32_t submitted_origin, uint32_t authored_first, uint32_t extent,
    uint32_t backing_extent, uint32_t viewport_extent, bool actual_uv_reversed,
    MarvelWebPointFootprint *out)
{
    if (!out || submitted_origin < -1024 || submitted_origin > 1024 ||
        !extent || !backing_extent || backing_extent > 1024 ||
        (backing_extent & (backing_extent - 1u)) || !viewport_extent || viewport_extent > 1024 ||
        authored_first > backing_extent || extent > backing_extent - authored_first)
        return MARVEL_WEB_POINT_UNQUALIFIED;

    const int32_t quad_end = submitted_origin + (int32_t)extent;
    const int32_t first = submitted_origin < 0 ? 0 : submitted_origin;
    const int32_t end = quad_end > (int32_t)viewport_extent ? (int32_t)viewport_extent : quad_end;
    if (first >= end)
        return MARVEL_WEB_POINT_EMPTY;

    const uint32_t local_first = (uint32_t)(first - submitted_origin);
    const uint32_t local_end = (uint32_t)(end - submitted_origin);
    *out = actual_uv_reversed ?
        (MarvelWebPointFootprint){authored_first + extent - local_end,
                                  authored_first + extent - local_first} :
        (MarvelWebPointFootprint){authored_first + local_first, authored_first + local_end};
    return MARVEL_WEB_POINT_BOUNDED;
}

#endif
