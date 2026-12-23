#ifndef MARVEL_GRAB_DETECTION_DAMAGE_INFO_H
#define MARVEL_GRAB_DETECTION_DAMAGE_INFO_H
#include "marvel_native_attack_owner.h"
#include "scene.h"
#include "marvel_stage01_body_named_attack_lease.h"
/* Actual process-global original DamageInfo._nextAttackID; one source
 * owner per process, never per Scene or per Player. */
typedef struct MarvelOriginalDamageCounter {
 uint64_t process_generation;
 int32_t next_attack_id;
 bool initialized;
} MarvelOriginalDamageCounter;
bool marvel_original_damage_counter_init(MarvelOriginalDamageCounter*,uint64_t actual_process_generation);
bool marvel_original_damage_counter_next(MarvelOriginalDamageCounter*,uint64_t actual_process_generation,int32_t*);
typedef struct MarvelGrabDetectionDamageInfo {
 const MarvelNativeAttackOwner *source_owner;
 const MarvelCookedAttackOccurrence *source_attack;
 const AttackStats *native_attack;
 const MarvelCookedDamageType *damage_type;
 const MarvelCookedKnockdownType *knockdown_type;
 const SceneObject *actual_player;
 uint64_t source_generation,process_generation;
 size_t emitted_ordinal;
 int32_t attack_id,owner_properties,damage_properties,reaction,multi_hit_count;
 float damage,damage_player,multi_hit_delay,depth[2],hurt_seconds,freeze_seconds;
 MarvelCookedImpulse pushback;
 size_t blocked_count,parried_count,dodged_count;
 bool damage_player_present,can_initiate_grab,multi_hit_boss_only,can_inflict_slowed,can_inflict_sonic_stagger,can_inflict_cosmic_hold;
 bool shield_breaker,is_knockdown,can_be_blocked,can_be_parried,was_hero_swap_attack,grab_detection,hide_value,initialized;
} MarvelGrabDetectionDamageInfo;
/* Called ONLY at actual original Player.Reset after the real named getter
 * returned exact current native row (and performed original Init). No
 * stock DamageInfo/combat evaluator. Exact reached plain zero-damage case. */
bool marvel_grab_detection_damage_generate(MarvelGrabDetectionDamageInfo*,const MarvelNativeAttackOwner*,size_t actual_emitted_ordinal,const AttackStats*,const SceneObject*actual_player,MarvelOriginalDamageCounter*,uint64_t process_generation);
bool marvel_grab_detection_damage_still_live(const MarvelGrabDetectionDamageInfo*);
#endif
