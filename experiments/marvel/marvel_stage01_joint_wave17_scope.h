#ifndef MARVEL_STAGE01_JOINT_WAVE17_SCOPE_H
#define MARVEL_STAGE01_JOINT_WAVE17_SCOPE_H
#include "marvel_stage01_joint_eager_scope.h"
#include "marvel_stage01_class_wave17_owner.h"
#include "marvel_stage01_class_cinematic_runtime.h"
typedef struct {
    MarvelStage01JointEagerScope eager;
    MarvelStage01ClassCinematicAssets cinematic_assets;
    MarvelStage01ClassCinematicRuntime cinematic_runtime;
    MarvelStage01ClassCinematicBatch cinematics;
    MarvelStage01ClassWave17Owner wave;
    MarvelStage01ClassBatchExtra extra;
    MarvelLevel01JointHeroClassInput joint;
    MarvelHeroClassInputs *hero_inputs;
    const MarvelCookedFileOps*files;
    bool mask[412],cinematic_mask[412];
    size_t cp_verified,enemy_post_reset_visits;
    /* Optional actual per-Enemy source PostReset before lower source
     * CamBlock ordinal17. This is a scoped source diagnostic, not every
     * omitted GameObjectLayer.PostReset visit. */
    bool request_enemy_post_reset,post_reset_done,prepared,finished,failed;
} MarvelStage01JointWave17Scope;
/* Real 121 Basic/plain/PFX + 56 Enemy + 16 CamBlock + exact three
 * actual CP source shells, one scoped Scene. The selected wave method
 * executes only after all included lifecycle source visits. */
bool marvel_stage01_joint_wave17_scope_prepare(MarvelStage01JointWave17Scope*,const MarvelLevel01VisualPackage*,const MarvelStage01SpawnSequencePreflight*,const MarvelCookedFileOps*,MarvelHeroClassInputs*,uint64_t*);
bool marvel_stage01_joint_wave17_prepare_actual(void*,MarvelStage01ClassLocalScope*,MarvelOriginalGlobalPoolRuntime*);
bool marvel_stage01_joint_wave17_prepare_cinematics(void*,MarvelStage01ClassLocalScope*,MarvelLevel01ClassBasicOwner*);
#endif
