#ifndef MARVEL_LEVEL01_JOINT_HERO_CLASS_INPUT_H
#define MARVEL_LEVEL01_JOINT_HERO_CLASS_INPUT_H
#include "marvel_stage01_class_hero_session.h"
#include "marvel_level01_class_hero_draw.h"
#include "marvel_stage01_class_hero_render.h"
#include "marvel_stage01_native_class_batch.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_level01_class_basic_owner.h"
#include "marvel_level01_class_renderer_lease.h"
#include "marvel_source_identity_time.h"
#include "marvel_stage01_newspaper_product_owner.h"
#include "marvel_stage01_native_sound_trigger.h"
typedef struct MarvelClassHeroPeerGuidOps MarvelClassHeroPeerGuidOps;
typedef struct MarvelLevel01FullVisibilityRecord MarvelLevel01FullVisibilityRecord;
typedef struct MarvelLevel01JointHeroAttachReceipt {
    MarvelStage01BodyOwner *assets;
    uint64_t canonical_character,actual_template;
    MarvelOriginalDamageCounter *damage;
    uint64_t process_generation;
    uint64_t *durable_allocation,*durable_guid;
    const MarvelClassHeroActualCameraOps *camera;
    const MarvelClassHeroPeerGuidOps *peer_guids;
} MarvelLevel01JointHeroAttachReceipt;
/* Additional actual source classes share the same Scene and source owner. */
typedef struct {
    void*ctx;
    bool attach_hero;
    bool draw_actual_camera_world; /* genuine current source Camera.Reset projection */
    bool present_actual_camera_raw; /* explicitly labelled raw world diagnostic */
    bool require_hero_pixels; /* only explicit raw visual diagnostic, not normal camera visibility */
    bool compare_actual_enemies; /* actual eligible Enemy incremental world pixel proof */
    bool lifecycle_only; /* explicit scoped actual admitted classes, no framebuffer claim */
    const MarvelStage01ClassBatchExtra *extra;
    bool (*prepare_actual_renderer)(void*,MarvelStage01ClassLocalScope*,MarvelLevel01ClassRendererLease*);
    bool (*prepare_actual_classes)(void*,MarvelStage01ClassLocalScope*,MarvelOriginalGlobalPoolRuntime*);
    /* Additional actual source custom animation receiver and loose global
     * pools. The same scoped GUID owner is used for all source births;
     * callbacks must verify actual native members and source identity. */
    bool (*prepare_actual_dynamic)(void*,MarvelStage01ClassLocalScope*,MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*);
    bool (*verify_actual_dynamic)(void*,const MarvelStage01ClassLocalScope*,size_t *additional_members,size_t *additional_message18_links);
    bool (*read_actual_dynamic_guid)(void*,MarvelCookedGuid,bool*);
    bool (*animation_can)(void*,const MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
    bool (*animation_deliver)(void*,MarvelStage01CommonRuntimeActor*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
    /* Real physical Basic owner prepared by the same source transaction.
     * Optional actual CP cast provider, before any selected Construct. */
    bool (*prepare_actual_cinematics)(void*,MarvelStage01ClassLocalScope*,MarvelLevel01ClassBasicOwner*);
    /* Actual selected PostReset source visits only, while the original
     * local source Loading scope is still active. No omitted members
     * or complete-room PostReset authority inferred. */
    bool (*post_reset_actual_classes)(void*,MarvelStage01ClassLocalScope*);
    /* Source full GameObjectLayer.Reset final visibility follows the
     * complete original saveable reverse PostReset, never class subset. */
    bool run_original_layer_visibility;
    /* Separately retained actual CollisionManager scope. Prepare after
     * Eager and real loose/ordinary source owners, before Construct.
     * Finish after true original full layer visibility, before Loading
     * restores. No claim of complete original Scene2d.Reset here. */
    void *collision_ctx;
    bool (*prepare_actual_collision)(void*,MarvelStage01ClassLocalScope*,MarvelStage01SoundOps*,MarvelStage01NewspaperProductOwner*);
    bool (*finish_actual_collision)(void*,MarvelStage01ClassLocalScope*,const MarvelLevel01FullVisibilityRecord*);
    /* Optional exact source external hero lifetime binding on the same
     * already-reset collision owner, after completed source SpawnObject
     * and before any subsequent Player.PostTick. */
    bool (*bind_actual_attached_hero_collision)(void*,MarvelStage01ClassLocalScope*,MarvelStage01ClassHeroSession*);
    /* Separate scoped source CollisionManager.Tick observation as proven
     * by actual owner; never infer a complete source world frame. */
    bool (*tick_actual_collision_with_hero)(void*,MarvelStage01ClassLocalScope*,MarvelStage01ClassHeroSession*);

    /* Optional actual shared source CollisionManager logical cache owner;
     * mandatory if bound. Real Texture virtual Reset invalidation,
     * not a native SceneObject or a post-hoc count. */
    bool (*record_actual_texture_invalidation)(void*,const MarvelStage01ClassLocalScope*,size_t);
    bool (*owns_original_full_post_reset)(void*,const MarvelStage01ClassLocalScope*);
    bool (*read_actual_dynamic_particle)(void*,const SceneObject*,const MarvelParticleFXNative**);
    bool (*finish_actual_classes)(void*,MarvelStage01ClassLocalScope*); /* actual source owner reached proof; no omitted PostReset fallback */
    /* Actual full source render owner only after complete original class
     * scope + visibility receipt, retained until physical GPU frame ends. */
    void *full_draw_ctx; /* separately retained actual full visual owner */
    bool (*prepare_actual_full_draw)(void*,MarvelStage01ClassLocalScope*,const MarvelLevel01FullVisibilityRecord*);
    bool (*collect_actual_extra_draw)(void*,const MarvelStage01ClassLocalScope*,const SceneObject*,StageActor*,size_t,size_t*);
    /* Actual late source camera/peer/PlayerManager lease after original
     * Camera.Reset and complete same source selected class lifecycle.
     * Never return the independent detached hero fixture manager. */
    void *hero_attach_ctx; /* separately retained actual peer resolver */
    bool (*resolve_actual_hero)(void*,MarvelStage01ClassLocalScope*,MarvelLevel01JointHeroAttachReceipt*);
    MarvelStage01BodyOwner *hero_assets;
    uint64_t canonical_character,actual_template;
    MarvelOriginalDamageCounter *damage;
    uint64_t process_generation;
    uint64_t *durable_allocation,*durable_guid;
    const MarvelClassHeroActualCameraOps *camera;
    volatile uint32_t*hero_progress;
    volatile uint32_t*extra_draw_progress; /* actual reached source collector boundary */
} MarvelLevel01JointHeroClassInput;
#endif
