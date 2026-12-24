#ifndef MARVEL_STAGE01_JOINT_BOSS_SCOPE_H
#define MARVEL_STAGE01_JOINT_BOSS_SCOPE_H
#include "marvel_level01_joint_hero_class_input.h"
#include "marvel_level01_visual_package.h"
#include "marvel_stage01_spawn_sequence_preflight.h"
#include "marvel_stage01_eager_batch_adapter.h"
#include "marvel_stage01_boss_eager_runtime.h"
#include "marvel_stage01_instanced_pool_runtime.h"
#include "marvel_stage01_class_cinematic_actual_owners.h"
/* Actual typed source narrow Boss+six source templates, all physical
 * native factory bodies plus 100 exact detached source clone members.
 * Source class proof only, not selected Story or complete level. */
typedef struct {
    void *ctx;
    bool (*set_original_audio_parameter)(void*,const MarvelStage01BossEagerRuntime*,const char*,float);
} MarvelStage01JointBossAudio;
typedef struct {
    void*ctx;
    bool (*prepare)(void*,MarvelStage01ClassLocalScope*,const MarvelStage01ClassEmptyPlayers*,uint64_t*,
       const MarvelStage01LiveSpawnerOps**,const MarvelStage01LivePickupOps**,const MarvelStage01EagerRemainingServices**);
    bool (*bind)(void*,MarvelStage01EagerSession*);
} MarvelStage01JointBossAdditional;
typedef struct {
    const MarvelLevel01VisualPackage*visual;
    const MarvelStage01SpawnSequencePreflight*sequence;
    const MarvelSourceCharacterCatalog*characters;
    const MarvelSourcePlayerOps*player_ops;
    const MarvelStage01JointBossAudio*audio;
    uint64_t*serial;
    MarvelStage01ClassLocalScope*scope;
    MarvelOriginalGlobalPoolRuntime*pools;
    MarvelStage01ClassEmptyPlayers players;
    MarvelStage01EagerSession eager;
    MarvelStage01BossEagerRuntime boss;
    MarvelStage01BossEagerOps boss_ops;
    MarvelStage01InstancePoolRuntime instances;
    MarvelStage01InstancePoolRuntimeHooks instance_hooks;
    MarvelStage01InstancePoolBinding instance_bindings[6];
    MarvelStage01EagerRemainingServices remaining;
    MarvelStage01EnemyResetOps reset_ops;
    MarvelStage01ClassBatchExtra extra;
    MarvelLevel01JointHeroClassInput joint;
    bool mask[412];
    size_t authored_verified,clone_verified,additional_classes,authored_count;
    const MarvelStage01JointBossAdditional*extension;
    const MarvelStage01EagerRemainingServices*extension_services;
    volatile uint32_t *progress;
    bool prepared,finished,failed;
} MarvelStage01JointBossScope;
bool marvel_stage01_joint_boss_scope_prepare(MarvelStage01JointBossScope*,const MarvelLevel01VisualPackage*,
    const MarvelStage01SpawnSequencePreflight*,const MarvelSourceCharacterCatalog*,const MarvelSourcePlayerOps*,
    const MarvelStage01JointBossAudio*,uint64_t*);
#endif
