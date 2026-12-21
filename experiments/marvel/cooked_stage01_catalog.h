#ifndef MARVEL_COOKED_STAGE01_CATALOG_H
#define MARVEL_COOKED_STAGE01_CATALOG_H
#include "cooked_scene_role_bind.h"

typedef struct MarvelStage01TypedActor {
    MarvelCookedObjectPrefix common;
    MarvelCookedStageType type;
    size_t first_field,field_count;
    MarvelCookedTextureActor texture;
    bool is_texture;
} MarvelStage01TypedActor;
typedef struct MarvelStage01TypedGroup {
    MarvelCookedBytes name;
    size_t first_member,member_count;
    int32_t difficulty,type;
} MarvelStage01TypedGroup;

typedef struct MarvelStage01TypedCatalog {
    MarvelStage01TypedActor *objects;
    size_t object_count,object_capacity;
    MarvelCookedRoleField *fields;
    size_t field_count,field_capacity;
    MarvelStage01TypedGroup *groups;
    size_t group_count,group_capacity;
    MarvelCookedGuid *members;
    size_t member_count,member_capacity;
    bool staged;
    size_t new_group_members;
    MarvelStage01TypedActor stage;
    MarvelCookedBytes accepted_scene; /* borrowed; set only after full read */
} MarvelStage01TypedCatalog;

/* C storage for the actual typed construction inputs, not live actors.
 * Views into the decompressed owned Scene buffer require it to remain
 * alive. Caller-owned arrays keep this separate from per-frame allocation. */
bool marvel_stage01_typed_catalog_bind(MarvelStage01TypedCatalog *,MarvelCookedSceneOps *);
/* Read to EOF before prep publication. Partial rows are discarded and
 * the previous admission is invalidated on failure. Keep input alive and
 * immutable until the catalog is retired or rebound. */
bool marvel_stage01_typed_catalog_read(MarvelStage01TypedCatalog *,
    MarvelCookedBytes,MarvelCookedSceneData *);
const MarvelStage01TypedActor *marvel_stage01_typed_actor(const MarvelStage01TypedCatalog *,MarvelCookedGuid);
const MarvelCookedRoleField *marvel_stage01_typed_scalar(const MarvelStage01TypedCatalog *,
                                               const MarvelStage01TypedActor *,const char *owner,const char *name);

typedef struct MarvelCookedRoomExitSource {
    MarvelCookedBytes scene_bytes; /* complete accepted source, not a room ID */
    size_t scene_object_ordinal;
    MarvelCookedGuid object_id;
    MarvelCookedBytes target_entrance, target_scene_path;
    size_t step_count; /* ordered step values remain in the typed row */
    float exit_delay,decelerate_auto_scroll;
    bool stop_auto_scroll;
} MarvelCookedRoomExitSource;

/* Requires a catalog populated by marvel_stage01_typed_catalog_read.
 * This preserves cooked string bytes, not live nullable fields, and does
 * not identify an exporter row or native RoomExit. Output is borrowed
 * from the retained Scene source and unchanged on failure. */
bool marvel_cooked_room_exit_source(const MarvelStage01TypedCatalog *,
    size_t scene_object_ordinal,MarvelCookedRoomExitSource *);

typedef struct MarvelCookedRoomExitSourceWithTargets {
    MarvelCookedRoomExitSource source;
    MarvelCookedRoomExitTrigger trigger; /* authored local box and once flag */
} MarvelCookedRoomExitSourceWithTargets;

/* Reads an already-accepted Scene row's ordered handle values;
 * never resolves a runtime target. Borrowed source data retains its original
 * lifetime. Target scratch is disjoint and discard-on-failure; zero count
 * can use NULL storage. Main output is unchanged on failure. */
bool marvel_cooked_room_exit_source_with_targets(const MarvelStage01TypedCatalog *,
    size_t scene_object_ordinal,MarvelCookedRoomExitSourceWithTargets *,
    MarvelCookedRoomExitTarget *staged_targets,size_t staged_capacity);

typedef struct MarvelCookedRoomExitStep {
    int32_t action, height, width, x, y; /* raw authored values, not native enums/coordinates */
    bool keep_previous_y;
} MarvelCookedRoomExitStep;

/* Same already-accepted source occurrence. Scratch is disjoint from the
 * catalog and output, and must be discarded on failure. No native step cap. */
bool marvel_cooked_room_exit_source_with_steps(const MarvelStage01TypedCatalog *,
    size_t scene_object_ordinal,MarvelCookedRoomExitSource *,
    MarvelCookedRoomExitStep *staged_steps,size_t staged_capacity);

typedef enum MarvelCookedEntranceEquality {
    MARVEL_ENTRANCE_COMPARISON_UNKNOWN = 0,
    MARVEL_ENTRANCE_NAME_DIFFERENT,
    MARVEL_ENTRANCE_NAME_EQUAL
} MarvelCookedEntranceEquality;

typedef MarvelCookedEntranceEquality (*MarvelCookedEntranceCompare)(
    void *,MarvelCookedBytes authored_name,MarvelCookedBytes requested_name);

typedef struct MarvelCookedEntranceOrdinals {
    size_t default_ordinal; /* SIZE_MAX if the accepted room has no entrance */
    size_t named_ordinal;   /* SIZE_MAX for absent/empty request or verified miss */
} MarvelCookedEntranceOrdinals;

/* Project the initial StageRoom candidate order from the complete accepted
 * typed room. Do not use this as live enrollment, runtime position or
 * launch evidence. A named query needs the product's exact ordinal string
 * comparison for its actual decoded strings, not C-string comparison.
 * Output is unchanged if provenance or comparison is unavailable. */
bool marvel_cooked_room_entrance_ordinals(const MarvelStage01TypedCatalog *,
    MarvelCookedBytes requested_name,MarvelCookedEntranceCompare,void *,
    MarvelCookedEntranceOrdinals *);

#endif
