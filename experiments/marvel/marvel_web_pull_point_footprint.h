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


typedef struct {
    bool x_reversed, y_reversed;
} MarvelWebPointUVOrientation;

/* Direction-only witness from the actual C2D_Image subtexture endpoints
 * and submitted signed unit scales. Xbox treats top<bottom as a rotated
 * atlas discriminator, not ordinary vertical mirroring. Reject rotated or
 * degenerate UVs instead of folding them into this Cartesian footprint.
 * Caller still proves actual integer texel endpoints and submitted pose. */
static inline bool marvel_web_pull_point_uv_orientation(
    float left, float right, float top, float bottom, float scale_x, float scale_y,
    MarvelWebPointUVOrientation *out)
{
    if (!out || !(left >= 0.0f && left <= 1.0f && right >= 0.0f && right <= 1.0f &&
                  top <= 1.0f && bottom >= 0.0f && top > bottom) || left == right ||
        !(scale_x == 1.0f || scale_x == -1.0f) ||
        !(scale_y == 1.0f || scale_y == -1.0f))
        return false;

    const bool endpoint_reflects_x = right < left;
    *out = (MarvelWebPointUVOrientation){
        endpoint_reflects_x != (scale_x < 0.0f),
        scale_y < 0.0f
    };
    return true;
}

typedef struct {
    MarvelWebPointFootprint x, y;
    MarvelWebPointUVOrientation orientation;
} MarvelWebPointUVCrop;

/* Recover the exact integral native crop from a positively identified
 * ordinary point submission. Width/height are the given subtexture
 * destination extents before unit scale, not inferred from UV length.
 * A fit and the canonical normalization must both match. No texture
 * sampling, destination positioning, state or authored-art proof. */
static inline bool marvel_web_pull_point_uv_crop(
    float left, float right, float top, float bottom, float scale_x, float scale_y,
    uint32_t backing_width, uint32_t backing_height,
    uint32_t sub_width, uint32_t sub_height, MarvelWebPointUVCrop *out)
{
    MarvelWebPointUVOrientation orientation;
    if (!out || !backing_width || !backing_height || backing_width > 1024 ||
        backing_height > 1024 || (backing_width & (backing_width - 1u)) ||
        (backing_height & (backing_height - 1u)) || !sub_width || !sub_height ||
        !marvel_web_pull_point_uv_orientation(left, right, top, bottom,
                                              scale_x, scale_y, &orientation))
        return false;

    const float w = (float)backing_width, h = (float)backing_height;
    const uint32_t u0 = (uint32_t)(left * w), u1 = (uint32_t)(right * w);
    const uint32_t v0 = (uint32_t)((1.0f - top) * h), v1 = (uint32_t)((1.0f - bottom) * h);
    /* Check the actual endpoints, not just successful truncation. */
    if ((float)u0 / w != left || (float)u1 / w != right ||
        1.0f - (float)v0 / h != top || 1.0f - (float)v1 / h != bottom)
        return false;

    const uint32_t first_u = u0 < u1 ? u0 : u1, end_u = u0 < u1 ? u1 : u0;
    if (end_u - first_u != sub_width || v1 < v0 || v1 - v0 != sub_height)
        return false;
    *out = (MarvelWebPointUVCrop){{first_u, end_u}, {v0, v1}, orientation};
    return true;
}
#endif
