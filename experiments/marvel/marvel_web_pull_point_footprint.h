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
    uint32_t first, end; /* half-open interval in the named screen or texel space */
} MarvelWebPointFootprint;

typedef struct {
    MarvelWebPointFootprint screen;
    MarvelWebPointFootprint texels;
    bool actual_reversed;
} MarvelWebPointAxisMap;

/* One axis of the qualified Xbox direct nearest route: actual integral
 * zero-angle, zero-pivot 1:1 submission, ordinary atlas orientation and
 * an exact endpoint representation in its power-of-two backing. Caller
 * proves this path/state and supplies the final submitted origin, not the
 * actor position or an inferred SpriteEffects destination. authored_first
 * is the actual submitted crop's first texel in this native backing,
 * not an uncooked atlas origin. No asset read,
 * draw, original FNA raster claim, or result on EMPTY/UNQUALIFIED. */
static inline MarvelWebPointFootprintResult marvel_web_pull_point_axis_map(
    int32_t submitted_origin, uint32_t authored_first, uint32_t extent,
    uint32_t backing_extent, uint32_t viewport_extent, bool actual_uv_reversed,
    MarvelWebPointAxisMap *out)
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
    const MarvelWebPointFootprint texels = actual_uv_reversed ?
        (MarvelWebPointFootprint){authored_first + extent - local_end,
                                  authored_first + extent - local_first} :
        (MarvelWebPointFootprint){authored_first + local_first, authored_first + local_end};
    *out = (MarvelWebPointAxisMap){{(uint32_t)first, (uint32_t)end}, texels, actual_uv_reversed};
    return MARVEL_WEB_POINT_BOUNDED;
}

