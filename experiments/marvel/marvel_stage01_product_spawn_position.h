#ifndef MARVEL_STAGE01_PRODUCT_SPAWN_POSITION_H
#define MARVEL_STAGE01_PRODUCT_SPAWN_POSITION_H
#include "marvel_original_scene_spawn_position.h"
#include "marvel_stage01_source_hero_runtime.h"
#include "marvel_stage01_product_common_owner.h"
/* Same actual original Stage, source SpawnPlayer's reached zero-position
 * branch. Not a diagnostic selection or original source SpawnObject call.
 * Works only while same real Scene source activated and initialized,
 * including genuine second Scene.Reset before outer RoomOwner publish. */
typedef struct MarvelStage01ProductSpawnPositionSource {
    void*ctx;
    bool (*owns_reached_get_spawn_position)(void*,const MarvelStage01RoomOwner*,const MarvelSourcePlayer*,bool at_spawn_point);
    bool (*read_original_scene_id)(void*,const MarvelStage01RoomOwner*,uint8_t*);
    bool (*read_original_forced_spawn_position)(void*,const MarvelStage01RoomOwner*,Vec3*);
    bool (*read_actual_current_camera_geometry)(void*,const MarvelStage01RoomOwner*,const CameraObject*,float*width,float*height,float*zoom);
    bool (*read_original_allow_spawning_over_pits)(void*,const MarvelStage01RoomOwner*,bool*);
    bool (*read_original_drop_from_ceiling)(void*,const MarvelStage01RoomOwner*,bool*);
    bool (*read_original_game_resolution_height)(void*,const MarvelStage01RoomOwner*,float*);
    /* Actual source GameObject2dList typed scan and Scene.Players.Values
       dictionary order independent of native participant sort adapter.
       Source physical SpawnPoint order uses genuine native source layer
       list, requires actual full typed registry. For multiple seats the
       source dictionary order must be independently supplied. */
    bool (*owns_original_spawn_list)(void*,const MarvelStage01RoomOwner*,const Scene*);
    bool (*owns_original_scene_player_dictionary)(void*,const MarvelStage01RoomOwner*,const MarvelSceneParticipants*);
    bool (*read_original_scene_player_key)(void*,const MarvelStage01RoomOwner*,size_t ordinal,MarvelSceneIdentity*);
} MarvelStage01ProductSpawnPositionSource;
typedef struct MarvelStage01ProductSpawnPositionOwner {
    MarvelStage01RoomOwner*room;
    MarvelStage01SourceRegistry*registry;
    MarvelStage01ProductCommonOwner*common;
    MarvelStage01NativeBodyOwner*bodies;
    MarvelSourcePlayerManager*players;
    const MarvelStage01ProductSpawnPositionSource*source;
} MarvelStage01ProductSpawnPositionOwner;
/* Returns actual source read receipt, no participant or body mutation. */
bool marvel_stage01_product_get_spawn_position(const MarvelStage01ProductSpawnPositionOwner*,const MarvelSourcePlayer*,
    bool at_spawn_point,MarvelOriginalSpawnPositionReceipt*);
#endif
