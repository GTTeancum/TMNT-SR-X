#ifndef MARVEL_WEB_PULL_TIP_SOURCE_POINT_H
#define MARVEL_WEB_PULL_TIP_SOURCE_POINT_H

#include "cooked_animation_read.h"
#include "opening_texture_xnb_meta.h"

/* Restrict a genuine resolved source point to the actual selected
 * ordinary retained tip's positive authored Rect and Color LOD0.
 * Caller authenticates the frame's texture variant, actual winning
 * texture, full accepted metadata and absolute PointClamp address;
 * this does not resolve, clamp or wrap coordinates. A neighboring
 * texel or a crop crossing the image edge is outside this subset.
 * Output is a decoded byte offset, disjoint from the held inputs.
 * No payload read or inference of native/raster/asset equivalence. */
static inline bool marvel_web_pull_tip_source_point_offset(
    const MarvelCookedFrame *frame, const MxtMeta *texture,
    uint32_t atlas_x, uint32_t atlas_y, uint32_t *decoded_offset)
{
    if (!frame || !texture || !decoded_offset)
        return false;
    const MarvelCookedRect c=frame->atlas_rect;
    if (c.x<0 || c.y<0 || c.w<=0 || c.h<=0)
        return false;
    const uint32_t x=(uint32_t)c.x,y=(uint32_t)c.y;
    const uint32_t w=(uint32_t)c.w,h=(uint32_t)c.h;
    if (x>texture->width || y>texture->height ||
        w>texture->width-x || h>texture->height-y ||
        atlas_x<x || atlas_y<y || atlas_x-x>=w || atlas_y-y>=h)
        return false;
    return mxt_color_mip0_point_offset(texture,atlas_x,atlas_y,decoded_offset);
}

#endif
