#ifndef MARVEL_LEVEL01_JOINT_HERO_CLASS_INPUT_H
#define MARVEL_LEVEL01_JOINT_HERO_CLASS_INPUT_H
#include "marvel_stage01_class_hero_session.h"
#include "marvel_level01_class_hero_draw.h"
#include "marvel_stage01_class_hero_render.h"
#include "marvel_stage01_native_class_batch.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_level01_class_basic_owner.h"
#include "marvel_level01_class_renderer_lease.h"
/* Additional actual source classes share the same Scene and source owner. */
typedef struct {
    void*ctx;
    bool attach_hero;
    bool compare_actual_enemies; /* actual eligible Enemy incremental world pixel proof */
    bool lifecycle_only; /* explicit scoped actual admitted classes, no framebuffer claim */
    const MarvelStage01ClassBatchExtra *extra;
    bool (*prepare_actual_renderer)(void*,MarvelStage01ClassLocalScope*,MarvelLevel01ClassRendererLease*);
    bool (*prepare_actual_classes)(void*,MarvelStage01ClassLocalScope*,MarvelOriginalGlobalPoolRuntime*);
    /* Real physical Basic owner prepared by the same source transaction.
     * Optional actual CP cast provider, before any selected Construct. */
    bool (*prepare_actual_cinematics)(void*,MarvelStage01ClassLocalScope*,MarvelLevel01ClassBasicOwner*);
    /* Actual selected PostReset source visits only, while the original
     * local source Loading scope is still active. No omitted members
     * or complete-room PostReset authority inferred. */
    bool (*post_reset_actual_classes)(void*,MarvelStage01ClassLocalScope*);
    bool (*finish_actual_classes)(void*,MarvelStage01ClassLocalScope*); /* actual source owner reached proof; no omitted PostReset fallback */
    bool (*collect_actual_extra_draw)(void*,const MarvelStage01ClassLocalScope*,const SceneObject*,StageActor*,size_t,size_t*);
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
