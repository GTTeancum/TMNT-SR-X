#ifndef MARVEL_STAGE01_CLASS_CAMERA_RUNTIME_H
#define MARVEL_STAGE01_CLASS_CAMERA_RUNTIME_H
#include "marvel_stage01_class_camera_base.h"
#include "marvel_stage01_class_camera_messages.h"
#include "marvel_stage01_class_camera_targets.h"
/* Actual CLASS_PROOF camera native lifecycle, source receiver, base
 * Reset/Fader and real original Target list. No source Story publication,
 * selected HeroInfo, input or fabricated camera movement. */
typedef struct MarvelStage01ClassCameraRuntimeHooks {
    void *ctx;
    bool (*owns_actual_renderer)(void*,const Scene*,const MarvelCookedBootEngineSettings*);
    /* Concrete Max actual source controller registry + resolved program
     * owner. Original Camera.SetupStartingCutscene sets permission only. */
    bool (*allow_start_without_authority)(void*,SceneObject*,MarvelSceneIdentity);
    /* Optional actual source virtual UpdatePosition(0) if genuine
     * AddTarget forces movement. Original first marker normally does not. */
    bool (*update_original_position)(void*,const MarvelStage01ClassLocalScope*,CameraObject*,float);
} MarvelStage01ClassCameraRuntimeHooks;
typedef struct MarvelStage01ClassCameraRuntime {
    MarvelStage01ClassLocalScope *scope;
    const MarvelStage01ClassCameraRuntimeHooks *hooks;
    MarvelStage01ClassCamera camera;
    MarvelStage01ClassCameraBase base;
    MarvelStage01ClassCameraMessages messages;
    MarvelStage01ClassCameraTargets targets;
    MarvelStage01ClassCameraOps camera_ops;
    MarvelClassCameraTargetOps target_ops;
    MarvelClassCameraTarget *target_rows;
    size_t target_capacity;
    uint64_t *serial;
    size_t starting_permission_visits;
    bool prepared,initialized,reset,failed,retired;
} MarvelStage01ClassCameraRuntime;
bool marvel_stage01_class_camera_runtime_prepare(MarvelStage01ClassCameraRuntime*,MarvelStage01ClassLocalScope*,
     MarvelStage01ClassCamBlocks*,const MarvelStage01ClassCameraRuntimeHooks*,MarvelClassCameraTarget*,size_t,uint64_t*);
/* Actual Wave/Mission source class-batch adapters, exact same native
 * CameraObject allocation and typed source row. */
bool marvel_stage01_class_camera_runtime_construct(void*,MarvelStage01ClassAdmissionProof*,size_t,const LvlObject*,SceneObject**);
bool marvel_stage01_class_camera_runtime_owns_shell(void*,const MarvelStage01ClassAdmissionProof*,const MarvelStage01ActorJoin*,const MarvelStage01TypedActor*,const LvlObject*,const SceneObject*);
bool marvel_stage01_class_camera_runtime_owns_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camera_runtime_init(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_class_camera_runtime_verify_init(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
bool marvel_stage01_class_camera_runtime_reset(void*,const MarvelStage01ClassAdmissionProof*,SceneObject*);
bool marvel_stage01_class_camera_runtime_verify_reset(void*,const MarvelStage01ClassAdmissionProof*,const SceneObject*);
/* Explicit class hero may attach only through actual CameraTarget owner
 * after genuine camera source Reset and queue. The Hero.Reset does not
 * confer active PlayerInfo/controller eligibility. */
const MarvelClassHeroActualCameraOps *marvel_stage01_class_camera_runtime_hero_ops(MarvelStage01ClassCameraRuntime*);
bool marvel_stage01_class_camera_runtime_remove_target(MarvelStage01ClassCameraRuntime*,MarvelStage01DetachedBody*);
bool marvel_stage01_class_camera_runtime_fader(const MarvelStage01ClassCameraRuntime*,MarvelStage01ClassCameraFaderReceipt*);
/* Diagnostic scoped link withdrawal while source physical membership
 * still live; does not represent complete original Camera.Uninit. */
bool marvel_stage01_class_camera_runtime_unlink(MarvelStage01ClassCameraRuntime*);
#endif
