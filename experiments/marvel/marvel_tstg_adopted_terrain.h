#ifndef MARVEL_TSTG_ADOPTED_TERRAIN_H
#define MARVEL_TSTG_ADOPTED_TERRAIN_H

#include "stage.h"
#include "marvel_tstg_terrain_span.h"
#include "marvel_tstg_terrain_receipt.h"

typedef struct {
    const uint8_t *decoded;
    size_t size;
    MarvelTstgTerrainReceipt terrain;
} MarvelTstgAdoptedTerrain;

/* Preflight the exact owner-admitted room bytes, before the unbounded
 * native terrain reader. This validates terrain, not every Stage table. */
static inline bool marvel_tstg_preflight_adoptable_terrain(
    const uint8_t *decoded, size_t size, MarvelTstgAdoptedTerrain *out)
{
    MarvelTstgTerrainSpan span;
    MarvelTstgAdoptedTerrain pending = { .decoded = decoded, .size = size };

    if (!out || !marvel_tstg_locate_terrain(decoded, size, &span) ||
        !marvel_tstg_terrain_receipt(decoded + span.offset, span.size,
            span.width, span.height, span.tile_size, &pending.terrain))
        return false;
    *out = pending;
    return true;
}

/* The genuine room owner supplies the actual adopted Stage and actual
 * retained decode extent, not one reconstructed from file or header.
 * Owner pins one generation through both calls and all resulting reads;
 * pointer equality alone does not authenticate a live room or lifetime.
 * Keep output disjoint from the retained source and owner state. */
static inline bool marvel_tstg_bind_adopted_terrain(
    const MarvelTstgAdoptedTerrain *prepared, const Stage *actual_stage,
    size_t actual_decode_size, MarvelTstgFloorView *out)
{
    if (!prepared || !prepared->decoded || !actual_stage || !out ||
        actual_decode_size != prepared->size ||
        actual_stage->blob != prepared->decoded ||
        (const void *)actual_stage->hdr != (const void *)prepared->decoded)
        return false;
    return marvel_tstg_terrain_bind_floor(&prepared->terrain, &actual_stage->map, out);
}

#endif
