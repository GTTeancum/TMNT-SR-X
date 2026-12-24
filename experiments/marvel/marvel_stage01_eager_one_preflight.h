#ifndef MARVEL_STAGE01_EAGER_ONE_PREFLIGHT_H
#define MARVEL_STAGE01_EAGER_ONE_PREFLIGHT_H
#include "marvel_stage01_eager_session.h"
#include "marvel_stage01_native_stage_preflight.h"
#include "marvel_stage01_visual_package_preflight.h"
#include "marvel_stage01_particle_pool_preflight.h"
#include "marvel_stage01_spawn_sequence_preflight.h"
typedef struct {
    const MarvelStage01NativeStagePreflight *stage;
    const MarvelLevel01VisualPackage *visual;
    size_t actual_level_extent;
    MarvelAttackFXRuntime *attack_fx;
    MarvelStage01ParticlePoolPreflight *particles;
    MarvelRetainedAnimOwner *animations;
    const MarvelStage01SpawnSequencePreflight *spawn;
    uint64_t *durable_serial;
    volatile uint32_t *progress;
    bool full_grounded_bug_scope;
} MarvelStage01EagerOneInput;
typedef struct {
    MarvelStage01EagerLocalProof actor;
    uint32_t step;
    size_t physical_actor_bytes,common_storage_bytes,link_storage_bytes,random_draws;
    uint32_t source_message_links;
    char failure[160];
    void*pinned_failure;
    bool retired,accepted;
} MarvelStage01EagerOneRecord;
/* Actual isolated source Enemy.Init and Reset on genuine native Scene,
 * selected solely by authenticated original authored row30. No Story,
 * participant, Product READY, PostReset, actual controller or frame claim. */
bool marvel_stage01_eager_one_preflight(MarvelStage01EagerOneRecord*,const MarvelStage01EagerOneInput*);
#endif
