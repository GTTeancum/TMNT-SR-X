#include "marvel_stage01_tstg_heightmap.h"

typedef enum {
    HEIGHTS, FLAGS, PIT_HEIGHTS, TILE_MASKS, TILE_MASKS_FLIPPED, TILE_IDS
} TerrainPlane;

static bool source_tile(const MarvelCookedTileLayer *collision, size_t index,
                        unsigned *id, MarvelCookedTileMask *mask)
{
    const size_t width = (size_t)collision->width;
    int32_t tile;
    uint8_t effect;

    if (!marvel_cooked_tile_word(collision, (int)(index % width),
                                 (int)(index / width), &tile, &effect) ||
        tile < 0 || tile > UINT8_MAX ||
        !marvel_stage01_collision_mask(NULL, tile, effect, mask) ||
        mask->mask > UINT16_MAX || mask->mask_with_flip > UINT16_MAX)
        return false;
    *id = (unsigned)tile;
    return true;
}

/* Validate the full counted source, including both raw tile masks,
 * before writing anything. A missing or unsupported cell is not zero. */
static bool admitted(const MarvelStage01NativeContent *source)
{
    if (!source || !source->has_collision || !source->height_rows)
        return false;
    const MarvelCookedTileLayer *collision = &source->collision;
    if (collision->width <= 0 || collision->height <= 1 ||
        collision->tile_scale <= 0 ||
        !marvel_cooked_string_equals(collision->tileset_asset, "Editor\\collisionkit") ||
        (size_t)collision->width > SIZE_MAX / (size_t)collision->height ||
        source->height_count != (size_t)collision->width * (size_t)collision->height)
        return false;

    for (size_t i = 0; i < source->height_count; ++i) {
        unsigned id;
        MarvelCookedTileMask mask;
        if (source->height_rows[i].flag > UINT16_MAX ||
            !source_tile(collision, i, &id, &mask))
            return false;
    }
    return true;
}

static bool plane_value(const MarvelStage01NativeContent *source, size_t index,
                        TerrainPlane plane, int32_t *out)
{
    const MarvelCookedHeight *cell = &source->height_rows[index];
    switch (plane) {
    case HEIGHTS:     *out = cell->height; return true;
    case FLAGS:       *out = (int32_t)cell->flag; return true;
    case PIT_HEIGHTS: *out = cell->pit_detection_height; return true;
    default: {
        unsigned id;
        MarvelCookedTileMask t;
        if (!source_tile(&source->collision, index, &id, &t))
            return false;
        switch (plane) {
        case TILE_MASKS:         *out = (int32_t)t.mask; return true;
        case TILE_MASKS_FLIPPED: *out = (int32_t)t.mask_with_flip; return true;
        case TILE_IDS:           *out = (int32_t)id; return true;
        default:                 return false;
        }
    }
    }
}

bool marvel_stage01_write_tstg_heightmap_json(
    FILE *provisional, const MarvelStage01NativeContent *source)
{
    static const char *const names[] = {
        "heights", "flags", "pitHeights", "tileMasks", "tileMasksFlipped", "tileIds"
    };
    if (!provisional || !admitted(source))
        return false;

    const MarvelCookedTileLayer *collision = &source->collision;
    if (fprintf(provisional, "{\"width\":%d,\"height\":%d,\"tileSize\":%d",
                (int)collision->width, (int)collision->height,
                (int)collision->tile_scale) < 0)
        return false;

    /* Keep native writer order and original row order. In particular,
     * do not substitute the art tile size, shift rows for native floor
     * queries, or serialize the source-only screen-space height. */
    for (size_t p = 0; p < sizeof names / sizeof names[0]; ++p) {
        if (fprintf(provisional, ",\"%s\":[", names[p]) < 0)
            return false;
        for (size_t i = 0; i < source->height_count; ++i) {
            int32_t v;
            if (!plane_value(source, i, (TerrainPlane)p, &v) ||
                fprintf(provisional, "%s%ld", i ? "," : "", (long)v) < 0)
                return false;
        }
        if (fputc(']', provisional) == EOF)
            return false;
    }
    return fputs("}", provisional) != EOF && !ferror(provisional);
}
