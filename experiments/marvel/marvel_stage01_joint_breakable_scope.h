#ifndef MARVEL_STAGE01_JOINT_BREAKABLE_SCOPE_H
#define MARVEL_STAGE01_JOINT_BREAKABLE_SCOPE_H
#include "marvel_level01_joint_hero_class_input.h"
#include "marvel_level01_visual_package.h"
#include "marvel_stage01_spawn_sequence_preflight.h"
#include "marvel_stage01_eager_batch_adapter.h"
#include "marvel_stage01_breakable_eager_runtime.h"
typedef struct {
    const MarvelLevel01VisualPackage*visual;
    const MarvelStage01SpawnSequencePreflight*sequence;
    uint64_t*serial;
    MarvelStage01ClassLocalScope*scope;
    MarvelStage01EagerSession eager;
    MarvelStage01BreakableEagerRuntime breakable;
    MarvelStage01EnemyResetOps reset_ops;
    MarvelStage01EagerRemainingServices remaining;
    MarvelStage01ClassBatchExtra extra;
    MarvelLevel01JointHeroClassInput joint;
    bool mask[412],prepared,finished,failed;
} MarvelStage01JointBreakableScope;
/* Exact actual source Garbage_011 ordinal256, sole ordinary Breakable
 * without source Spawner/Pickup/Trigger handles, alongside 121 proven
 * actual source classes. Original full room still unavailable. */
bool marvel_stage01_joint_breakable_scope_prepare(MarvelStage01JointBreakableScope*,const MarvelLevel01VisualPackage*,
    const MarvelStage01SpawnSequencePreflight*,uint64_t*);
#endif
