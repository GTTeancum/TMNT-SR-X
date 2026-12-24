#ifndef MARVEL_STAGE01_JOINT_REMAINING_SCOPE_H
#define MARVEL_STAGE01_JOINT_REMAINING_SCOPE_H
#include "marvel_stage01_joint_breakable_scope.h"
#include "marvel_stage01_pickup_eager_runtime.h"
#include "marvel_stage01_spawner_eager_runtime.h"
#include "marvel_stage01_noncharacter_animated_owner.h"
#include "marvel_stage01_class_cinematic_actual_owners.h"
typedef struct {
    const MarvelLevel01VisualPackage*visual;
    const MarvelStage01SpawnSequencePreflight*sequence;
    const MarvelSourceCharacterCatalog*characters;
    const MarvelSourcePlayerOps*player_ops;
    uint64_t*serial;
    MarvelStage01ClassLocalScope*scope;
    MarvelStage01ClassEmptyPlayers players;
    MarvelStage01EagerSession eager;
    MarvelStage01BreakableEagerRuntime breakable;
    MarvelStage01PickupEagerRuntime pickup;
    MarvelStage01SpawnerEagerRuntime spawner;
    MarvelStage01NonCharacterAnimatedOwner animation;
    MarvelStage01NonCharacterAnimatedEntry animation_rows[20];
    MarvelStage01NonCharacterAnimatedHooks animation_hooks;
    MarvelStage01PickupEagerHooks pickup_hooks;
    MarvelStage01SpawnerEagerHooks spawner_hooks;
    MarvelStage01EnemyResetOps reset_ops;
    MarvelStage01EagerRemainingServices remaining;
    MarvelStage01ClassBatchExtra extra;
    MarvelLevel01JointHeroClassInput joint;
    bool mask[412],without_custom_breakable,prepared,finished,failed;
    size_t count, verified;
} MarvelStage01JointRemainingScope;
bool marvel_stage01_joint_remaining_scope_prepare(MarvelStage01JointRemainingScope*,const MarvelLevel01VisualPackage*,
    const MarvelStage01SpawnSequencePreflight*,const MarvelSourceCharacterCatalog*,const MarvelSourcePlayerOps*,uint64_t*);
/* Narrow authentic source init/reset only: exclude four frame0 custom SpawnDumpster Breakables,
 * CubeBreakable and their four actual dependent/target Enemy rows. */
bool marvel_stage01_joint_remaining_no_custom_scope_prepare(MarvelStage01JointRemainingScope*,const MarvelLevel01VisualPackage*,
    const MarvelStage01SpawnSequencePreflight*,const MarvelSourceCharacterCatalog*,const MarvelSourcePlayerOps*,uint64_t*);
#endif
