#ifndef MARVEL_STAGE01_JOINT_CAMERA_CINEMATIC_SCOPE_H
#define MARVEL_STAGE01_JOINT_CAMERA_CINEMATIC_SCOPE_H
#include "marvel_stage01_joint_boss_scope.h"
#include "marvel_stage01_class_camera_runtime.h"
#include "marvel_stage01_class_cinematic_assets.h"
typedef struct {
    void*ctx;
    bool (*owns_actual_renderer)(void*,const Scene*,const MarvelCookedBootEngineSettings*);
} MarvelStage01JointCameraRenderer;
typedef struct {
    MarvelStage01JointBossScope boss;
    MarvelStage01ClassCamBlocks blocks;
    MarvelStage01ClassCamBlockOps block_ops;
    MarvelStage01ClassCameraRuntime camera;
    MarvelStage01ClassCameraRuntimeHooks camera_hooks;
    MarvelClassCameraTarget target_rows[8];
    MarvelStage01ClassCinematicAssets assets;
    MarvelStage01ClassCinematicRuntime runtime;
    MarvelStage01ClassCinematicBatch cinematics;
    MarvelStage01ClassCinematicActualOwners cast_owners;
    MarvelStage01ClassBatchExtra extra;
    MarvelLevel01JointHeroClassInput joint;
    const MarvelCookedFileOps*files;
    const MarvelStage01JointCameraRenderer*renderer;
    MarvelLevel01ClassRendererLease*renderer_lease;
    bool mask[412];
    size_t controllers_verified,blocks_verified;
    MarvelStage01ClassCinematicCompleteReceipt cast_receipt;
    uint32_t finish_step;
    bool verified_while_loading;
    bool prepared,finished,failed;
} MarvelStage01JointCameraCinematicScope;
/* Actual original 121 existing source classes +7 Boss/templates +
 * 30 native CutscenePlayer +16 CamBlock + actual Camera =175 native
 * authored bodies and 100 detached source clone members. No Story or
 * control, no omitted group PostReset or source fade-in. */
bool marvel_stage01_joint_camera_cinematic_scope_prepare(MarvelStage01JointCameraCinematicScope*,
    const MarvelLevel01VisualPackage*,const MarvelStage01SpawnSequencePreflight*,const MarvelSourceCharacterCatalog*,
    const MarvelSourcePlayerOps*,const MarvelStage01JointBossAudio*,const MarvelCookedFileOps*,const MarvelStage01JointCameraRenderer*,uint64_t*);
/* Exact expanded class ownership, one retained Eager factory, before source Construct. */
bool marvel_stage01_joint_camera_expand_eager(MarvelStage01JointCameraCinematicScope*,const bool[412],size_t,const MarvelStage01JointBossAdditional*);
#endif
