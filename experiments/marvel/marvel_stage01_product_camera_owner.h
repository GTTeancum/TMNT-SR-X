#ifndef MARVEL_STAGE01_PRODUCT_CAMERA_OWNER_H
#define MARVEL_STAGE01_PRODUCT_CAMERA_OWNER_H
#include "marvel_stage01_class_camera.h"
/* Sole actual native camera allocated by Level product shell path.
 * Shares verified original source path/queue/assembly with ClassProof
 * implementation; never constructs or promotes a diagnostic camera. */
typedef struct MarvelStage01ProductCameraOwner {
    MarvelStage01RoomOwner *room;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01ClassCamBlocks *blocks;
    const MarvelStage01ClassCameraOps *ops;
    CameraObject *camera;
    MarvelStage01PlainRoleBase base;
    MarvelStage01ClassCameraState state;
    const MarvelStage01NativeSceneRole *waypoints;
    const MarvelStage01TypedActor *source;
    const LvlObject *row;
    MarvelSceneIdentity member;
    size_t emitted,starting_permission_visits;
    uint64_t reset_registry_generation;
    void*repeat_ctx;
    bool(*owns_repeat)(void*,const MarvelStage01RoomOwner*,unsigned);
    bool prepared,initialized,reset_entered,reset_complete,failed;
} MarvelStage01ProductCameraOwner;
bool marvel_stage01_product_camera_qualify_shell(const MarvelStage01RoomOwner*,const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const SceneObject*);
bool marvel_stage01_product_camera_prepare(MarvelStage01ProductCameraOwner*,MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*,
    MarvelStage01ClassCamBlocks*,const MarvelStage01ClassCameraOps*);
bool marvel_stage01_product_camera_init(MarvelStage01ProductCameraOwner*,SceneObject*,MarvelSceneIdentity);
/* RoomOps.reset_original_camera reached from actual native CameraObject
 * product Reset callback, with productResetRunning already true. */
bool marvel_stage01_product_camera_begin_repeat(MarvelStage01ProductCameraOwner*,void*,bool(*)(void*,const MarvelStage01RoomOwner*,unsigned));
bool marvel_stage01_product_camera_reset(void*,MarvelStage01RoomOwner*,CameraObject*);
bool marvel_stage01_product_camera_verify(const MarvelStage01ProductCameraOwner*,bool reset_ready);
/* Initial source camera state reader for actual source Hero Reset / target
 * setup, not a claim of later moving camera ownership. */
bool marvel_stage01_product_camera_read_initial(void*,const MarvelStage01RoomOwner*,const CameraObject*,MarvelStage01ClassCameraState*);
#endif
