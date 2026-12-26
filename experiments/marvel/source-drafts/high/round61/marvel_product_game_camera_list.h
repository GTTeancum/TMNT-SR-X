#ifndef MARVEL_PRODUCT_GAME_CAMERA_LIST_H
#define MARVEL_PRODUCT_GAME_CAMERA_LIST_H
#include "marvel_product_gameinfo_scene_reset.h"
/* Actual source per-Scene GameCameras List property, distinct from static
 * _openScenes and port StageCamera geometry. First selected Stage01 one
 * camera supported; no authored-index membership shortcut. */
typedef struct MarvelProductGameCameraListOwner MarvelProductGameCameraListOwner;
typedef struct MarvelProductGameCameraListOps {
 void*ctx;
 bool(*owns_actual_constructor)(void*,const MarvelStage01RoomOwner*);
 bool(*owns_actual_active_set)(void*,const MarvelStage01RoomOwner*,const CameraObject*,unsigned,bool);
 bool(*clear_actual_targets_on_deactivate)(void*,const MarvelStage01RoomOwner*,CameraObject*);
} MarvelProductGameCameraListOps;
struct MarvelProductGameCameraListOwner {
 const MarvelProductGameCameraListOps *source;
 MarvelProductGlobalServices *globals;
 MarvelStage01ProductStageContextOwner *stage;
 MarvelStage01ProductCameraOwner *camera;
 MarvelStage01RoomOwner *room;
 Scene *scene;
 uint64_t identity,room_generation,incarnation;
 MarvelSceneIdentity member;
 unsigned active_visits,adds,removes;
 bool prepared,constructed,member_present,failed;
};
bool marvel_product_game_camera_list_prepare(MarvelProductGameCameraListOwner*,MarvelProductGlobalServices*,MarvelStage01ProductStageContextOwner*,MarvelStage01ProductCameraOwner*,const MarvelProductGameCameraListOps*);
/* Source Scene2d..ctor #13022 IL00f2 new List, property store00f7. */
bool marvel_product_game_camera_list_construct(MarvelProductGameCameraListOwner*,MarvelStage01RoomOwner*);
/* Actual source Camera virtual Active setter called by GameObject2d.Reset. */
bool marvel_product_game_camera_list_set_active(void*,const MarvelStage01RoomOwner*,CameraObject*,bool);
/* Direct GameInfo.SceneReset actual source get_GameCameras callback and independent proof. */
bool marvel_product_game_camera_list_read_for_reset(void*,const MarvelProductGameInfoSceneResetOwner*,const MarvelStage01RoomOwner*,MarvelGameInfoSceneResetCameraVisit,MarvelGameInfoSceneResetCameraList*);
bool marvel_product_game_camera_list_owns_for_reset(void*,const MarvelProductGameInfoSceneResetOwner*,const MarvelStage01RoomOwner*,MarvelGameInfoSceneResetCameraVisit,const MarvelGameInfoSceneResetCameraList*);
#endif
