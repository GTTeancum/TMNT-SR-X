#ifndef MARVEL_STAGE01_PRODUCT_SCENE_INFO_H
#define MARVEL_STAGE01_PRODUCT_SCENE_INFO_H
#include "marvel_product_original_type_registry.h"
#include "marvel_stage01_original_room_lifecycle.h"
#include "marvel_stage01_original_frame_owner.h"
#include "marvel_stage01_product_global_data.h"
/* Actual original SceneInfo property, not a native SceneObject.
 * GameSceneInfo.TrySpawnPlayer starts/resets first real PlayerInfo;
 * despite its name it does NOT manufacture an actor or participant. */
typedef enum MarvelStage01SceneInfoOccurrence {
    MARVEL_SCENE_INFO_INIT,MARVEL_SCENE_INFO_RESET,MARVEL_SCENE_INFO_POSTTICK
} MarvelStage01SceneInfoOccurrence;
typedef struct MarvelStage01ProductSceneInfoOwner MarvelStage01ProductSceneInfoOwner;
typedef struct MarvelStage01ProductSceneInfo {
    MarvelStage01ProductSceneInfoOwner *owner;
    const MarvelProductOriginalType *source_type;
    uint64_t identity;
    bool initialized,spawned_player;
} MarvelStage01ProductSceneInfo;
typedef struct MarvelStage01ProductSceneInfoSource {
    void*ctx;
    bool(*owns_original_occurrence)(void*,const MarvelStage01RoomOwner*,MarvelStage01SceneInfoOccurrence,uint64_t,float);
    /* Exact actual PlayerManager list current source owner, not a selected
       roster inferred from assets or a class-local proof. */
    bool(*owns_actual_players)(void*,const MarvelStage01ProductGlobalData*,const MarvelSourcePlayerManager*);
} MarvelStage01ProductSceneInfoSource;
struct MarvelStage01ProductSceneInfoOwner {
    MarvelStage01RoomOwner*room;
    MarvelStage01ProductGlobalData*global;
    MarvelProductOriginalTypeRegistry*types;
    const MarvelStage01ProductSceneInfoSource*source;
    MarvelStage01ProductSceneInfo storage,*scene_info;
    uint64_t room_generation,source_generation,*serial,last_post_tick,last_first_player;
    size_t reset_visits,post_ticks,start_games,start_levels,try_visits;
    bool prepared,constructing,failed;
};
/* Install the exact source GameSceneInfo constructor for the static
 * Scene2d.SceneInfoType slot; one process, no room created yet. */
bool marvel_stage01_product_scene_info_bind_type(MarvelProductOriginalTypeRegistry*);
bool marvel_stage01_product_scene_info_prepare(MarvelStage01ProductSceneInfoOwner*,MarvelStage01RoomOwner*,
    MarvelStage01ProductGlobalData*,MarvelProductOriginalTypeRegistry*,const MarvelStage01ProductSceneInfoSource*,uint64_t*);
bool marvel_stage01_product_scene_info_init(MarvelStage01ProductSceneInfoOwner*);
bool marvel_stage01_product_scene_info_reset(MarvelStage01ProductSceneInfoOwner*,unsigned);
bool marvel_stage01_product_scene_info_posttick(MarvelStage01ProductSceneInfoOwner*,uint64_t,float);
bool marvel_stage01_product_scene_info_owns(const MarvelStage01ProductSceneInfoOwner*,const MarvelStage01RoomOwner*,unsigned);
#endif
