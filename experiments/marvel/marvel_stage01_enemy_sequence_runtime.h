#ifndef MARVEL_STAGE01_ENEMY_SEQUENCE_RUNTIME_H
#define MARVEL_STAGE01_ENEMY_SEQUENCE_RUNTIME_H
#include "marvel_stage01_eager_enemy_runtime.h"
#include "marvel_stage01_enemy_spawn_sequence_input.h"
#include "marvel_native_spawn_sequence_owner.h"
typedef struct {
    MarvelStage01LiveCharacter*actor;
    uint64_t actor_generation;
    MarvelStage01EnemySpawnSequenceInput source;
    MarvelCookedGuid *ids;
    MarvelNativeSpawnSequencePlayer player;
    const MarvelStage01EnemyLocalAttacks *local_attacks;
    bool local_attack_source_bound,prepared;
} MarvelStage01EnemySequenceEntry;
typedef struct {
    void *ctx;
    /* Actual shared source common virtual methods (not stock). */
    bool (*toggle_shadow)(void*,MarvelStage01NativeCommonActor*,bool,bool);
    bool (*set_render_priority)(void*,MarvelStage01NativeCommonActor*,MarvelCookedBytes);
    bool (*set_body_position)(void*,MarvelStage01NativeCommonActor*,Vec3);
} MarvelStage01EnemySequenceActorOps;
typedef struct {
    MarvelStage01CommonRuntime*common;
    MarvelStage01EagerEnemyRuntime*enemies;
    MarvelNativeSpawnSequenceOwner source;
    MarvelNativeSpawnSequenceOps source_ops;
    const MarvelStage01EnemySequenceActorOps*actor_ops;
    MarvelStage01EnemySequenceActorOps direct_actor_ops;
    MarvelStage01EnemySequenceEntry *entries;
    size_t capacity;
    uint64_t *serial;
    void *source_ctx;
    bool (*owns_source)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    bool prepared,failed;
} MarvelStage01EnemySequenceRuntime;
typedef enum {
    MARVEL_SEQUENCE_RESET_JUST_SPAWNED,
    MARVEL_SEQUENCE_RESET_WAIT_HIDDEN,
    MARVEL_SEQUENCE_RESET_WAIT_CAMBLOCK,
    MARVEL_SEQUENCE_RESET_WAIT_VISIBILITY,
    MARVEL_SEQUENCE_RESET_SOURCE_MESSAGE
} MarvelStage01EnemySequenceResetVisit;
bool marvel_stage01_enemy_sequence_prepare(MarvelStage01EnemySequenceRuntime*,MarvelStage01CommonRuntime*,
    MarvelStage01EagerEnemyRuntime*,MarvelCookedBytes actual_decoded,uint64_t generation,uint64_t*,
    MarvelStage01EnemySequenceEntry*,size_t,const MarvelStage01EnemySequenceActorOps*,void*,bool(*owns_source)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t));
/* At actual Enemy.Init reached SetupSpawnSequence only. Original source
 * local EnemyAttackID.set_Source precedes CreateSpawnSequence. */
bool marvel_stage01_enemy_sequence_setup(MarvelStage01EnemySequenceRuntime*,MarvelStage01SubtypeActor*);
/* At one of the five verified source call sites ONLY (not direct
 * Enemy.Reset). Must be reached by real native class state/message owner. */
bool marvel_stage01_enemy_sequence_reset_reached(MarvelStage01EnemySequenceRuntime*,MarvelStage01LiveCharacter*,MarvelStage01EnemySequenceResetVisit);
bool marvel_stage01_enemy_sequence_start_pre_spawn(MarvelStage01EnemySequenceRuntime*,MarvelStage01LiveCharacter*);
const MarvelStage01EnemySequenceEntry *marvel_stage01_enemy_sequence_member(const MarvelStage01EnemySequenceRuntime*,const MarvelStage01LiveCharacter*);
#endif
