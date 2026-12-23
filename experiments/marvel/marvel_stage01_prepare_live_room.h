#ifndef MARVEL_STAGE01_PREPARE_LIVE_ROOM_H
#define MARVEL_STAGE01_PREPARE_LIVE_ROOM_H

#include "marvel_level01_static_art_finalize.h"
#include "marvel_stage01_adopted_scene_floor.h"

typedef struct {
    const Stage *native_stage;
    const Scene *native_scene;
    MarvelTstgFloorView floor;
} MarvelStage01PreparedRoom;

/* Invoke only in the new prepare_adopted_room site after canonical StageLoad
 * and Scene map copy, before levelLoad/reset. Owner proves the actual Stage
 * and Scene belong to this original Level01 source occurrence, retains their
 * backing and supplies the independent emitted sheet count. Path is borrowed
 * for this call; no packed path, replacement material, or active room report.
 * A successful result can be staged privately until real final publication. */
static inline bool marvel_stage01_prepare_live_room(
    const MarvelStage01NativeContent *original_room,
    unsigned actual_room_ordinal, const char *actual_stage_path,
    const Stage *stage, size_t actual_extent, const Scene *scene,
    const CollisionMap *actual_map_copy, size_t emitted_static_sheet_count,
    MarvelStage01PreparedRoom *out)
{
    MarvelStage01PreparedRoom pending = { .native_stage = stage, .native_scene = scene };
    size_t missing;
    if (!out || actual_room_ordinal != 0 ||
        !marvel_stage01_bind_adopted_scene_floor(
            original_room, stage, actual_extent, scene, actual_map_copy, &pending.floor) ||
        marvel_level01_finalize_static_art(true, actual_stage_path, stage,
            emitted_static_sheet_count, &missing) != MARVEL_FIRST_ROOM_TEXTURES_COMPLETE)
        return false;
    *out = pending;
    return true;
}

#endif
