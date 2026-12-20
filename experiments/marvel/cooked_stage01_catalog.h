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
} MarvelStage01TypedCatalog;

/* C storage for the actual typed construction inputs, not live actors.
 * Views into the decompressed owned Scene buffer require it to remain
 * alive. Caller-owned arrays keep this separate from per-frame allocation. */
bool marvel_stage01_typed_catalog_bind(MarvelStage01TypedCatalog *,MarvelCookedSceneOps *);
const MarvelStage01TypedActor *marvel_stage01_typed_actor(const MarvelStage01TypedCatalog *,MarvelCookedGuid);
const MarvelCookedRoleField *marvel_stage01_typed_scalar(const MarvelStage01TypedCatalog *,
                                               const MarvelStage01TypedActor *,const char *owner,const char *name);

typedef struct MarvelCookedRoomExitSource {
    size_t scene_object_ordinal;
    MarvelCookedGuid object_id;
    MarvelCookedBytes target_entrance, target_scene_path;
    size_t step_count; /* ordered step values remain in the typed row */
    float exit_delay;
} MarvelCookedRoomExitSource;

/* The caller must supply a catalog from a complete accepted Scene read.
 * This preserves cooked string bytes, not live nullable fields, and does
 * not identify an exporter row or native RoomExit. Output is borrowed
 * from the retained Scene source and unchanged on failure. */
bool marvel_cooked_room_exit_source(const MarvelStage01TypedCatalog *,
    size_t scene_object_ordinal,MarvelCookedRoomExitSource *);

#endif
