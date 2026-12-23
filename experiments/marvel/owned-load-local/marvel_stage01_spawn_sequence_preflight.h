#ifndef MARVEL_STAGE01_SPAWN_SEQUENCE_PREFLIGHT_H
#define MARVEL_STAGE01_SPAWN_SEQUENCE_PREFLIGHT_H
#include "marvel_owned_files.h"
#include "marvel_native_spawn_sequence_owner.h"
#include "marvel_stage01_enemy_spawn_sequence_input.h"
typedef struct {
 MarvelNativeSpawnSequenceOwner source;
 MarvelNativeSpawnSequenceOps ops;
 MarvelCookedBytes decoded;
 uint64_t generation,serial;
 uint8_t window[4096];char path[512];
 uint32_t step,actors,players,matched,action_refs,invulnerability,immediate,trigger_first;
 bool accepted;
} MarvelStage01SpawnSequencePreflight;
/* Actual original global singleton decode and Setup preload plus exact typed
 * source Enemy CreateSpawnSequence reference plans, independent of native
 * physical actors. No fake Actor.Init/Reset, membership or live effects. */
bool marvel_stage01_spawn_sequence_preflight(MarvelStage01SpawnSequencePreflight*,const MarvelStage01TypedCatalog*,uint64_t actual_original_generation);
#endif
