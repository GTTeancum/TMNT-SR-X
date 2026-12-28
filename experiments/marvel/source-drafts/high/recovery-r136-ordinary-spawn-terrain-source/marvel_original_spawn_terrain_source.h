#ifndef MARVEL_ORIGINAL_SPAWN_TERRAIN_SOURCE_H
#define MARVEL_ORIGINAL_SPAWN_TERRAIN_SOURCE_H
#include "marvel_original_scene_spawn_position.h"
/* Original Scene2d.GetSpawnPosition #13180 inline IL014c-02fa,
   reached only after marker and actual active Player searches failed.
   Each callback owns the reached original branch-local operation. */
typedef struct MarvelOriginalSpawnTerrainSource {
 void*ctx;
 bool (*read_tile_scale)(void*,int32_t*);
 bool (*read_camera_center)(void*,float*,float*);
 bool (*read_camera_bottom_source)(void*,float*position_y,int32_t*screen_height);
 bool (*reacquire_playfield)(void*);
 bool (*read_flag)(void*,float,float,uint32_t*);
 bool (*read_allow_pits)(void*,bool*);
 bool (*read_height)(void*,float,float,int16_t*);
 bool (*read_is3d)(void*,bool*);
 bool (*read_drop)(void*,bool*);
 bool (*visit_release_throw)(void*);
} MarvelOriginalSpawnTerrainSource;
/* Does not run final #13180 !at_spawn height/drop tail; original R135
   caller already owns it. False denotes unavailable/invalid source. */
bool marvel_original_spawn_terrain_source(const MarvelOriginalSpawnTerrainSource*,
 MarvelOriginalSpawnPosition fallback,MarvelOriginalSpawnPosition*);
#endif