static inline MarvelWebPointFootprintResult marvel_web_pull_point_footprint(
    int32_t submitted_origin, uint32_t authored_first, uint32_t extent,
    uint32_t backing_extent, uint32_t viewport_extent, bool actual_uv_reversed,
    MarvelWebPointFootprint *out)
{
    if (!out)
        return MARVEL_WEB_POINT_UNQUALIFIED;
    MarvelWebPointAxisMap map;
    const MarvelWebPointFootprintResult result = marvel_web_pull_point_axis_map(
        submitted_origin, authored_first, extent, backing_extent, viewport_extent,
        actual_uv_reversed, &map);
    if (result == MARVEL_WEB_POINT_BOUNDED)
        *out = map.texels;
    return result;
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

typedef enum {
    MARVEL_WEB_POINT_IMAGE_AT,
    MARVEL_WEB_POINT_IMAGE_AT_ROTATED_ZERO_ANGLE
} MarvelWebPointPlacement;

/* One actual submitted axis. DrawImageAt supplies origin directly.
 * DrawImageAtRotated at angle zero first subtracts signed extent/2,
 * even on a flipped axis. Require an exact integral placed result in
 * the native point-footprint domain. Not an authored pose projection;
 * caller proves actual backend call, subtexture and angle. */
static inline bool marvel_web_pull_point_placed_origin(
    MarvelWebPointPlacement actual_call, float input_coordinate,
    uint32_t actual_sub_extent, float signed_unit_scale, int32_t *out)
{
    if (!out || !actual_sub_extent || actual_sub_extent > 1024 ||
        !(signed_unit_scale == 1.0f || signed_unit_scale == -1.0f) ||
        !(input_coordinate >= -2048.0f && input_coordinate <= 2048.0f))
        return false;

    /* Use doubled integer coordinates after verifying exact halves. */
    const float doubled = input_coordinate * 2.0f;
    int32_t origin_twice = (int32_t)doubled;
    if ((float)origin_twice != doubled)
        return false;

    if (actual_call == MARVEL_WEB_POINT_IMAGE_AT_ROTATED_ZERO_ANGLE) {
        const int32_t span = (int32_t)actual_sub_extent;
        origin_twice -= signed_unit_scale < 0.0f ? -span : span;
    } else if (actual_call != MARVEL_WEB_POINT_IMAGE_AT) {
        return false;
    }
    if (origin_twice < -2048 || origin_twice > 2048 || origin_twice % 2)
        return false;
    *out = origin_twice / 2;
    return true;
}

typedef struct {
    MarvelWebPointPlacement actual_call;
    float x, y, scale_x, scale_y;
    float uv_left, uv_right, uv_top, uv_bottom;
    uint32_t backing_width, backing_height;
    uint32_t sub_width, sub_height;
    uint32_t viewport_width, viewport_height;
} MarvelWebPointSubmission;

typedef struct {
    MarvelWebPointFootprint x, y;
} MarvelWebPointSampledRect;

typedef struct {
    MarvelWebPointAxisMap x, y;
} MarvelWebPointSubmissionMap;

/* One coherent value witness from the same actual native image
 * submission, bound backing and logical viewport. Call only for the
 * previously qualified direct nearest route, with true zero angle and
 * its unchanged descriptor/state through paint. This does not observe
 * those facts, submit a draw, compare against FNA or prove its texture
 * identity/content. A real empty rectangle is distinct from an
 * unsupported axis; only BOUNDED publishes both complete axis maps. */
static inline MarvelWebPointFootprintResult marvel_web_pull_point_submission_map(
    const MarvelWebPointSubmission *s, MarvelWebPointSubmissionMap *out)
{
    MarvelWebPointUVCrop crop;
    int32_t x, y;
    if (!s || !out ||
        !marvel_web_pull_point_uv_crop(s->uv_left, s->uv_right, s->uv_top, s->uv_bottom,
                                       s->scale_x, s->scale_y, s->backing_width, s->backing_height,
                                       s->sub_width, s->sub_height, &crop) ||
        !marvel_web_pull_point_placed_origin(s->actual_call, s->x, s->sub_width, s->scale_x, &x) ||
        !marvel_web_pull_point_placed_origin(s->actual_call, s->y, s->sub_height, s->scale_y, &y))
        return MARVEL_WEB_POINT_UNQUALIFIED;

    MarvelWebPointSubmissionMap staged;
    const MarvelWebPointFootprintResult xr = marvel_web_pull_point_axis_map(
        x, crop.x.first, s->sub_width, s->backing_width, s->viewport_width,
        crop.orientation.x_reversed, &staged.x);
    const MarvelWebPointFootprintResult yr = marvel_web_pull_point_axis_map(
        y, crop.y.first, s->sub_height, s->backing_height, s->viewport_height,
        crop.orientation.y_reversed, &staged.y);
    if (xr == MARVEL_WEB_POINT_UNQUALIFIED || yr == MARVEL_WEB_POINT_UNQUALIFIED)
        return MARVEL_WEB_POINT_UNQUALIFIED;
    if (xr == MARVEL_WEB_POINT_EMPTY || yr == MARVEL_WEB_POINT_EMPTY)
        return MARVEL_WEB_POINT_EMPTY;
    *out = staged;
    return MARVEL_WEB_POINT_BOUNDED;
}

/* Compatibility projection of the identical admitted submission map. */
static inline MarvelWebPointFootprintResult marvel_web_pull_point_submission_footprint(
    const MarvelWebPointSubmission *s, MarvelWebPointSampledRect *out)
{
    if (!out)
        return MARVEL_WEB_POINT_UNQUALIFIED;
    MarvelWebPointSubmissionMap map;
    const MarvelWebPointFootprintResult result = marvel_web_pull_point_submission_map(s, &map);
    if (result == MARVEL_WEB_POINT_BOUNDED)
        *out = (MarvelWebPointSampledRect){map.x.texels, map.y.texels};
    return result;
}

static inline bool marvel_web_pull_point_axis_shape(const MarvelWebPointAxisMap *axis)
{
    return axis && axis->screen.first < axis->screen.end &&
        axis->texels.first < axis->texels.end &&
        axis->screen.end - axis->screen.first == axis->texels.end - axis->texels.first;
}

typedef struct {
    uint32_t x, y;
} MarvelWebPointTexel;

typedef enum {
    MARVEL_WEB_POINT_ADDRESS_UNQUALIFIED,
    MARVEL_WEB_POINT_ADDRESS_NOT_COVERED,
    MARVEL_WEB_POINT_ADDRESS_MAPPED
} MarvelWebPointAddressResult;

/* Both axes must come from the same already-authenticated submission
 * and grid. A noncovered pixel has no address from this submission;
 * this does not mean a transparent texel, no other draw, or no color/Z.
 * Only MAPPED writes the coordinate. Does not fetch a texel. */
static inline MarvelWebPointAddressResult marvel_web_pull_point_address(
    const MarvelWebPointSubmissionMap *map, uint32_t screen_x, uint32_t screen_y,
    MarvelWebPointTexel *out)
{
    if (!map || !out || !marvel_web_pull_point_axis_shape(&map->x) ||
        !marvel_web_pull_point_axis_shape(&map->y))
        return MARVEL_WEB_POINT_ADDRESS_UNQUALIFIED;

    if (screen_x < map->x.screen.first || screen_x >= map->x.screen.end ||
        screen_y < map->y.screen.first || screen_y >= map->y.screen.end)
        return MARVEL_WEB_POINT_ADDRESS_NOT_COVERED;

    const uint32_t x = screen_x - map->x.screen.first;
    const uint32_t y = screen_y - map->y.screen.first;
    *out = (MarvelWebPointTexel){
        map->x.actual_reversed ? map->x.texels.end - 1u - x : map->x.texels.first + x,
        map->y.actual_reversed ? map->y.texels.end - 1u - y : map->y.texels.first + y
    };
    return MARVEL_WEB_POINT_ADDRESS_MAPPED;
}

typedef enum {
    MARVEL_WEB_POINT_MAP_UNQUALIFIED,
    MARVEL_WEB_POINT_MAP_DIFFERENT,
    MARVEL_WEB_POINT_MAP_SAME
} MarvelWebPointMapComparison;

/* Compare two already-observed nonempty unit point maps, in the same
 * screen and source texel namespaces. An equal sampled interval alone
 * does not identify which screen pixel samples which texel. This proves
 * addresses only: no source/target binding, filter, alpha, order or
 * visibility qualification. Fully clipped draws remain outside this
 * two-positive-map comparison. */
static inline MarvelWebPointMapComparison marvel_web_pull_point_compare_axis(
    const MarvelWebPointAxisMap *a, const MarvelWebPointAxisMap *b)
{
    if (!marvel_web_pull_point_axis_shape(a) || !marvel_web_pull_point_axis_shape(b))
        return MARVEL_WEB_POINT_MAP_UNQUALIFIED;
    const uint32_t n = a->screen.end - a->screen.first;

    if (a->screen.first != b->screen.first || a->screen.end != b->screen.end ||
        a->texels.first != b->texels.first || a->texels.end != b->texels.end ||
        (n > 1u && a->actual_reversed != b->actual_reversed))
        return MARVEL_WEB_POINT_MAP_DIFFERENT;
    return MARVEL_WEB_POINT_MAP_SAME;
}
#endif
