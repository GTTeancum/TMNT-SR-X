#ifndef MARVEL_TSTG_RAW_WORLD_TILE_H
#define MARVEL_TSTG_RAW_WORLD_TILE_H

#include "marvel_tstg_terrain_receipt.h"

typedef enum {
    MARVEL_TSTG_RAW_TILE_UNAVAILABLE,
    MARVEL_TSTG_RAW_TILE_OUTSIDE,
    MARVEL_TSTG_RAW_TILE_PRESENT
} MarvelTstgRawTileResult;

typedef struct {
    uint16_t heightmap_flags;
    uint16_t collision_mask;
    uint16_t flipped_collision_mask;
    bool has_tile_id;
    uint8_t tile_id;  /* inspect only when has_tile_id is true */
} MarvelTstgRawTile;

/* Caller passes actual raw tile coordinates from the original visited
 * query, not X/Y floats. No clamp, world-floor reprojection, diagonal
 * neighbor, or invented Invalid/Empty semantics. Keep the preflight
 * receipt and its decoded same-generation Stage backing retained.
 * Only PRESENT changes out, which is separate caller storage. */
static inline MarvelTstgRawTileResult marvel_tstg_raw_world_tile(
    const MarvelTstgTerrainReceipt *receipt, const CollisionMap *map,
    int column, int row, MarvelTstgRawTile *out)
{
    MarvelTstgFloorView admitted;
    if (!out || !marvel_tstg_terrain_bind_floor(receipt, map, &admitted) ||
        admitted.map->width > INT16_MAX || admitted.map->height > INT16_MAX)
        return MARVEL_TSTG_RAW_TILE_UNAVAILABLE;
    if (column < 0 || column >= map->width || row < 0 || row >= map->height)
        return MARVEL_TSTG_RAW_TILE_OUTSIDE;

    const size_t cells = (size_t)map->width * (size_t)map->height;
    const size_t entry_count = (cells + 31) / 32;
    const size_t logical = (size_t)row * (size_t)map->width + (size_t)column;
    size_t raw_i, flip_i;
    uint32_t flags;
    if (!map->tileMasks || !map->tileMasksFlipped ||
        !marvel_tstg_floor_flags(&admitted, logical, &flags) ||
        !marvel_tstg_floor_plane_cell(map->strips[MAP_TILE_MASKS],
                                     receipt->planes[MAP_TILE_MASKS].extent,
                                     entry_count, logical, &raw_i) ||
        !marvel_tstg_floor_plane_cell(map->strips[MAP_TILE_MASKS_FLIPPED],
                                     receipt->planes[MAP_TILE_MASKS_FLIPPED].extent,
                                     entry_count, logical, &flip_i))
        return MARVEL_TSTG_RAW_TILE_UNAVAILABLE;

    const MarvelTstgFloorExtent ids = receipt->planes[MAP_TILE_IDS].extent;
    MarvelTstgRawTile result = {
        .heightmap_flags = (uint16_t)flags,
        .collision_mask = map->tileMasks[raw_i],
        .flipped_collision_mask = map->tileMasksFlipped[flip_i]
    };
    if (ids.distinct_strips) {
        size_t id_i;
        if (!map->tileIds ||
            !marvel_tstg_floor_plane_cell(map->strips[MAP_TILE_IDS], ids,
                                         entry_count, logical, &id_i))
            return MARVEL_TSTG_RAW_TILE_UNAVAILABLE;
        result.has_tile_id = true;
        result.tile_id = map->tileIds[id_i];
    } else if (ids.lookup_entries || map->tileIds || map->strips[MAP_TILE_IDS]) {
        return MARVEL_TSTG_RAW_TILE_UNAVAILABLE;
    }

    *out = result;
    return MARVEL_TSTG_RAW_TILE_PRESENT;
}

#endif
