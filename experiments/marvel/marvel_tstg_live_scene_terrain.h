#ifndef MARVEL_TSTG_LIVE_SCENE_TERRAIN_H
#define MARVEL_TSTG_LIVE_SCENE_TERRAIN_H

#include "scene.h"
#include "marvel_tstg_adopted_terrain.h"

/* Scope: the native room owner published a separate by-value CollisionMap
 * from the same adopted Stage, then passed the address of that copy to
 * sceneInit. The owner supplies the actual Scene, Stage, retained byte
 * extent, and actual published copy for that room, not a reconstruction.
 * Hold the scene, map copy, receipt, and Stage backing unchanged across
 * this call and the resulting query. The owner must fence withdrawal,
 * room switches, and reuse of the same native addresses. This validates
 * the observed layout, not which Scene is active or any actor lifetime.
 * No map field, scene state, or actor is changed. Output is separate. */
static inline bool marvel_tstg_bind_live_scene_terrain(
    const MarvelTstgAdoptedTerrain *prepared, const Stage *actual_stage,
    size_t actual_decode_size, const Scene *actual_scene,
    const CollisionMap *actual_published_map_copy, MarvelTstgFloorView *out)
{
    MarvelTstgFloorView adopted;

    if (!actual_scene || !actual_published_map_copy || !out ||
        actual_scene->map != actual_published_map_copy ||
        !marvel_tstg_bind_adopted_terrain(
            prepared, actual_stage, actual_decode_size, &adopted) ||
        adopted.map == actual_published_map_copy)
        return false;

    /* Compare all six decoded lookup/sample addresses and shape against
     * the same receipt, including genuine absent optional planes. */
    return marvel_tstg_terrain_bind_floor(
        &prepared->terrain, actual_published_map_copy, out);
}

#endif
