#include "marvel_grab_detection_damage_info.h"
#include <limits.h>
#include <math.h>
#include <string.h>
#define KEY(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
bool marvel_original_damage_counter_init(MarvelOriginalDamageCounter*c,uint64_t generation){
 if(!c||c->initialized||!generation)return false;
 /* Original DamageInfo..cctor #18754 sets global static _nextAttackID=1. */
 *c=(MarvelOriginalDamageCounter){generation,1,true};return true;
}
bool marvel_original_damage_counter_next(MarvelOriginalDamageCounter*c,uint64_t generation,int32_t*out){
 if(!c||!c->initialized||c->process_generation!=generation||!out||c->next_attack_id<1||c->next_attack_id>=INT_MAX-1)return false;
 /* Original #18747 postfix increment, wrap after increment == INT_MAX-1. */
 *out=c->next_attack_id;if(++c->next_attack_id==INT_MAX-1)c->next_attack_id=1;return true;
}
static const MarvelCookedDamageType*damage_type(const MarvelNativeAttackOwner*o,MarvelCookedBytes key){
 const MarvelCookedDamageType*d=NULL;
 if(!key.size)return NULL;
 /* Original DamageTypeID.GetDamageType #1098 walks all and keeps last
  * matching exact name while indexed id is unresolved. */
 for(size_t i=0;i<o->damage_count;i++)if(eq(o->damages[i].name,key))d=o->damages+i;
 return d;
}
static bool source(const MarvelNativeAttackOwner*o,size_t ordinal,const AttackStats*row,MarvelStage01BodyNamedAttack*out){
 if(!o||!row||!marvel_native_attack_owner_still_live(o))return false;
 size_t current;const AttackStats*native;
 if(!marvel_native_attack_owner_peek_named(o,KEY("PlayerGrabDetection"),&current,&native)||
    current!=ordinal||native!=row)return false;
 return marvel_stage01_body_named_attack_verify(&o->catalog,&o->lineage,MARVEL_BODY_RES_GRAB_DETECTION_ATTACK,KEY("PlayerGrabDetection"),ordinal,row,out)&&out->present&&out->source;
}
bool marvel_grab_detection_damage_generate(MarvelGrabDetectionDamageInfo*out,const MarvelNativeAttackOwner*o,size_t ordinal,const AttackStats*row,const SceneObject*player,MarvelOriginalDamageCounter*c,uint64_t process){
 if(!out||!player||player->kind!=OBJ_PLAYER||!player->initialized||!c||!process)return false;
 MarvelStage01BodyNamedAttack n;if(!source(o,ordinal,row,&n))return false;
 const MarvelCookedAttackRow*r=&n.source->row;
 /* Exact reached actual plain source PlayerGrabDetection; fail rather
  * than guess another source class, bonus or knockdown branch. Original
  * ApplyBonusDamage #3732 exits if damage <=0; damage_player optional only
  * allocated if >0; original GetknockdownType empty returns null. */
 if(r->kind!=MARVEL_ATTACK_PLAIN||r->damage!=0||r->damage_player!=0||!r->grab_detection||r->multi_hit_infinite||r->knockdown_type.size)return false;
 const MarvelCookedDamageType*d=damage_type(o,r->damage_type);
 if(!d||d->does_knockdown||!isfinite(d->hurt_duration)||!isfinite(d->freeze_duration))return false;
 MarvelGrabDetectionDamageInfo v={.source_owner=o,.source_attack=n.source,.native_attack=row,.damage_type=d,.actual_player=player,
 .source_generation=o->source_generation,.process_generation=process,.emitted_ordinal=ordinal,.owner_properties=1,
 .damage_properties=r->damage_properties,.reaction=r->reaction,.multi_hit_count=r->multi_hit_count,
 .damage=r->damage,.multi_hit_delay=r->multi_hit_delay,.depth={r->depth[0],r->depth[1]},.hurt_seconds=d->hurt_duration,
 .freeze_seconds=d->freeze_duration,.pushback=d->pushback,.multi_hit_boss_only=r->multi_hit_boss_only,
 .can_inflict_slowed=d->can_inflict_slowed,.can_inflict_sonic_stagger=(d->elemental&8)!=0,.can_inflict_cosmic_hold=d->can_inflict_cosmic_hold,
 .shield_breaker=d->is_shield_breaker,.is_knockdown=d->does_knockdown,.can_be_blocked=d->can_be_blocked,
 .can_be_parried=d->can_be_parried,.grab_detection=r->grab_detection};
 /* Source ctor actual Player branch OwnerProperties=1, empty retained
  * blocked/parried/dodged lists; source Setup sets false WasHeroSwap/Hide.
  * Actual unique global source AttackID consumed once at this reached ctor. */
 if(!marvel_original_damage_counter_next(c,process,&v.attack_id))return false;
 v.initialized=true;*out=v;return true;
}
bool marvel_grab_detection_damage_still_live(const MarvelGrabDetectionDamageInfo*v){
 MarvelStage01BodyNamedAttack n;
 return v&&v->initialized&&v->actual_player&&v->actual_player->kind==OBJ_PLAYER&&v->source_owner&&
    v->source_owner->source_generation==v->source_generation&&source(v->source_owner,v->emitted_ordinal,v->native_attack,&n)&&
    n.source==v->source_attack&&damage_type(v->source_owner,n.source->row.damage_type)==v->damage_type&&v->attack_id>0&&v->process_generation;
}
