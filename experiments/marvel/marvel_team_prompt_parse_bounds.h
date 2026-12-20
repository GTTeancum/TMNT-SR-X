#ifndef MARVEL_TEAM_PROMPT_PARSE_BOUNDS_H
#define MARVEL_TEAM_PROMPT_PARSE_BOUNDS_H

#include "marvel_team_prompt_frame_backing.h"

/* Bounds for immediate animDataParse reads, not a full asset validator.
 * Use only on the exact retained, positively selected product blob just
 * before passing that same pointer and extent to the native parser.
 * This neither selects a pack nor qualifies playback, sheet load or draw. */
static inline bool marvel_team_prompt_parse_bounds(const void *blob, size_t size)
{
    if (!blob || (uintptr_t)blob % _Alignof(TanmHeader) ||
        size < sizeof(TanmHeader) || size > (size_t)PTRDIFF_MAX)
        return false;

    const uint8_t *base = blob;
    TanmHeader h;
    memcpy(&h, base, sizeof(h));
    if (h.magic != TANM_MAGIC || h.version != TANM_VERSION)
        return false;
    if (h.variantCount && h.frameCount > SIZE_MAX / h.variantCount)
        return false;

    size_t at = sizeof(h);
    const uint8_t *unused, *anims, *frames, *boxes, *strings;
    if (!marvel_prompt_backing_section(base, size, &at, h.sheetCount, sizeof(uint32_t), &unused))
        return false;
    if (h.paletteGroups) {
        const size_t rows = h.paletteRows ? h.paletteRows : 1;
        if (rows > SIZE_MAX / h.paletteGroups ||
            !marvel_prompt_backing_section(base, size, &at, rows * h.paletteGroups, 1024, &unused) ||
            !marvel_prompt_backing_section(base, size, &at,
                                           ((size_t)h.sheetCount + 3u) & ~(size_t)3u, 1, &unused))
            return false;
    }
    if (!marvel_prompt_backing_section(base, size, &at, (size_t)h.variantCount * h.frameCount,
                                       sizeof(TanmFrameImage), &unused) ||
        !marvel_prompt_backing_section(base, size, &at, h.animCount, sizeof(TanmAnim), &anims) ||
        !marvel_prompt_backing_section(base, size, &at, h.frameCount, sizeof(TanmFrame), &frames) ||
        !marvel_prompt_backing_section(base, size, &at, h.pieceCount, sizeof(TanmPiece), &unused) ||
        !marvel_prompt_backing_section(base, size, &at, h.boxCount, sizeof(TanmBox), &boxes) ||
        !marvel_prompt_backing_section(base, size, &at, h.anchorCount, sizeof(TanmAnchor), &unused) ||
        !marvel_prompt_backing_section(base, size, &at, h.msgCount, sizeof(TanmMsg), &unused) ||
        !marvel_prompt_backing_section(base, size, &at, h.stringBytes, 1, &strings) || at != size)
        return false;

    /* buildNameIndex can dereference each clip name; buildAttackReach can
     * independently dereference reached attack boxes, not vulnerability boxes. */
    const bool name_index = h.animCount >= 8 && h.animCount < UINT16_MAX;
    uint32_t latest_name = 0;
    for (size_t i = 0; (name_index || h.boxCount) && i < h.animCount; ++i) {
        TanmAnim a;
        memcpy(&a, anims + i * sizeof(a), sizeof(a));
        if (name_index) {
            if (a.name >= h.stringBytes)
                return false;
            if (a.name > latest_name)
                latest_name = a.name;
        }
        if (!h.boxCount || !a.frameCount)
            continue;
        if (a.firstFrame >= h.frameCount || a.frameCount > h.frameCount - a.firstFrame)
            return false;
        for (size_t j = 0; j < a.frameCount; ++j) {
            TanmFrame f;
            memcpy(&f, frames + ((size_t)a.firstFrame + j) * sizeof(f), sizeof(f));
            if (!f.attackCount)
                continue;
            if (f.boxFirst >= h.boxCount || f.attackCount > h.boxCount - f.boxFirst)
                return false;
            for (size_t k = 0; k < f.attackCount; ++k) {
                TanmBox b;
                memcpy(&b, boxes + ((size_t)f.boxFirst + k) * sizeof(b), sizeof(b));
                if (b.name >= h.stringBytes)
                    return false;
            }
        }
    }
    /* If the last referenced start terminates, every earlier start does too.
     * Attack reach only reads the first byte of its box names. */
    return !name_index || memchr(strings + latest_name, 0, h.stringBytes - latest_name) != NULL;
}

#endif
