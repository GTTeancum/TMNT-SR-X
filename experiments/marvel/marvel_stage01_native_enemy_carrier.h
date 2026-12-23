#ifndef MARVEL_STAGE01_NATIVE_ENEMY_CARRIER_H
#define MARVEL_STAGE01_NATIVE_ENEMY_CARRIER_H
#include "marvel_stage01_native_level_writer.h"
#include "marvel_stage01_native_common_character.h"
/* Source-native carrier metadata only. Genuine original typed sidecar
 * owns all subclass fields, attacks, spawn semantics and original GUID.
 * Native OBJ_ENEMY means real Enemy-compatible physical storage at
 * factory admission, not permission to use stock enemyInit/LvlEnemy. */
typedef struct MarvelStage01EnemyCarrier {
    const MarvelStage01TypedCatalog *catalog;
    size_t ordinal;
    MarvelCookedGuid guid,spawner;
    MarvelCookedStageType type;
    const MarvelCookedRoleField *fields;size_t field_count;
    MarvelCookedBytes animator;
    MarvelStage01WireCharClass wire;
} MarvelStage01EnemyCarrier;
bool marvel_stage01_enemy_carrier_source(const MarvelStage01TypedCatalog *,size_t,MarvelStage01EnemyCarrier *);
bool marvel_stage01_emit_native_enemy_carrier(MarvelStage01PlacedWriter *,size_t);
#endif
