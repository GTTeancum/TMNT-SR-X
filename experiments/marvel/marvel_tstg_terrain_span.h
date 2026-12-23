#ifndef MARVEL_TSTG_TERRAIN_SPAN_H
#define MARVEL_TSTG_TERRAIN_SPAN_H
#include <stdbool.h>
#include <string.h>
#include "stage_format.h"

/* Offsets only; the caller retains the actual decoded Stage bytes through
 * the separate exact six-plane parser. Not a header/table content check or
 * a license to publish a native Stage before that parser accepts. */
typedef struct {
    size_t offset, size;
    uint16_t width, height, tile_size;
} MarvelTstgTerrainSpan;

static inline bool marvel_tstg_counted_skip(size_t *cursor, size_t limit,
                                            size_t count, size_t stride)
{
    if (!stride || *cursor > limit || count > (limit - *cursor) / stride)
        return false;
    *cursor += count * stride;
    return true;
}

static inline bool marvel_tstg_locate_terrain(const void *data, size_t size,
                                               MarvelTstgTerrainSpan *out)
{
    TstgHeader h;
    if (!data || !out || size < sizeof h)
        return false;
    memcpy(&h, data, sizeof h); /* native little-endian v5 target */
    if (h.magic != TSTG_MAGIC || h.version != TSTG_VERSION ||
        !h.hmWidth || !h.hmHeight || !h.hmTileSize || h.stringBytes > size)
        return false;
    const size_t after_path = size - h.stringBytes;
    if (h.pathCount > after_path / (2u * sizeof(float)))
        return false;
    const size_t end = after_path - (size_t)h.pathCount * 2u * sizeof(float);
    size_t at = sizeof h;
    const size_t sheets = tstgSheetTables(&h);
    if (at > end || sheets > end - at)
        return false;
    at += sheets;
    if (!marvel_tstg_counted_skip(&at, end, h.priorityCount, sizeof(TstgPriority)) ||
        !marvel_tstg_counted_skip(&at, end, h.animSetCount, sizeof(uint32_t)) ||
        !marvel_tstg_counted_skip(&at, end, h.imageCount, sizeof(TstgImage)) ||
        !marvel_tstg_counted_skip(&at, end, h.pieceCount, sizeof(TanmPiece)) ||
        !marvel_tstg_counted_skip(&at, end, h.spriteCount, sizeof(TstgSprite)) ||
        !marvel_tstg_counted_skip(&at, end, h.animCount, sizeof(TstgAnim)) ||
        !marvel_tstg_counted_skip(&at, end, h.objectCount, sizeof(TstgObject)) ||
        at == end)
        return false;
    *out = (MarvelTstgTerrainSpan){at, end - at, h.hmWidth, h.hmHeight, h.hmTileSize};
    return true;
}
#endif
