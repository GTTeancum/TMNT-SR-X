#ifndef MARVEL_TSTG_WORLD_FLOOR_H
#define MARVEL_TSTG_WORLD_FLOOR_H

#include "physics.h"
#include "marvel_world_floor_index.h"

typedef struct {
    size_t lookup_entries;
    uint32_t distinct_strips;
} MarvelTstgFloorExtent;

typedef struct {
    const CollisionMap *map;
    MarvelTstgFloorExtent heights, flags, pits;
} MarvelTstgFloorView;

typedef struct {
    int16_t height, pit_height;
    uint16_t flags;
} MarvelTstgFloorSample;

static inline bool marvel_tstg_floor_plane_cell(
    const uint16_t *lookup, MarvelTstgFloorExtent extent,
    size_t needed_entries, size_t row, size_t *out)
{
    if (!lookup || extent.lookup_entries != needed_entries ||
        !extent.distinct_strips || extent.distinct_strips > UINT16_MAX ||
        (row >> 5) >= extent.lookup_entries)
        return false;
    const uint16_t id = lookup[row >> 5];
    if (id >= extent.distinct_strips)
        return false;
    *out = (size_t)id * 32 + (row & 31);
    return true;
}

static inline bool marvel_tstg_floor_flags(
    const void *opaque, size_t row, uint32_t *out)
{
    const MarvelTstgFloorView *view = opaque;
    const CollisionMap *map = view->map;
    const size_t cells = (size_t)map->width * (size_t)map->height;
    size_t i;
    if (row >= cells || !map->flags ||
        !marvel_tstg_floor_plane_cell(map->strips[MAP_FLAGS], view->flags,
                                     (cells + 31) / 32, row, &i))
        return false;
    *out = map->flags[i];
    return true;
}

/* Use only the real retained CollisionMap of an admitted Marvel
 * Stage. Extents must be obtained from that same validated Stage
 * allocation, not reconstructed from pointers. Keep the full backing
 * and its generation alive through the read. This does not admit
 * foreign bytes, install a hook, synthesize a floor for absent planes,
 * or implement wall sweep, raw tile sampling or screen-space height. */
static inline bool marvel_tstg_world_floor(
    const MarvelTstgFloorView *view, float wx, float wy,
    MarvelTstgFloorSample *out)
{
    if (!view || !view->map || !out)
        return false;
    const CollisionMap *map = view->map;
    size_t row;
    if (!marvel_world_floor_index(map->width, map->height, map->tileSize,
                                  wx, wy, marvel_tstg_floor_flags, view, &row))
        return false;

    const size_t cells = (size_t)map->width * (size_t)map->height;
    const size_t needed = (cells + 31) / 32;
    size_t height_i, pit_i;
    uint32_t flags;
    if (!map->heights || !map->pitHeights ||
        !marvel_tstg_floor_flags(view, row, &flags) ||
        !marvel_tstg_floor_plane_cell(map->strips[MAP_HEIGHTS], view->heights,
                                     needed, row, &height_i) ||
        !marvel_tstg_floor_plane_cell(map->strips[MAP_PIT_HEIGHTS], view->pits,
                                     needed, row, &pit_i))
        return false;

    *out = (MarvelTstgFloorSample){map->heights[height_i], map->pitHeights[pit_i],
                                    (uint16_t)flags};
    return true;
}

#endif
