#ifndef MARVEL_LEVEL01_STATIC_ART_FINALIZE_H
#define MARVEL_LEVEL01_STATIC_ART_FINALIZE_H

#include "data.h"
#include "marvel_first_room_static_textures.h"
#include <string.h>

/* Live isolated room-load boundary: call on the native loader thread
 * after its real first-room sheet requests, before success publication.
 * The genuine paired native load owner supplies the already retained
 * Stage, its exact bounded room key, and the independently accepted
 * emitted sheet count (not copied from Stage.hdr). Keep the bound
 * loaders, Stage and bytes live, and keep the queue quiescent after
 * this visit through the existing result branch. No stock fallback.
 *
 * Caller's existing failure path consumes MISSING or UNAVAILABLE. It
 * must not enter the native success branch merely because the texture
 * request reported queued, or attempt another load on this result.
 * An earlier real room-load failure bypasses the art fence entirely.
 * Completion certifies eager room static textures only, not decor,
 * player art or any whole-room gameplay/pixel result. */
static inline MarvelFirstRoomTexturesResult marvel_level01_finalize_static_art(
    bool actual_native_stage_load_returned_success,
    const char *actual_room_stage_key, const Stage *stage,
    size_t independent_emitted_sheet_count, size_t *first_missing_ordinal)
{
    if (!actual_native_stage_load_returned_success || !actual_room_stage_key ||
        strcmp(actual_room_stage_key, "stage/Level/Scene2d/Level01/Level01.stg") ||
        !stage || !stage->blob || !stage->hdr ||
        independent_emitted_sheet_count != stage->hdr->sheetCount ||
        (independent_emitted_sheet_count && (!stage->sheets || !stage->sheetNames)))
        return MARVEL_FIRST_ROOM_TEXTURES_UNAVAILABLE;

    /* Unlike a nested End, this existing function actually waits for
     * all queued decodes and clears slots whose final decode failed. */
    dataDecodeFinish();
    return marvel_first_room_static_textures(stage, independent_emitted_sheet_count,
                                             true, first_missing_ordinal);
}

#endif
