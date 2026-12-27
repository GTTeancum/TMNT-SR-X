#ifndef MARVEL_PRODUCT_ENEMY_GRABBER_SOURCE_H
#define MARVEL_PRODUCT_ENEMY_GRABBER_SOURCE_H
#include "cooked_stage01_catalog.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* The original EnemyGrabber is the actual retained Enemy base object
 * with a distinct virtual GetGrabMultiHit override. No actor clone or
 * replacement state machine. All mutable source callbacks are mandatory. */
typedef struct MarvelProductEnemyGrabberSource MarvelProductEnemyGrabberSource;
typedef enum MarvelEnemyGrabberVisit {
 MARVEL_ENEMY_GRABBER_VIRTUAL_MULTIHIT=1,
 MARVEL_ENEMY_GRABBER_STATE_GRAB_ENTER_TAIL,
 MARVEL_ENEMY_GRABBER_STATE_GRAB_TICK_PREFIX
} MarvelEnemyGrabberVisit;
typedef enum MarvelEnemyGrabberTickResult {
 MARVEL_ENEMY_GRABBER_TICK_CONTINUE=1,
 MARVEL_ENEMY_GRABBER_TICK_RETURN
} MarvelEnemyGrabberTickResult;
typedef struct MarvelProductEnemyGrabberOps {
 void*ctx;
 /* Actual exact typed authored row, actual same already constructed
    native Enemy base, distinct source virtual class and current Scene.
    Not a type-name-only receipt. Must authenticate actual lifetime. */
 bool(*owns_actual_enemy)(void*,const MarvelProductEnemyGrabberSource*);
 bool(*owns_reached_visit)(void*,const MarvelProductEnemyGrabberSource*,MarvelEnemyGrabberVisit,uint64_t);
 bool(*read_current_enemy_attack)(void*,const void**);
 bool(*read_attack_list)(void*,const void*,const void**);
 bool(*read_attack_count)(void*,const void*,size_t*);
 bool(*read_current_attack_step)(void*,uint8_t*);
 bool(*read_attack_item)(void*,const void*,size_t,const void**);
 bool(*read_attack_id)(void*,const void*,const void**);
 /* Actual GetAttack on original ID object. Null is a real result.
    If nonnull, source castclass MeleeAttackStats must succeed. */
 bool(*resolve_attack)(void*,const void*,const void**);
 bool(*owns_melee_attack)(void*,const void*);
 bool(*read_attack_name)(void*,const void*,MarvelCookedBytes*);
 bool(*read_current_attack)(void*,const void**);
 bool(*read_grab_multihit_id)(void*,const void**);
 /* Actual inherited Enemy.StateGrab source occurrences. Enter tail is
    only after genuine StartGrab and actual prior multihit/animation
    branch, not a synthetic request to grab or enable a hero. */
 bool(*read_current_stage)(void*,const void**);
 bool(*read_is_prologue)(void*,const void*,bool*);
 bool(*read_local_host_player)(void*,const void**);
 bool(*read_player_hero)(void*,const void*,unsigned,void**);
 bool(*set_hero_disabled)(void*,void*,bool);
 bool(*read_grab_target)(void*,const void**);
 bool(*stop_grab)(void*,unsigned);
 bool(*read_active_player_object)(void*,const void*,bool*);
} MarvelProductEnemyGrabberOps;
struct MarvelProductEnemyGrabberSource {
 const MarvelProductEnemyGrabberOps*ops;
 const MarvelStage01TypedCatalog*catalog;
 const MarvelStage01TypedActor*typed;
 const void*actual_enemy;
 uint64_t context,scene,actor,incarnation,visit;
 MarvelEnemyGrabberVisit phase;
 bool prepared,failed;
};
bool marvel_product_enemy_grabber_source_prepare(MarvelProductEnemyGrabberSource*,const MarvelProductEnemyGrabberOps*,const MarvelStage01TypedCatalog*,size_t,const void*,uint64_t,uint64_t,uint64_t,uint64_t);
bool marvel_product_enemy_grabber_get_grab_multihit(MarvelProductEnemyGrabberSource*,uint64_t,const void**);
bool marvel_product_enemy_grabber_state_grab_enter_tail(MarvelProductEnemyGrabberSource*,uint64_t);
bool marvel_product_enemy_grabber_state_grab_tick_prefix(MarvelProductEnemyGrabberSource*,uint64_t,MarvelEnemyGrabberTickResult*);
#endif
#endif
