#include "marvel_original_character_child_constructors.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
MarvelComponentStatus marvel_original_health_stat_ctor(const MarvelCharacterChildCtorOps*o,void*c,const MarvelHealthStatCtorCall*a){
 if(!o||!a||!a->health||!a->source_visit||!o->owns_health_ctor||!o->owns_health_ctor(c,a))return NS;
 return o->health_hp&&o->health_hp(c,a,1)&&o->health_max_hp&&o->health_max_hp(c,a,1)&&o->health_object_ctor&&o->health_object_ctor(c,a)?DONE:INC;
}
MarvelComponentStatus marvel_original_damage_taker_ctor(const MarvelCharacterChildCtorOps*o,void*c,const MarvelDamageTakerSetupCall*a){
 MarvelHealthStatCtorCall h={0};
 if(!o||!a||!a->taker||!a->source_visit||!o->owns_taker_ctor||!o->owns_taker_ctor(c,a))return NS;
 return o->reserve_health&&o->reserve_health(c,a,&h)&&h.health&&h.source_visit&&h.source_visit!=a->source_visit&&marvel_original_health_stat_ctor(o,c,&h)==DONE&&o->store_health&&o->store_health(c,a,h.health)&&o->taker_bool_field&&o->taker_bool_field(c,a,0x2b56,true)&&o->taker_bool_field(c,a,0x2b57,true)&&o->taker_bool_field(c,a,0x2b58,true)&&o->taker_object_ctor&&o->taker_object_ctor(c,a)?DONE:INC;
}
MarvelComponentStatus marvel_original_freezable_ctor(const MarvelCharacterChildCtorOps*o,void*c,const MarvelFreezableSetupCall*a){
 if(!o||!a||!a->freezable||!a->source_visit||!o->owns_freezable_ctor||!o->owns_freezable_ctor(c,a))return NS;
 return o->freezable_object_ctor&&o->freezable_object_ctor(c,a)?DONE:INC;
}
MarvelComponentStatus marvel_original_combat_service_ctor(const MarvelCharacterChildCtorOps*o,void*c,const MarvelCombatServiceCall*a,MarvelCombatServiceCtorMethod m){
 if(!o||!a||!a->service||!a->source_visit||(m!=MARVEL_PUSHBACK_CTOR&&m!=MARVEL_SHAKABLE_CTOR)||!o->owns_service_ctor||!o->owns_service_ctor(c,a,m))return NS;
 if(m==MARVEL_SHAKABLE_CTOR)return o->service_object_ctor&&o->service_object_ctor(c,a,m)?DONE:INC;
 return o->pushback_vector_zero&&o->pushback_vector_zero(c,a,0x2b6d)&&o->pushback_vector_zero(c,a,0x2b6e)&&o->pushback_vector_zero(c,a,0x2b71)&&o->pushback_speed_factor&&o->pushback_speed_factor(c,a,1.0f)&&o->service_object_ctor&&o->service_object_ctor(c,a,m)&&o->pushback_set_bool&&o->pushback_set_bool(c,a,20215,true)&&o->pushback_set_bool(c,a,20217,true)?DONE:INC;
}
MarvelComponentStatus marvel_original_shadow_renderer_ctor(const MarvelShadowCtorOps*o,void*c,const MarvelOriginalShadowCall*a){
 MarvelOriginalAnimationIDRef name;MarvelOriginalAnimationIDCall id={0};
 if(!o||!a||!a->shadow||!a->source_visit||!o->owns_ctor||!o->owns_ctor(c,a))return NS;
 return o->store_silhouette_scale_zero&&o->store_silhouette_scale_zero(c,a)&&o->store_visible&&o->store_visible(c,a,true)&&o->medium_literal&&o->medium_literal(c,a,&name)&&name&&o->reserve_blob_id&&o->reserve_blob_id(c,a,&id)&&id.id&&id.source_visit&&id.source_visit!=a->source_visit&&marvel_original_animation_id_ctor(o->id,&id,true,name)&&o->store_blob_id&&o->store_blob_id(c,a,id.id)&&o->object_ctor&&o->object_ctor(c,a)?DONE:INC;
}
#undef NS
#undef INC
#undef DONE
