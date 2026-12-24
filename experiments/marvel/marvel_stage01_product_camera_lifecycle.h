#ifndef MARVEL_STAGE01_PRODUCT_CAMERA_LIFECYCLE_H
#define MARVEL_STAGE01_PRODUCT_CAMERA_LIFECYCLE_H
#include "marvel_stage01_product_camera_owner.h"
#include "marvel_stage01_original_room_lifecycle.h"
/* Real product CameraBlock/Camera dispatch, retained by actual source
 * layer owner; unrelated classes explicitly not handled. */
typedef struct MarvelStage01ProductCameraLifecycle {
    MarvelStage01ProductCameraOwner *camera;
    MarvelStage01ClassCamBlocks *blocks;
} MarvelStage01ProductCameraLifecycle;
bool marvel_stage01_product_camera_lifecycle_init(MarvelStage01ProductCameraLifecycle*,MarvelStage01RoomOwner*,
    const MarvelStage01ActorJoin*,SceneObject*,MarvelSceneIdentity,bool *handled);
bool marvel_stage01_product_camera_lifecycle_visit(MarvelStage01ProductCameraLifecycle*,MarvelStage01RoomOwner*,
    const MarvelStage01ActorJoin*,SceneObject*,MarvelSceneIdentity,MarvelStage01SourceActorVisit,bool *handled);
bool marvel_stage01_product_camera_lifecycle_owns_initial_reset(void*,const MarvelStage01RoomOwner*,const CameraObject*,const CamBlock*);
#endif
