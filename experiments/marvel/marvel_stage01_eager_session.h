#ifndef MARVEL_STAGE01_EAGER_SESSION_H
#define MARVEL_STAGE01_EAGER_SESSION_H
#include "marvel_stage01_eager_subtype_bridge.h"
#include "marvel_stage01_class_local_scope.h"
#include "marvel_stage01_instanced_pool_registry_bridge.h"
#include "marvel_level01_source_class_rng.h"
typedef struct {
    MarvelStage01LiveFactoryOwner factory;
    MarvelStage01SubtypeRuntime subtypes;
    MarvelStage01SourceClassOwner classes;
    MarvelStage01EagerEnemyRuntime enemies;
    MarvelStage01EagerClassEffectivity effectivity;
    MarvelStage01EnemySequenceRuntime sequences;
    MarvelStage01EnemyResetOwner reset;
    MarvelStage01EnemyPostResetOwner post_reset;
    MarvelSourceClassContext context;
    MarvelStage01EagerSubtypeBridge bridge;
    MarvelStage01InstancedPoolOwner instances;
    MarvelStage01InstancedPoolRegistryBridge instance_registry;
    MarvelStage01InstancedPoolEntry instance_rows[6];
    MarvelStage01SubtypeActor *subtype_rows;
    MarvelStage01EagerEnemyEntry *enemy_rows;
    MarvelStage01EagerClassEffectivityEntry *effective_rows;
    MarvelStage01EnemySequenceEntry *sequence_rows;
    MarvelStage01EnemyResetEntry *reset_rows;
    MarvelStage01EnemyPostResetEntry *post_rows;
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01SourceRegistry *registry;
    size_t capacity,source_actor_bytes;
    bool included[412],scoped,prepared,failed;
} MarvelStage01EagerSession;
/* Actual retained source class owners; no gameplay resources fabricated.
 * Scope optional exact emitted-row mask only for actual CLASS_PROOF;
 * NULL means production full original 247-class factory. */
bool marvel_stage01_eager_session_prepare(MarvelStage01EagerSession*,MarvelStage01ProductCommonOwner*,MarvelStage01SourceRegistry*,
    MarvelNativeAttackOwner*,MarvelParticleRuntimeOwner*,uint64_t source_generation,uint64_t source_owner,
    MarvelCookedBytes actual_spawn_sequences,void*source_ctx,bool(*owns_source)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),
    const MarvelStage01EnemyResetOps*,const MarvelSourceClassContextOps*,
    const MarvelStage01LiveSpawnerOps*,const MarvelStage01LivePickupOps*,const MarvelStage01InstancedPoolServices*,
    const MarvelStage01EagerRemainingServices*,const bool included[412],size_t count,uint64_t*serial);
bool marvel_stage01_eager_multi_mask(const MarvelStage01ClassAdmissionProof*,bool[412],size_t*);
typedef struct {
    uint32_t step;
    size_t source_ordinal,emitted,constructed,initialized,reset,verified;
    size_t attack_rows,sequence_actions;
    MarvelSceneIdentity identity;
    bool accepted;
} MarvelStage01EagerLocalProof;
/* Exact actual original source ordinal30 grounded normal Enemy (no
 * source Spawner/Pickup/Trigger dependency). Source class Init/Reset
 * scope only before PostReset, which would require real CamBlock/wave
 * owner and actual source pre-spawn effects. Caller supplies actual
 * prepared local Scene scope and genuine global assets/RNG. */
bool marvel_stage01_eager_class_first_enemy_mask(const MarvelStage01ClassAdmissionProof*,bool included[412],size_t*);
bool marvel_stage01_eager_session_run_local(MarvelStage01EagerLocalProof*,MarvelStage01EagerSession*,MarvelStage01ClassLocalScope*,MarvelLevel01SourceClassRng*,MarvelSourceNewGuidOwner*);
/* Release successful isolated class storage only. Actual source bus unlink,
 * native member removal/revoke and retained source resource release; this
 * is diagnostic cleanup, not a claim of full source Scene.Uninit. */
bool marvel_stage01_eager_session_retire_local(MarvelStage01EagerSession*,MarvelStage01ClassLocalScope*);
/* Genuine offline class scope authority: original NonPlayerCharacter.Role
 * checks actual network disconnected then returns base Role0, actual
 * GameObject2d.HasAuthority returns true for Role0. */
bool marvel_stage01_eager_offline_authority(MarvelStage01ProductCommonOwner*,const MarvelStage01LiveCharacter*,bool*);
#endif
