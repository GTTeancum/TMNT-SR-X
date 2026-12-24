#ifndef MARVEL_STAGE01_ENEMY_POST_RESET_OWNER_H
#define MARVEL_STAGE01_ENEMY_POST_RESET_OWNER_H
#include "marvel_stage01_enemy_initial_state.h"
#include "marvel_stage01_enemy_reset_owner.h"
#include "marvel_stage01_enemy_sequence_runtime.h"
typedef struct {
    MarvelStage01LiveCharacter*actor;
    uint64_t allocation_generation;
    MarvelStage01EnemyInitialState source;
    MarvelStage01LiveSpawner*spawner;
    SceneObject*camblock;
    float roam_idle_timer;
    uint64_t completed_reset_visit;
    bool set_state_complete;
} MarvelStage01EnemyPostResetEntry;
typedef struct {
    MarvelStage01EagerEnemyRuntime *enemies;
    MarvelStage01EnemyResetOwner *reset;
    MarvelStage01EnemySequenceRuntime *sequences;
    MarvelStage01LiveFactoryOwner *factory;
    MarvelStage01SourceRegistry *registry;
    MarvelStage01EnemyPostResetEntry *entries;
    size_t capacity;
    bool prepared,failed;
} MarvelStage01EnemyPostResetOwner;
bool marvel_stage01_enemy_post_reset_prepare(MarvelStage01EnemyPostResetOwner*,MarvelStage01EagerEnemyRuntime*,
    MarvelStage01EnemyResetOwner*,MarvelStage01EnemySequenceRuntime*,MarvelStage01LiveFactoryOwner*,
    MarvelStage01SourceRegistry*,MarvelStage01EnemyPostResetEntry*,size_t);
/* Reached actual original Enemy.PostReset after inherited Character
 * component PostReset. Source first initial waiting states direct. */
bool marvel_stage01_enemy_post_reset(MarvelStage01EnemyPostResetOwner*,MarvelStage01SubtypeActor*);
bool marvel_stage01_enemy_initial_state_entry(MarvelStage01EnemyPostResetOwner*,MarvelStage01SubtypeActor*,unsigned,const char*,int,float);
#endif
