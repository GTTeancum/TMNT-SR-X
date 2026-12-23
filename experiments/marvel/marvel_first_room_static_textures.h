#ifndef MARVEL_FIRST_ROOM_STATIC_TEXTURES_H
#define MARVEL_FIRST_ROOM_STATIC_TEXTURES_H

#include "stage.h"
#include <stddef.h>

typedef enum {
    MARVEL_FIRST_ROOM_TEXTURES_UNAVAILABLE = 0,
    MARVEL_FIRST_ROOM_TEXTURES_MISSING,
    MARVEL_FIRST_ROOM_TEXTURES_COMPLETE
} MarvelFirstRoomTexturesResult;

/* Read-only verification after the real native decoder is quiescent.
 * Use only the same accepted original room's retained native Stage,
 * its genuine successful load, and the full exact matched TSTG sheet
 * table receipt. The native load and those table rows must establish
 * that all opened textures are those exact keys, not reused stubs.
 * The caller authenticates completion of the actual queued reads;
 * a nested dataDecodeEnd, load return, or disk presence isn't proof.
 * No new job wait, re-request, deallocation, or room publication.
 * Missing ordinal is exposed only on an authentic missing texture.
 * Complete covers only these eager static slots, not decor/body draw. */
static inline MarvelFirstRoomTexturesResult marvel_first_room_static_textures(
    const Stage *stage, size_t accepted_sheet_count,
    bool actual_decode_complete, size_t *first_missing_ordinal)
{
    if (!actual_decode_complete || !stage || !stage->blob || !stage->hdr ||
        accepted_sheet_count != stage->hdr->sheetCount ||
        (accepted_sheet_count && (!stage->sheetNames || !stage->sheets)))
        return MARVEL_FIRST_ROOM_TEXTURES_UNAVAILABLE;

    for (size_t i = 0; i < accepted_sheet_count; ++i) {
        if (!stage->sheets[i].data) {
            if (first_missing_ordinal)
                *first_missing_ordinal = i;
            return MARVEL_FIRST_ROOM_TEXTURES_MISSING;
        }
    }
    return MARVEL_FIRST_ROOM_TEXTURES_COMPLETE;
}

#endif
