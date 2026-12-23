#ifndef MARVEL_STAGE01_ENEMY_SPAWN_SEQUENCE_INPUT_H
#define MARVEL_STAGE01_ENEMY_SPAWN_SEQUENCE_INPUT_H
#include "cooked_stage01_catalog.h"
#include "marvel_cooked_spawn_sequences.h"
typedef struct MarvelStage01EnemySpawnSequenceInput {
    const MarvelStage01TypedCatalog *catalog;
    const MarvelStage01TypedActor *actor;
    const MarvelCookedRoleField *local_attack_reference;
    const MarvelCookedRoleField *list_count;
    size_t source_ordinal,count;
    MarvelCookedGuid legacy_id; /* original ctor ID genuinely empty for cooked actor */
    MarvelCookedGuid*ids; /* caller-owned exact ordered source list */
} MarvelStage01EnemySpawnSequenceInput;
/* Exact original cooked Enemy role: SpawnSequenceAttackID bound to same
 * local Enemy, and complete SpawnSequences list. Legacy nonserialized ID
 * is the source ctor's empty value; if a future reader actually includes
 * nonempty legacy ID, update original migration rather than skip it. */
bool marvel_stage01_enemy_spawn_sequence_input(const MarvelStage01TypedCatalog*,size_t,
    MarvelCookedGuid*,size_t,MarvelStage01EnemySpawnSequenceInput*);
bool marvel_stage01_enemy_spawn_sequence_input_matches(const MarvelStage01EnemySpawnSequenceInput*);
#endif
