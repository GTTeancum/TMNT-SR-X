#ifndef MARVEL_WEB_PULL_POINT_RGBA8_BORROW_H
#define MARVEL_WEB_PULL_POINT_RGBA8_BORROW_H

#include <stdbool.h>
#include <stddef.h>

#include "../../xbox/render/texel.h"
#include "marvel_web_pull_point_footprint.h"

/* Structural bound only. The live owner, successful direct decode,
 * readable bytes and stable descriptor remain caller obligations. */
static inline bool marvel_web_pull_rgba8_backing_matches(
    const C3D_Tex *tex, const void *retained_base, size_t retained_extent)
{
    if (!tex || !retained_base || tex->fmt != GPU_RGBA8 ||
        tex->data != retained_base)
        return false;

    const unsigned w = tex->width, h = tex->height;
    if (w < 8 || h < 8 || w > 1024 || h > 1024 ||
        (w & (w - 1u)) || (h & (h - 1u)))
        return false;

    const size_t bytes = (size_t)(w * h) * 4u;
    return tex->size == bytes && retained_extent == bytes;
}

/* One already resolved integer point address in retained, fully decoded,
 * ordinary direct Xbox RGBA8. Caller owns the exact readable backing
 * and keeps descriptor/base unmodified for this synchronous read, with
 * output disjoint. Extent and pointer checks do not establish ownership,
 * sampler choice, UV, asset winner, palette/TD or source-pixel identity. */
static inline bool marvel_web_pull_borrowed_point_rgba8(
    const C3D_Tex *tex, const void *retained_base, size_t retained_extent,
    unsigned x, unsigned y, uint32_t *out)
{
    if (!out || !marvel_web_pull_rgba8_backing_matches(tex, retained_base, retained_extent) ||
        x >= tex->width || y >= tex->height)
        return false;

    const unsigned w = tex->width, texels = w * tex->height;
    const unsigned at = tiledX(x) + tiledY(y, w);
    if (at >= texels)
        return false;
    *out = textureColor(retained_base, GPU_RGBA8, at, NULL);
    return true;
}

typedef enum {
    MARVEL_WEB_POINT_RGBA8_UNQUALIFIED,
    MARVEL_WEB_POINT_RGBA8_NOT_COVERED,
    MARVEL_WEB_POINT_RGBA8_SAMPLED
} MarvelWebPointRgba8Result;

/* Compose one genuine same-submission input and exact held ordinary
 * RGBA8 descriptor/backing. Caller authenticates their relationship and
 * direct nearest path, true angle/pivot, viewport and lifetimes. Matching
 * dimensions/filter alone cannot do that. Output must be disjoint from
 * submission, descriptor and retained backing. No color/depth/alpha effects,
 * fetch on noncoverage, draw, mounted-state or source FNA parity claim. */
static inline MarvelWebPointRgba8Result marvel_web_pull_point_submission_rgba8(
    const MarvelWebPointSubmission *submission, const C3D_Tex *tex,
    const void *retained_base, size_t retained_extent,
    uint32_t screen_x, uint32_t screen_y, uint32_t *out_texel)
{
    if (!submission || !out_texel ||
        !marvel_web_pull_rgba8_backing_matches(tex, retained_base, retained_extent) ||
        tex->filter != GPU_NEAREST ||
        submission->backing_width != tex->width || submission->backing_height != tex->height ||
        screen_x >= submission->viewport_width || screen_y >= submission->viewport_height)
        return MARVEL_WEB_POINT_RGBA8_UNQUALIFIED;

    MarvelWebPointSubmissionMap map;
    const MarvelWebPointFootprintResult footprint =
        marvel_web_pull_point_submission_map(submission, &map);
    if (footprint == MARVEL_WEB_POINT_EMPTY)
        return MARVEL_WEB_POINT_RGBA8_NOT_COVERED;
    if (footprint != MARVEL_WEB_POINT_BOUNDED)
        return MARVEL_WEB_POINT_RGBA8_UNQUALIFIED;

    MarvelWebPointTexel coordinate;
    const MarvelWebPointAddressResult address =
        marvel_web_pull_point_address(&map, screen_x, screen_y, &coordinate);
    if (address == MARVEL_WEB_POINT_ADDRESS_NOT_COVERED)
        return MARVEL_WEB_POINT_RGBA8_NOT_COVERED;
    if (address != MARVEL_WEB_POINT_ADDRESS_MAPPED ||
        !marvel_web_pull_borrowed_point_rgba8(tex, retained_base, retained_extent,
                                              coordinate.x, coordinate.y, out_texel))
        return MARVEL_WEB_POINT_RGBA8_UNQUALIFIED;
    return MARVEL_WEB_POINT_RGBA8_SAMPLED;
}

#endif
