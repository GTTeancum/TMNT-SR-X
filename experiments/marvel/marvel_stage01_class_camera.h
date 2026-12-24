#ifndef MARVEL_STAGE01_CLASS_CAMERA_H
#define MARVEL_STAGE01_CLASS_CAMERA_H
#include "marvel_stage01_class_camblocks.h"
typedef struct {
    float width,height,zoom;
    Vec3 forced_spawn_position;
    bool disable_auto_force_reset,movement_taken_over;
    uint64_t reset_generation;
} MarvelStage01ClassCameraState;
typedef struct {
    void*ctx;
    /* Reached actual source ParisObject links 15/16/30/67/68.
     * Must use authentic source message bus receiver, not sceneLink. */
    bool (*link_original_camera)(void*,CameraObject*,MarvelSceneIdentity,int32_t);
    /* Exact original GameCamera2d.Reset with actual native source settings,
     * actual camera position/fader/effects and UpdatePosition(0). The
     * scope only accepts authentic current source values; no positive
     * result merely because the provider exists. */
    bool (*reset_original_base)(void*,CameraObject*,Scene*,MarvelStage01ClassCameraState*);
    bool (*owns_original_base_reset)(void*,const CameraObject*,const Scene*,const MarvelStage01ClassCameraState*);
    /* Actual typed CutscenePlayer.Reset/Resolve owner. Source Camera
     * SetupStartingCutscene writes CanStartWithoutAuthority only. */
    bool (*allow_start_without_authority)(void*,SceneObject*,MarvelSceneIdentity);
} MarvelStage01ClassCameraOps;
typedef struct {
    MarvelStage01ClassLocalScope*scope;
    MarvelStage01ClassCamBlocks*blocks;
    const MarvelStage01ClassCameraOps*ops;
    CameraObject camera;
    MarvelStage01PlainRoleBase base;
    MarvelStage01ClassCameraState state;
    const MarvelStage01TypedActor*source;
    const LvlObject*row;size_t emitted;
    MarvelSceneIdentity member;
    const MarvelStage01NativeSceneRole*waypoints;
    uint64_t reset_registry_generation;
    void* repeat_ctx;
    bool (*owns_repeat)(void*,const MarvelStage01ClassLocalScope*,uint64_t);
    bool prepared,failed,constructed,initialized,reset_entered,reset_complete;
} MarvelStage01ClassCamera;
bool marvel_stage01_class_camera_prepare(MarvelStage01ClassCamera*,MarvelStage01ClassLocalScope*,MarvelStage01ClassCamBlocks*,const MarvelStage01ClassCameraOps*);
bool marvel_stage01_class_camera_construct(void*,MarvelStage01ClassAdmissionProof*,size_t,const LvlObject*,SceneObject**);
bool marvel_stage01_class_camera_owns_shell(void*,const MarvelStage01ClassAdmissionProof*,const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const LvlObject*,const SceneObject*);
bool marvel_stage01_class_camera_owns_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camera_init(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_class_camera_verify_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camera_begin_repeat(MarvelStage01ClassCamera*,const MarvelStage01ClassLocalScope*,void*,bool(*)(void*,const MarvelStage01ClassLocalScope*,uint64_t));
bool marvel_stage01_class_camera_reset(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_class_camera_verify_reset(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camera_read(const MarvelStage01ClassCamera*,const CameraObject*,MarvelStage01ClassCameraState*);
#endif
