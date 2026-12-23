#ifndef MARVEL_STAGE01_TSTG_TERRAIN_MATCH_H
#define MARVEL_STAGE01_TSTG_TERRAIN_MATCH_H

#include "cooked_stage01_content.h"
#include "marvel_tstg_terrain_receipt.h"

static inline bool marvel_tstg_terrain_sample_cell(
    const MarvelTstgTerrainPlane *plane, size_t entries, size_t logical,
    size_t *out)
{
    if (!plane || !out || !plane->lookup || !plane->samples ||
        plane->extent.lookup_entries != entries ||
        !plane->extent.distinct_strips ||
        plane->extent.distinct_strips > UINT16_MAX || (logical >> 5) >= entries)
        return false;
    const uint16_t id = marvel_tstg_terrain_le16(plane->lookup + (logical >> 5) * 2);
    if (id >= plane->extent.distinct_strips)
        return false;
    *out = (size_t)id * 32 + (logical & 31);
    return true;
}

static inline bool marvel_tstg_terrain_cell_equals(
    const MarvelTstgTerrainPlane *plane, size_t entries, size_t logical,
    uint16_t expected)
{
    size_t cell;
    return marvel_tstg_terrain_sample_cell(plane, entries, logical, &cell) &&
           marvel_tstg_terrain_le16(plane->samples + cell * 2) == expected;
}

static inline bool marvel_stage01_terrain_speed_id(int32_t id)
{
    return id == 11 || id == 12 || id == 19 || id == 20;
}

/* Compare the actual canonical typed New York collision with an exact
 * preflighted v5 terrain receipt. Owner retains both source and output
 * allocations and proves they refer to the same authorized room.
 * This is packed-value correspondence, not a loader, source-to-room
 * identity producer, or proof of native wall/height query parity.
 * The source-only screen-space height isn't in the v5 room format. */
static inline bool marvel_stage01_tstg_terrain_matches(
    const MarvelStage01NativeContent *source,
    const MarvelTstgTerrainReceipt *receipt)
{
    if (!source || !receipt || !source->has_collision || !source->height_rows)
        return false;
    const MarvelCookedTileLayer *collision = &source->collision;
    if (collision->width <= 0 || collision->height <= 1 ||
        collision->tile_scale <= 0 ||
        !marvel_cooked_string_equals(collision->tileset_asset, "Editor\\collisionkit") ||
        receipt->width != collision->width || receipt->height != collision->height ||
        receipt->tile_size != collision->tile_scale)
        return false;
    const size_t width = (size_t)collision->width;
    const size_t cells = width * (size_t)collision->height;
    const size_t entries = (cells + 31) / 32;
    if (source->height_count != cells)
        return false;

    const MarvelTstgTerrainPlane *planes = receipt->planes;
    const MarvelTstgTerrainPlane *ids = &planes[MAP_TILE_IDS];
    if (!ids->extent.distinct_strips &&
        (ids->lookup || ids->samples || ids->extent.lookup_entries))
        return false;
    for (size_t logical = 0; logical < cells; ++logical) {
        const MarvelCookedHeight *row = &source->height_rows[logical];
        int32_t tile;
        uint8_t effect;
        MarvelCookedTileMask masks;
        if (!marvel_cooked_tile_word(collision, (int)(logical % width),
                                     (int)(logical / width), &tile, &effect) ||
            tile < 0 || tile > UINT8_MAX ||
            !marvel_stage01_collision_mask(NULL, tile, effect, &masks) ||
            row->flag > UINT16_MAX || masks.mask > UINT16_MAX ||
            masks.mask_with_flip > UINT16_MAX ||
            !marvel_tstg_terrain_cell_equals(&planes[MAP_HEIGHTS], entries,
                                            logical, (uint16_t)row->height) ||
            !marvel_tstg_terrain_cell_equals(&planes[MAP_FLAGS], entries,
                                            logical, (uint16_t)row->flag) ||
            !marvel_tstg_terrain_cell_equals(&planes[MAP_PIT_HEIGHTS], entries,
                                            logical, (uint16_t)row->pit_detection_height) ||
            !marvel_tstg_terrain_cell_equals(&planes[MAP_TILE_MASKS], entries,
                                            logical, (uint16_t)masks.mask) ||
            !marvel_tstg_terrain_cell_equals(&planes[MAP_TILE_MASKS_FLIPPED], entries,
                                            logical, (uint16_t)masks.mask_with_flip))
            return false;
        if (ids->extent.distinct_strips) {
            size_t cell;
            if (!marvel_tstg_terrain_sample_cell(ids, entries, logical, &cell) ||
                ids->samples[cell] != (uint8_t)tile)
                return false;
        } else if (marvel_stage01_terrain_speed_id(tile)) {
            return false;
        }
    }
    return true;
}

#endif
