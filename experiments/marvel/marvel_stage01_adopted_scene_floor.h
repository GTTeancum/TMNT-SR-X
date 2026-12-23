#ifndef MARVEL_STAGE01_ADOPTED_SCENE_FLOOR_H
#define MARVEL_STAGE01_ADOPTED_SCENE_FLOOR_H

#include "marvel_stage01_tstg_matched_preflight.h"
#include "marvel_tstg_live_scene_terrain.h"

/* After the original first-room Stage load succeeded and its native map
 * copy was published into the real Scene, the owner supplies the same
 * actual owned Stage and its actual retained allocation extent. The
 * length must come from that load, not a header, expected file length,
 * or another open. Do not supply a preparse callback borrow. The owner
 * authenticates this actual Stage and Scene as the same genuine New York
 * room as original_room and keeps the decoded bytes, map copy and Scene
 * retained and immutable across later floor uses.
 *
 * Re-derive a receipt from the adopted backing at this boundary, verify
 * all authored terrain values, then bind the actual published map copy.
 * Caller output is separate and changes only on complete success. This
 * is not a loader, room registration, active-Scene lookup, or per-frame
 * policy. No stage ownership or collision state is changed. */
static inline bool marvel_stage01_bind_adopted_scene_floor(
    const MarvelStage01NativeContent *original_room,
    const Stage *actual_stage, size_t actual_owned_extent,
    const Scene *actual_scene, const CollisionMap *actual_scene_map_copy,
    MarvelTstgFloorView *out)
{
    MarvelTstgAdoptedTerrain matched;

    if (!actual_stage || !actual_stage->blob ||
        (const void *)actual_stage->hdr != actual_stage->blob ||
        !actual_scene || !actual_scene_map_copy || !out ||
        !marvel_stage01_tstg_preflight_matched_terrain(
            original_room, actual_stage->blob, actual_owned_extent, &matched))
        return false;

    return marvel_tstg_bind_live_scene_terrain(
        &matched, actual_stage, actual_owned_extent,
        actual_scene, actual_scene_map_copy, out);
}

#endif
