/* Actual target ABI layout constants for source owner memory planning.
 * This is compiled data size evidence, not runtime kernel/free RAM.
 * Decoder can read uint32_t array from target .rdata object. */
#include "cooked_stage01_catalog.h"
#include "cooked_playfield_read.h"
#include "marvel_stage01_eager_session.h"
#include "marvel_stage01_common_runtime.h"
#include <stdint.h>
const uint32_t marvel_native_memory_layout_sizes[]={
 sizeof(MarvelCookedRoleField),
 sizeof(MarvelStage01TypedActor),
 sizeof(MarvelStage01TypedGroup),
 sizeof(MarvelCookedGuid),
 sizeof(MarvelCookedHeight),
 sizeof(MarvelStage01LiveCharacter),
 sizeof(MarvelStage01CommonRuntimeActor),
 sizeof(MarvelStage01SubtypeActor),
 sizeof(MarvelStage01EagerEnemyEntry),
 sizeof(MarvelStage01EagerClassEffectivityEntry),
 sizeof(MarvelStage01EnemySequenceEntry),
 sizeof(MarvelStage01EnemyResetEntry),
 sizeof(MarvelStage01EnemyPostResetEntry)
};
