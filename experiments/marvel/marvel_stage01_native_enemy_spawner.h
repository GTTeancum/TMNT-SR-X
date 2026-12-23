#ifndef MARVEL_STAGE01_NATIVE_ENEMY_SPAWNER_H
#define MARVEL_STAGE01_NATIVE_ENEMY_SPAWNER_H
#include "marvel_stage01_native_level_writer.h"
#include "animdata.h"
/* Genuine AnimatedEnemySpawner class has a source Enemy owner, not stock
 * AnimatedSpawner pool/spawn-animation/strategy metadata. Eager data
 * retained from original 20 fields and original source row only. */
typedef struct MarvelStage01EnemySpawnerSource {
    size_t ordinal;
    MarvelCookedGuid guid;
    MarvelCookedBytes animator,idle,spawn,post_spawn,overlay;
    uint8_t color[4];
    int orientation,idle_start;
    int32_t audibility_zone[4];
    bool enable_messages,face_right,reenable_messages,deactivate,manage_enemy,pause_before_spawn;
    float freeze,shake_duration,shake[2],offset[3],spawn_duration;
} MarvelStage01EnemySpawnerSource;
bool marvel_stage01_enemy_spawner_source(const MarvelStage01TypedCatalog *,size_t,MarvelStage01EnemySpawnerSource *);
bool marvel_stage01_emit_native_enemy_spawner(MarvelStage01PlacedWriter *,size_t);
/* Pure exact source metadata writer only: source Idle/Reset class and
 * native animator inputs still require genuine asset and owner binding.
 * Do not feed LVL_OBJ_OTHER carrier to stock WaveProxy or use LvlSpawner.
 * Original Enemy.Reset.SetupSpawner resolves this source GUID, calls
 * Setup(actual GameObjectData) and positions it at Enemy.Position+Offset.
 * Original source actor must be materialized with that true owner. */
bool marvel_stage01_enemy_spawner_source_owner(const MarvelStage01TypedCatalog *,
    size_t enemy_ordinal,const MarvelStage01EnemySpawnerSource *);
#endif
