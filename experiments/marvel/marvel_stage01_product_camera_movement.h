#ifndef MARVEL_STAGE01_PRODUCT_CAMERA_MOVEMENT_H
#define MARVEL_STAGE01_PRODUCT_CAMERA_MOVEMENT_H
#include "marvel_stage01_product_camera_base.h"
#include "marvel_original_gamecamera_movement.h"
/* Exact reached normal Camera.UpdatePosition -> inherited
 * ApplyCameraMovement. Destination/group and perception must already be
 * written by genuine source higher UpdatePosition owner. No independent
 * spectator camera, class diagnostic, or guessed forced position. */
typedef struct MarvelStage01ProductCameraMotionSource {
    void*ctx;
    bool (*owns_reached_apply_movement)(void*,const MarvelStage01ProductCameraBase*,const Scene*,float);
    bool (*read_original_camera_geometry)(void*,const MarvelStage01ProductCameraBase*,const Scene*,float*width,float*height,float*zoom);
    /* Backing original Scene2d.EditorLockCamera, not inferred noneditor. */
    bool (*read_original_editor_lock)(void*,const MarvelStage01RoomOwner*,bool*);
    /* Actual original CamBlock.ZoneAtWorldPos for current source member,
       including virtual Position read and exact original OffsetExt. */
    bool (*read_original_block_zone)(void*,const MarvelStage01RoomOwner*,const CamBlock*,MarvelSceneIdentity,Rect*);
    /* Actual GameObject2d.Dirty source backing on same actual source
       camera Position setter visit. false change must retain prior Dirty;
       true change sets it true, never collision invalidation substitute. */
    bool (*visit_original_position_dirty)(void*,MarvelStage01ProductCameraBase*,CameraObject*,Vec3 old,Vec3 current,bool changed);
} MarvelStage01ProductCameraMotionSource;
bool marvel_stage01_product_camera_apply_movement(MarvelStage01ProductCameraBase*,const MarvelStage01ProductCameraMotionSource*,float dt);
#endif
