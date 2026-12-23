#ifndef MARVEL_STAGE01_ENEMY_INITIAL_STATE_H
#define MARVEL_STAGE01_ENEMY_INITIAL_STATE_H
#include "marvel_stage01_source_registry.h"
#include "marvel_stage01_live_actor_dispatch.h"
/* Source Enemy.GetCamBlockTrigger/GetWave scan actual original source
 * CameraBlockTrigger occurrences, Waves list and exact GroupID members
 * in first-hit order. Retain both authored and live physical identity. */
typedef struct {
    const MarvelStage01TypedActor *actor,*spawner_source,*camblock_source;
    const MarvelStage01TypedGroup *group;
    const MarvelCookedRoleField *wave_start_active;
    MarvelCookedGuid spawner_handle;
    size_t actor_ordinal,camblock_ordinal,wave_ordinal,group_ordinal;
    bool spawner_resolves,spawn_legacy_empty;
    uint8_t source_initial_state; /* actual Enemy.InitState (0/1/2/7) */
} MarvelStage01EnemyInitialState;
bool marvel_stage01_enemy_initial_state_source(const MarvelStage01TypedCatalog*,size_t,MarvelStage01EnemyInitialState*);
bool marvel_stage01_enemy_initial_state_live(const MarvelStage01SourceRegistry*,MarvelStage01LiveFactoryOwner*,
    const MarvelStage01LiveCharacter*,MarvelStage01EnemyInitialState*,MarvelStage01LiveSpawner**,SceneObject**);
#endif
