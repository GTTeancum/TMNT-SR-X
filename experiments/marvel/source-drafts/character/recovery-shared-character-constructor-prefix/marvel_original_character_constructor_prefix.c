#include "marvel_original_character_constructor_prefix.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
typedef struct Seen {MarvelOriginalAnimatorRef refs[12];uint64_t visits[8];unsigned nr,nv;} Seen;
static bool unique_ref(Seen*s,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r){unsigned i;if(!r||r==a->object||s->nr>=12)return false;for(i=0;i<s->nr;++i)if(s->refs[i]==r)return false;s->refs[s->nr++]=r;return true;}
static bool unique_visit(Seen*s,const MarvelOriginalAnimatedObjectCall*a,uint64_t v){unsigned i;if(!v||v==a->source_visit||s->nv>=8)return false;for(i=0;i<s->nv;++i)if(s->visits[i]==v)return false;s->visits[s->nv++]=v;return true;}
static bool service(const MarvelCharacterConstructorPrefixOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,Seen*s,MarvelCombatServiceCtorMethod m,MarvelCharacterCtorField field){
 MarvelCombatServiceCall v={0};return o->reserve_service&&o->reserve_service(c,a,m,&v)&&unique_ref(s,a,v.service)&&unique_visit(s,a,v.source_visit)&&marvel_original_combat_service_ctor(o->child,c,&v,m)==DONE&&o->store_ref_field&&o->store_ref_field(c,a,field,v.service);
}
static bool array(const MarvelCharacterConstructorPrefixOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,Seen*s,MarvelCharacterCtorField field){MarvelOriginalAnimatorRef r;return o->new_array&&o->new_array(c,a,field,2,&r)&&unique_ref(s,a,r)&&o->store_ref_field&&o->store_ref_field(c,a,field,r);}
static bool anim_id(const MarvelCharacterConstructorPrefixOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,Seen*s,MarvelCharacterCtorField field){MarvelOriginalAnimationIDCall id={0};return o->reserve_animation_id&&o->reserve_animation_id(c,a,field,&id)&&unique_ref(s,a,id.id)&&unique_visit(s,a,id.source_visit)&&marvel_original_animation_id_ctor(o->id,&id,false,0)&&o->store_ref_field&&o->store_ref_field(c,a,field,id.id);}
static bool collection(const MarvelCharacterConstructorPrefixOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,Seen*s,MarvelCharacterCtorField field){MarvelOriginalAnimatorRef r;return o->new_collection&&o->new_collection(c,a,field,&r)&&unique_ref(s,a,r)&&o->store_ref_field&&o->store_ref_field(c,a,field,r);}
MarvelComponentStatus marvel_original_character_constructor_prefix(const MarvelCharacterConstructorPrefixOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 Seen s={0};MarvelDamageTakerSetupCall d={0};MarvelFreezableSetupCall f={0};MarvelOriginalShadowCall shadow={0};MarvelOriginalAnimatorRef empty;
 if(!o||!a||!a->object||!a->source_visit||!o->owns_prefix||!o->owns_prefix(c,a,0,0xd7))return NS;
 if(!o->reserve_taker||!o->reserve_taker(c,a,&d)||!d.taker||!unique_visit(&s,a,d.source_visit)||marvel_original_damage_taker_ctor(o->child,c,&d)!=DONE||!o->store_taker||!o->store_taker(c,a,d.taker))return INC;
 if(!service(o,c,a,&s,MARVEL_PUSHBACK_CTOR,MARVEL_CHAR_CTOR_PUSHBACK))return INC;
 if(!o->reserve_freezable||!o->reserve_freezable(c,a,&f)||!f.freezable||!unique_visit(&s,a,f.source_visit)||marvel_original_freezable_ctor(o->child,c,&f)!=DONE||!o->store_freezable||!o->store_freezable(c,a,f.freezable))return INC;
 if(!service(o,c,a,&s,MARVEL_SHAKABLE_CTOR,MARVEL_CHAR_CTOR_SHAKABLE)||!array(o,c,a,&s,MARVEL_CHAR_CTOR_HOMING_TARGET)||!array(o,c,a,&s,MARVEL_CHAR_CTOR_HOMING_SPEED_X)||!array(o,c,a,&s,MARVEL_CHAR_CTOR_HOMING_SPEED_Y)||!array(o,c,a,&s,MARVEL_CHAR_CTOR_HOMING_TIMER))return INC;
 if(!o->empty_literal||!o->empty_literal(c,a,&empty)||!empty||!o->store_ref_field||!o->store_ref_field(c,a,MARVEL_CHAR_CTOR_EQUIPMENT_SET,empty)||!o->store_bool_field||!o->store_bool_field(c,a,MARVEL_CHAR_CTOR_HAS_SHADOW,true)||!o->store_bool_field(c,a,MARVEL_CHAR_CTOR_PREVIOUSLY_GROUND,true)||!o->store_int_field||!o->store_int_field(c,a,MARVEL_CHAR_CTOR_PALETTE,1)||!o->store_vector2_zero||!o->store_vector2_zero(c,a,MARVEL_CHAR_CTOR_KNOCKDOWN_DIRECTION)||!o->store_bool_field(c,a,MARVEL_CHAR_CTOR_FOLLOW_GRAB,true))return INC;
 if(!anim_id(o,c,a,&s,MARVEL_CHAR_CTOR_ATTACK_ANIM)||!anim_id(o,c,a,&s,MARVEL_CHAR_CTOR_ATTACK_LOOP)||!anim_id(o,c,a,&s,MARVEL_CHAR_CTOR_ATTACK_RECOVERY))return INC;
 if(!o->reserve_shadow||!o->reserve_shadow(c,a,&shadow)||!unique_ref(&s,a,shadow.shadow)||!unique_visit(&s,a,shadow.source_visit)||!o->shadow||o->shadow->id!=o->id||marvel_original_shadow_renderer_ctor(o->shadow,c,&shadow)!=DONE||!o->store_ref_field||!o->store_ref_field(c,a,MARVEL_CHAR_CTOR_SHADOW,shadow.shadow)||!o->store_bool_field(c,a,MARVEL_CHAR_CTOR_PROCESS_KILL,true))return INC;
 return collection(o,c,a,&s,MARVEL_CHAR_CTOR_DELAYED_MESSAGES)&&collection(o,c,a,&s,MARVEL_CHAR_CTOR_COMPONENTS)?DONE:INC;
}
#undef NS
#undef INC
#undef DONE
