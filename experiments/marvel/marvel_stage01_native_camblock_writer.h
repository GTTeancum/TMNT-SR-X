#ifndef MARVEL_STAGE01_NATIVE_CAMBLOCK_WRITER_H
#define MARVEL_STAGE01_NATIVE_CAMBLOCK_WRITER_H

#include "marvel_stage01_camera_group_writer.h"
#include "cooked_boot_settings.h"
#include "camera_handoff.h"

/* Real source CameraBlock fields not carried by TMNT's native LvlCamBlock.
 * Preserve them for original product runtime Reset/flight/activation
 * services; do not treat the legacy packed trigger ratio as midpoint. */
typedef struct MarvelStage01CamBlockReceipt {
    size_t source_ordinal,block_index;
    MarvelCookedGuid guid,cameo_to_free;
    MarvelCameraBlockGeometry geometry;
    int32_t max_in_flight;
    float min_flight_delay,max_flight_delay;
} MarvelStage01CamBlockReceipt;

typedef struct MarvelStage01CamBlockWriter {
    const MarvelStage01TypedCatalog *catalog;
    uint64_t conversion;
    MarvelCameraPath path;
    /* All actual native block append offsets, never guessed source ids.
     * Wave rows are authored scratch until complete native groups exist. */
    LvlCamBlock *blocks;
    MarvelStage01CamBlockReceipt *receipts;
    size_t block_capacity,block_count;
    MarvelStage01AuthoredWave *waves,*ends;
    size_t wave_capacity,wave_count,end_capacity,end_count;
    bool configured,failed;
} MarvelStage01CamBlockWriter;

/* Actual exact admitted EngineSettings logical resolution + actual one
 * original retained WaypointContainer catalog row. Level01 path is the
 * positive one-segment horizontal scope; no replacement from stock .stg. */
bool marvel_stage01_camblock_writer_configure(MarvelStage01CamBlockWriter *,
    const MarvelCookedBootEngineSettings *,size_t waypoint_source);

/* At the actual source role writer append. Writes the complete native
 * LvlCamBlock (its native data index comes from THIS append) and ordered
 * source WaveInfo/EndBlockInfo records. Emits matching actual LvlObject
 * + source join at the placed row writer. Native Wave group references
 * are deferred until the true placed/group tables are emitted. */
bool marvel_stage01_emit_native_camblock(MarvelStage01CamBlockWriter *,
                                        MarvelStage01PlacedWriter *,size_t source_ordinal);

/* Verify actual same-writer complete placed+group native output against
 * every original ordered source member GUID before writing native waves.
 * Native block and wave sections are not complete until this returns. */
bool marvel_stage01_finish_native_camblock_waves(const MarvelStage01CamBlockWriter *,
    const MarvelStage01PlacedWriter *,const LvlGroup *,size_t group_count,
    const int32_t *,size_t member_count,LvlWave *,size_t wave_capacity,
    LvlWave *,size_t end_capacity);

/* Actual original BeatEmUpCamera has no legacy payload index. Retain
 * its two original typed extra fields and exact GUID for product Reset,
 * camera collisions and later target owner; emit the existing native
 * true camera actor only for exact positively equivalent source row. */
typedef struct MarvelStage01CameraSourceReceipt {
    size_t source_ordinal,emitted_index;
    MarvelCookedGuid guid;
    bool permit_bound_collisions;
    float navigatable_estate_from_bottom;
} MarvelStage01CameraSourceReceipt;
bool marvel_stage01_emit_native_camera(MarvelStage01PlacedWriter *,size_t,
                                       MarvelStage01CameraSourceReceipt *);

#endif
