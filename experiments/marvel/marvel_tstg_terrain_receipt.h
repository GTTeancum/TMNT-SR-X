#ifndef MARVEL_TSTG_TERRAIN_RECEIPT_H
#define MARVEL_TSTG_TERRAIN_RECEIPT_H

#include "marvel_tstg_world_floor.h"

typedef struct {
    const uint8_t *lookup;
    const uint8_t *samples;
    MarvelTstgFloorExtent extent;
} MarvelTstgTerrainPlane;

typedef struct {
    int width, height, tile_size;
    MarvelTstgTerrainPlane planes[6];
} MarvelTstgTerrainReceipt;

static inline uint16_t marvel_tstg_terrain_le16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0] | (uint16_t)((uint16_t)p[1] << 8));
}

static inline uint32_t marvel_tstg_terrain_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 |
           (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

/* The actual v5 Stage admission owner supplies the exact terrain section
 * (after objects, before camera path) of the same retained canonical
 * Stage allocation. This is a bounded preflight of that section only.
 * Do not derive this span from an unverified native map or call the
 * unbounded stock reader to discover its end. On false out is unchanged. */
static inline bool marvel_tstg_terrain_receipt(
    const uint8_t *terrain, size_t bytes, int width, int height, int tile_size,
    MarvelTstgTerrainReceipt *out)
{
    if (!terrain || !out || (uintptr_t)terrain % 4 ||
        width <= 0 || width > INT16_MAX || height <= 1 || height > INT16_MAX ||
        tile_size <= 0 || tile_size > INT16_MAX)
        return false;

    const size_t cells = (size_t)width * (size_t)height;
    const size_t entries = (cells + 31) / 32;
    const size_t lookup_bytes = (entries * 2 + 3) & ~(size_t)3;
    MarvelTstgTerrainReceipt result = {
        .width = width, .height = height, .tile_size = tile_size
    };
    size_t at = 0;

    for (unsigned p = 0; p < 6; ++p) {
        if (bytes - at < 4)
            return false;
        const uint32_t count = marvel_tstg_terrain_le32(terrain + at);
        at += 4;
        if (!count) {
            /* Current canonical Stage01 writer only omits the optional
             * speed-modifier ID plane; required geometry cannot be absent. */
            if (p != MAP_TILE_IDS)
                return false;
            continue;
        }
        if (count > UINT16_MAX || lookup_bytes > bytes - at)
            return false;
        const uint8_t *lookup = terrain + at;
        at += lookup_bytes;
        /* Strip payloads are multiples of 32 bytes, so already aligned. */
        const size_t payload_bytes = (size_t)count * (p == MAP_TILE_IDS ? 32 : 64);
        if (payload_bytes > bytes - at)
            return false;
        for (size_t i = 0; i < entries; ++i)
            if (marvel_tstg_terrain_le16(lookup + i * 2) >= count)
                return false;

        result.planes[p] = (MarvelTstgTerrainPlane){
            lookup, terrain + at, {entries, count}
        };
        at += payload_bytes;
    }
    if (at != bytes)
        return false;
    *out = result;
    return true;
}

/* After the actual native Stage parser uses the same preflighted bytes,
 * pair the extents with the real decoded map. Pointer equality checks
 * shape, not ownership: keep the receipt and map allocated, immutable
 * and generation-matched while using the borrow. No file load or hook. */
static inline bool marvel_tstg_terrain_bind_floor(
    const MarvelTstgTerrainReceipt *receipt, const CollisionMap *map,
    MarvelTstgFloorView *out)
{
    if (!receipt || !map || !out || receipt->width <= 0 ||
        receipt->height <= 1 || receipt->tile_size <= 0 ||
        receipt->width != map->width || receipt->height != map->height ||
        receipt->tile_size != map->tileSize ||
        !receipt->planes[MAP_HEIGHTS].extent.distinct_strips ||
        !receipt->planes[MAP_FLAGS].extent.distinct_strips ||
        !receipt->planes[MAP_PIT_HEIGHTS].extent.distinct_strips)
        return false;
    const void *data[] = {
        map->heights, map->flags, map->pitHeights, map->tileMasks,
        map->tileMasksFlipped, map->tileIds
    };
    for (unsigned p = 0; p < 6; ++p)
        if ((const void *)receipt->planes[p].lookup != (const void *)map->strips[p] ||
            (const void *)receipt->planes[p].samples != data[p])
            return false;

    *out = (MarvelTstgFloorView){
        map, receipt->planes[MAP_HEIGHTS].extent,
        receipt->planes[MAP_FLAGS].extent, receipt->planes[MAP_PIT_HEIGHTS].extent
    };
    return true;
}

#endif
