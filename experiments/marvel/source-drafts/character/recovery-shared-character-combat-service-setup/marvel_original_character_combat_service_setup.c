#include "marvel_original_character_combat_service_setup.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
MarvelComponentStatus marvel_original_damage_taker_setup(const MarvelCombatServiceSetupOps*o,void*c,const MarvelDamageTakerSetupCall*a,MarvelOriginalAnimatorRef owner){
 if(!o||!a||!a->taker||!a->source_visit||!o->owns_taker_setup||!o->owns_taker_setup(c,a))return NS;
 return o->taker_store_owner&&o->taker_store_owner(c,a,owner)?DONE:INC;
}
MarvelComponentStatus marvel_original_freezable_setup(const MarvelCombatServiceSetupOps*o,void*c,const MarvelFreezableSetupCall*a,MarvelOriginalAnimatorRef owner,MarvelOriginalAnimatorRef body){
 if(!o||!a||!a->freezable||!a->source_visit||!o->owns_freezable_setup||!o->owns_freezable_setup(c,a))return NS;
 return o->freezable_store_owner&&o->freezable_store_owner(c,a,owner)&&o->freezable_store_body&&o->freezable_store_body(c,a,body)?DONE:INC;
}
static bool owns(const MarvelCombatServiceSetupOps*o,void*c,const MarvelCombatServiceCall*a,MarvelCombatServiceMethod m){return o&&a&&a->service&&a->source_visit&&o->owns_service_setup&&o->owns_service_setup(c,a,m);}
MarvelComponentStatus marvel_original_pushback_setup(const MarvelCombatServiceSetupOps*o,void*c,const MarvelCombatServiceCall*a,MarvelOriginalAnimatorRef owner,float factor){
 if(!owns(o,c,a,MARVEL_PUSHBACK_SETUP))return NS;
 return o->service_store_owner&&o->service_store_owner(c,a,MARVEL_PUSHBACK_SETUP,owner)&&o->pushback_store_speed_factor&&o->pushback_store_speed_factor(c,a,factor)?DONE:INC;
}
MarvelComponentStatus marvel_original_shakable_setup(const MarvelCombatServiceSetupOps*o,void*c,const MarvelCombatServiceCall*a,MarvelOriginalAnimatorRef owner){
 if(!owns(o,c,a,MARVEL_SHAKABLE_SETUP))return NS;
 return o->service_store_owner&&o->service_store_owner(c,a,MARVEL_SHAKABLE_SETUP,owner)?DONE:INC;
}
static bool service_visit(const MarvelCharacterCombatServiceSetupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,MarvelCombatServiceMethod m,MarvelCombatServiceCall*v){*v=(MarvelCombatServiceCall){0};return o->service&&r&&o->service_visit&&o->service_visit(c,a,r,m,v)&&v->service==r&&v->source_visit&&v->source_visit!=a->source_visit;}
MarvelComponentStatus marvel_original_character_setup_pushback(const MarvelCharacterCombatServiceSetupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 MarvelOriginalAnimatorRef r;float factor;const float one=1.0f;MarvelCombatServiceCall v={0};
 if(!o||!a||!a->object||!a->source_visit||!o->owns_setup_pushback||!o->owns_setup_pushback(c,a))return NS;
 if(!o->pushback_field||!o->pushback_field(c,a,&r)||!o->pushback_speed_factor||!o->pushback_speed_factor(c,a,&factor)||!service_visit(o,c,a,r,MARVEL_PUSHBACK_SETUP,&v))return INC;
 return marvel_original_pushback_setup(o->service,c,&v,a->object,factor*one)==DONE?DONE:INC;
}
MarvelComponentStatus marvel_original_character_combat_service_setup(const MarvelCharacterCombatServiceSetupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 MarvelDamageStateTaker *taker=0;MarvelOriginalFreezable *freeze=0;MarvelDamageTakerSetupCall d={0};MarvelFreezableSetupCall f={0};MarvelOriginalAnimatedObjectCall push={0};MarvelCombatServiceCall v={0};MarvelOriginalAnimatorRef body,r;
 if(!o||!a||!a->object||!a->source_visit||!o->owns_init_phase||!o->owns_init_phase(c,a,0x2e4,0x314))return NS;
 if(!o->service||!o->taker_field||!o->taker_field(c,a,&taker)||!taker||!o->taker_visit||!o->taker_visit(c,a,taker,&d)||d.taker!=taker||!d.source_visit||d.source_visit==a->source_visit||marvel_original_damage_taker_setup(o->service,c,&d,a->object)!=DONE)return INC;
 if(!o->freezable_field||!o->freezable_field(c,a,&freeze)||!o->actor2d||!o->actor2d->body_component||!o->actor2d->body_component(o->actor2d->ctx,a,&body)||!freeze||!o->freezable_visit||!o->freezable_visit(c,a,freeze,&f)||f.freezable!=freeze||!f.source_visit||f.source_visit==a->source_visit||marvel_original_freezable_setup(o->service,c,&f,a->object,body)!=DONE)return INC;
 if(!o->setup_pushback_visit||!o->setup_pushback_visit(c,a,&push)||push.object!=a->object||!push.source_visit||push.source_visit==a->source_visit||marvel_original_character_setup_pushback(o,c,&push)!=DONE)return INC;
 if(!o->shakable_field||!o->shakable_field(c,a,&r)||!service_visit(o,c,a,r,MARVEL_SHAKABLE_SETUP,&v)||marvel_original_shakable_setup(o->service,c,&v,a->object)!=DONE)return INC;
 return DONE;
}
#undef NS
#undef INC
#undef DONE
