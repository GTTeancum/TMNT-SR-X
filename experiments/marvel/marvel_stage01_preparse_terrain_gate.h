#ifndef MARVEL_STAGE01_PREPARSE_TERRAIN_GATE_H
#define MARVEL_STAGE01_PREPARSE_TERRAIN_GATE_H

#include "level-stage-retained-admission.h"
#include "marvel_stage01_tstg_matched_preflight.h"

typedef struct {
    const MarvelLevelStageAdmission *admitted_level;
    const MarvelStage01NativeContent *original_room;
} MarvelStage01PreparseTerrainGate;

/* First-room-only leaf of the optional product Stage byte admission.
 * The owner supplies the real retained admitted Level and original New
 * York room. The arguments are from the one original acquired Stage
 * buffer (before native parsing), not a reopened path or replacement.
 * The original room, Level and decoded span must remain held during
 * the visit. No decoded address escapes this check: the native caller
 * still owns parse, failure/free, and any later adopted-room binding.
 * This is not a verifier for other rooms or for the general stage path. */
static inline bool marvel_stage01_preparse_terrain_gate(
    void *context, const void *decoded_level, size_t level_size,
    unsigned room, const char *actual_path, const void *stage_bytes,
    size_t stage_size)
{
    const MarvelStage01PreparseTerrainGate *gate = context;
    MarvelTstgAdoptedTerrain scratch;

    if (!gate || room != 0 || !gate->original_room ||
        !marvel_level_stage_admit_room(
            gate->admitted_level, decoded_level, level_size, room,
            actual_path, stage_bytes, stage_size))
        return false;

    return marvel_stage01_tstg_preflight_matched_terrain(
        gate->original_room, stage_bytes, stage_size, &scratch);
}

#endif
