#ifndef MARVEL_PRODUCT_GAMEINFO_SCENE_RESET_H
#define MARVEL_PRODUCT_GAMEINFO_SCENE_RESET_H
#include "marvel_product_initial_save_owner.h"
#include "marvel_product_process_ctor.h"
#include "marvel_product_source_singletons.h"
#include "marvel_stage01_product_stage_info_owner.h"
#include "marvel_stage01_product_camera_owner.h"
/* Actual original SceneReset source leaf. A source GameCameras list is
 * independent of the authored camera ordinal or native StageCamera. */
typedef enum MarvelGameInfoSceneResetCameraVisit {
 MARVEL_GAMEINFO_SHAKE_SET_LIST=1,MARVEL_GAMEINFO_SHAKE_CLEAR_LIST
} MarvelGameInfoSceneResetCameraVisit;
typedef struct MarvelGameInfoSceneResetCameraList {
 const void *actual_list;
 uint64_t identity;
 size_t count;
 const MarvelStage01ProductCameraOwner *camera;
 MarvelSceneIdentity member;
 uint64_t incarnation;
} MarvelGameInfoSceneResetCameraList;
typedef struct MarvelProductGameInfoSceneResetOwner MarvelProductGameInfoSceneResetOwner;
typedef struct MarvelProductGameInfoSceneResetOps {
 void*ctx;
 /* Independent actual source GameCameras list identity, ordered current
    entries and actual source camera allocation, not a catalog guess. */
 bool(*read_actual_game_cameras)(void*,const MarvelProductGameInfoSceneResetOwner*,const MarvelStage01RoomOwner*,MarvelGameInfoSceneResetCameraVisit,MarvelGameInfoSceneResetCameraList*);
 bool(*owns_actual_game_cameras)(void*,const MarvelProductGameInfoSceneResetOwner*,const MarvelStage01RoomOwner*,MarvelGameInfoSceneResetCameraVisit,const MarvelGameInfoSceneResetCameraList*);
 /* Actual source later camera getter (not a generic room flag read). */
 bool(*owns_camera_disable_read)(void*,const MarvelProductGameInfoSceneResetOwner*,const MarvelStage01RoomOwner*,const CameraObject*,MarvelSceneIdentity);
} MarvelProductGameInfoSceneResetOps;
struct MarvelProductGameInfoSceneResetOwner {
 const MarvelProductGameInfoSceneResetOps *source;
 MarvelProductSourceSingletons *gameinfo;
 MarvelProductProcessCtor *process;
 MarvelProductInitialSaveOwner *settings;
 MarvelStage01ProductRoomPhaseOwner *phase;
 MarvelStage01ProductCameraOwner *camera;
 MarvelGameInfoSceneResetCameraList last_list;
 uint64_t generation,room_generation,context,ticket;
 uint64_t settings_identity;
 unsigned occurrence,reset_visit,resets,gameinfo_gets,editor_gets,editor_skips,active_gets,settings_gets,scene_stores,camera_stores,clear_visits,last_clear_visit;
 bool prepared,failed,running,editor,shaking,camera_disabled,camera_source_ready;
};
/* Retain actual process/root stable providers before source RoomPhase
 * runs. This does not activate a Stage or execute SceneReset. */
bool marvel_product_gameinfo_scene_reset_prepare(MarvelProductGameInfoSceneResetOwner*,MarvelProductSourceSingletons*,MarvelProductProcessCtor*,MarvelProductInitialSaveOwner*,MarvelStage01ProductRoomPhaseOwner*,MarvelStage01ProductCameraOwner*,const MarvelProductGameInfoSceneResetOps*);
/* Root actual RoomPhase RESET_SCENE_INFO_AND_GAME_INFO remaining leaf,
 * after real StageRoom.Reset, plus independent same source verification. */
bool marvel_product_gameinfo_scene_reset_visit(void*,MarvelStage01RoomOwner*,MarvelStage01RoomSourcePhase);
bool marvel_product_gameinfo_scene_reset_verify(void*,const MarvelStage01RoomOwner*,MarvelStage01RoomSourcePhase);
/* Root GameInfo.Singleton source getter authority at this one occurrence. */
bool marvel_product_gameinfo_scene_reset_owns_getter(const MarvelProductGameInfoSceneResetOwner*);
/* Actual camera DisableCameraShake getter for later source effect owner;
 * independent source read occurrence and actual physical identity required. */
bool marvel_product_gameinfo_scene_reset_read_camera_disable(MarvelProductGameInfoSceneResetOwner*,const MarvelStage01RoomOwner*,const CameraObject*,MarvelSceneIdentity,bool*);
#endif
