#ifndef MARVEL_STAGE01_ORDINARY_SPAWN_TERRAIN_H
#define MARVEL_STAGE01_ORDINARY_SPAWN_TERRAIN_H
#include "marvel_stage01_ordinary_spawn_source.h"
#include "marvel_original_spawn_terrain_source.h"
#include "marvel_tstg_world_floor.h"
#if defined(TMNX_MARVEL_SCENE_ORDINARY_SPAWN_TERRAIN_SOURCE) && !defined(TMNX_MARVEL_SCENE_ORDINARY_SPAWN_SOURCE)
#error "terrain source requires the ordinary source owner"
#endif
#ifdef TMNX_MARVEL_SCENE_ORDINARY_SPAWN_TERRAIN_SOURCE
/* Exact independent actual branch-local source receivers. The caller
   already retains actual source screen rectangle identity from R135. */
typedef struct MarvelStage01OrdinarySpawnTerrainOps {
 void*ctx;
 bool (*read_playfield)(void*,const Scene*,const void**actual_playfield);
 bool (*read_collision_layer)(void*,const void*actual_playfield,const void**actual_layer);
 bool (*read_tile_scale)(void*,const void*actual_layer,int32_t*);
 bool (*owns_floor)(void*,const MarvelStage01RoomOwner*,const void*actual_playfield,
    const void*actual_layer,const MarvelTstgFloorView*);
 bool (*read_current_camera)(void*,const Scene*,const CameraObject**);
 bool (*read_camera_center)(void*,const CameraObject*,float*,float*);
 bool (*read_camera_position)(void*,const CameraObject*,Vec3*);
 bool (*read_zone_height)(void*,uint64_t actual_zone,int32_t*);
 bool (*read_allow_pits)(void*,const Scene*,bool*);
 bool (*visit_release_throw)(void*);
} MarvelStage01OrdinarySpawnTerrainOps;
bool marvel_stage01_ordinary_spawn_terrain_position(MarvelStage01OrdinarySpawnOwner*,MarvelSourcePlayer*,
 bool at,bool force,uint64_t actual_zone,Vec3 fallback,Vec3*);
#endif
#endif
