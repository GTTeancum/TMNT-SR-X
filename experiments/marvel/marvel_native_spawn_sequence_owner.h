#ifndef MARVEL_NATIVE_SPAWN_SEQUENCE_OWNER_H
#define MARVEL_NATIVE_SPAWN_SEQUENCE_OWNER_H
#include "marvel_cooked_spawn_sequences.h"
#include "scene.h"
/* Original singleton LoadReloadableAsset + preload Setup ownership. The
 * actual SourceContent owner retains exact typed decoded source occurrence;
 * a caller-supplied digest/fixture is not source authority. */
typedef struct MarvelNativeSpawnSequenceOps {
 void *ctx;
 bool (*owns_source)(void*,MarvelCookedBytes key,MarvelCookedBytes decoded,uint64_t source_generation);
 bool (*owns_actor)(void*,const SceneObject*,uint64_t allocation_generation);
 /* Independently read actual inline Enemy source SpawnSequenceIDForList
  * occurrences including migrated legacy ID if original reached branch. */
 bool (*owns_actor_ids)(void*,const SceneObject*,uint64_t,const MarvelCookedGuid*,size_t);
 /* Actual reached DamageTaker setter in source Reset -> Stop, not stock
  * combat fallback or an unverified callback-success placeholder. */
 bool (*set_invulnerable)(void*,SceneObject*,uint64_t,bool);
} MarvelNativeSpawnSequenceOps;
typedef struct MarvelNativeSpawnSequenceOwner {
 const MarvelNativeSpawnSequenceOps *ops;
 MarvelCookedSpawnSequences catalog;
 uint64_t source_generation,lease;
 size_t live_players;
 bool preloaded;
} MarvelNativeSpawnSequenceOwner;
typedef struct MarvelNativeSpawnSequencePlayer {
 MarvelNativeSpawnSequenceOwner *owner;
 SceneObject *actor;
 uint64_t actor_generation,lease;
 MarvelCookedGuid *ids;
 size_t id_count,matched_rows,action_count;
 /* Original #8222 AddRange shares source action object references. Do
  * not clone per actor. Independent list/state per source player. */
 const MarvelSpawnActionSource **actions;
 float previous_timer,timer;
 int32_t play_index;
 size_t reset_visits;
 bool have_play_index,pre_spawn,changed_priority,changed_shadow,changed_collisions;
 bool created,present;
} MarvelNativeSpawnSequencePlayer;
bool marvel_native_spawn_sequence_prepare(MarvelNativeSpawnSequenceOwner*,const MarvelNativeSpawnSequenceOps*,MarvelCookedBytes key,MarvelCookedBytes decoded,uint64_t generation,uint64_t*serial);
bool marvel_native_spawn_sequence_live(const MarvelNativeSpawnSequenceOwner*);
/* Pure actual source AddRange/ref plan, can be used for independent host
 * readback without fabricating native actor lifecycle. Caller owns out. */
bool marvel_native_spawn_sequence_plan(const MarvelNativeSpawnSequenceOwner*,const MarvelCookedGuid*,size_t,const MarvelSpawnActionSource***out,size_t*count,size_t*matched);
/* Success present=false is actual original null result when no source ID
 * matches; distinct from invalid source/owner. Initial-only scope has no
 * animation/attack action execution. */
bool marvel_native_spawn_sequence_create(MarvelNativeSpawnSequenceOwner*,SceneObject*,uint64_t actor_generation,const MarvelCookedGuid*,size_t,uint64_t*serial,MarvelNativeSpawnSequencePlayer*);
bool marvel_native_spawn_sequence_player_live(const MarvelNativeSpawnSequencePlayer*);
bool marvel_native_spawn_sequence_reset_initial(MarvelNativeSpawnSequencePlayer*);
bool marvel_native_spawn_sequence_player_release(MarvelNativeSpawnSequencePlayer*);
bool marvel_native_spawn_sequence_release(MarvelNativeSpawnSequenceOwner*);
#endif
