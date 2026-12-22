#ifndef MARVEL_WEB_PULL_POINT_RGBA8_BORROW_H
#define MARVEL_WEB_PULL_POINT_RGBA8_BORROW_H

#include <stdbool.h>
#include <stddef.h>

#include "../../xbox/render/texel.h"

/* One already resolved integer point address in retained, fully decoded,
 * ordinary direct Xbox RGBA8. Caller owns the exact readable backing
 * and keeps descriptor/base unmodified for this synchronous read, with
 * output disjoint. Extent and pointer checks do not establish ownership,
 * sampler choice, UV, asset winner, palette/TD or source-pixel identity. */
static inline bool marvel_web_pull_borrowed_point_rgba8(
    const C3D_Tex *tex, const void *retained_base, size_t retained_extent,
    unsigned x, unsigned y, uint32_t *out)
{
    if (!tex || !retained_base || !out || tex->fmt != GPU_RGBA8 ||
        tex->data != retained_base)
        return false;

    const unsigned w = tex->width, h = tex->height;
    if (w < 8 || h < 8 || w > 1024 || h > 1024 ||
        (w & (w - 1u)) || (h & (h - 1u)) || x >= w || y >= h)
        return false;

    const unsigned texels = w * h;
    const size_t bytes = (size_t)texels * 4u;
    if (tex->size != bytes || retained_extent != bytes)
        return false;

    const unsigned at = tiledX(x) + tiledY(y, w);
    if (at >= texels)
        return false;
    *out = textureColor(retained_base, GPU_RGBA8, at, NULL);
    return true;
}

#endif
