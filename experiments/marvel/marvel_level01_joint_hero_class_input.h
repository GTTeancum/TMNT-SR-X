#ifndef MARVEL_LEVEL01_JOINT_HERO_CLASS_INPUT_H
#define MARVEL_LEVEL01_JOINT_HERO_CLASS_INPUT_H
#include "marvel_stage01_class_hero_session.h"
#include "marvel_level01_class_hero_draw.h"
#include "marvel_stage01_native_class_batch.h"
#include "marvel_original_global_pool_runtime.h"
/* Additional actual source classes share the same Scene and source owner. */
typedef struct {
    void*ctx;
    const MarvelStage01ClassBatchExtra *extra;
    bool (*prepare_actual_classes)(void*,MarvelStage01ClassLocalScope*,MarvelOriginalGlobalPoolRuntime*);
    bool (*collect_actual_extra_draw)(void*,const MarvelStage01ClassLocalScope*,const SceneObject*,StageActor*,size_t,size_t*);
    MarvelStage01BodyOwner *hero_assets;
    uint64_t canonical_character,actual_template;
    MarvelOriginalDamageCounter *damage;
    uint64_t process_generation;
    uint64_t *durable_allocation,*durable_guid;
    const MarvelClassHeroActualCameraOps *camera;
    const MarvelLevel01ClassHeroDrawOps *hero_draw;
    volatile uint32_t*hero_progress;
} MarvelLevel01JointHeroClassInput;
#endif
