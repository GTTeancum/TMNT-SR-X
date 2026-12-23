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
 /* Actual original source RigidBody.CollisionMask bit0 transition.
  * No generic native physics-init or unverified actor. */
 bool (*set_playfield_collision)(void*,SceneObject*,uint64_t,bool enabled);
 bool (*update_collisions)(void*,SceneObject*,uint64_t,bool force); /* #8231 */
 bool (*play_animation)(void*,SceneObject*,uint64_t,MarvelCookedBytes actual_anim,bool force,float speed);
 bool (*get_has_shadow)(void*,SceneObject*,uint64_t,bool*);
 bool (*read_visible)(void*,SceneObject*,uint64_t,bool*);
 bool (*toggle_shadow)(void*,SceneObject*,uint64_t,bool visible,bool source_force);
 bool (*set_render_priority)(void*,SceneObject*,uint64_t,MarvelCookedBytes exact_priority); /* empty clears */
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
 bool shadow_override_pending; /* proof sidecar, source changed_shadow is sticky */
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
/* Original #8225/#8233 exact first waiting state. Actual Stage01 pre-
 * Trigger actions are only three immediate-done classes. Stops before
 * actual SpawnTrigger.Start (original would Fail.Throw). Never advances
 * into later combat/animation or pretends source effects happened. */
bool marvel_native_spawn_sequence_start_pre_spawn(MarvelNativeSpawnSequencePlayer*);
/* Source Reset when current action null or source Trigger reached by
 * pre-spawn. Actual Stop cleanup requires real original actor callbacks;
 * unsupported active post-trigger action is rejected. */
bool marvel_native_spawn_sequence_reset_waiting(MarvelNativeSpawnSequencePlayer*);
bool marvel_native_spawn_sequence_player_release(MarvelNativeSpawnSequencePlayer*);
bool marvel_native_spawn_sequence_release(MarvelNativeSpawnSequenceOwner*);
#endif
