#include "marvel_original_character_shadow_lifecycle.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
static bool owns(const MarvelShadowLifecycleOps*o,void*c,const MarvelOriginalShadowCall*a,MarvelShadowMethod m){return o&&a&&a->shadow&&a->source_visit&&o->owns_body&&o->owns_body(c,a,m);}
MarvelComponentStatus marvel_original_shadow_set_type(const MarvelShadowLifecycleOps*o,void*c,const MarvelOriginalShadowCall*a,int32_t v){if(!owns(o,c,a,MARVEL_SHADOW_SET_TYPE))return NS;return o->store_type&&o->store_type(c,a,v)?DONE:INC;}
MarvelComponentStatus marvel_original_shadow_set_source(const MarvelShadowLifecycleOps*o,void*c,const MarvelOriginalShadowCall*a,MarvelOriginalAnimatorRef r){if(!owns(o,c,a,MARVEL_SHADOW_SET_SOURCE))return NS;return o->store_source&&o->store_source(c,a,r)?DONE:INC;}
MarvelComponentStatus marvel_original_shadow_get_visible(const MarvelShadowLifecycleOps*o,void*c,const MarvelOriginalShadowCall*a,bool*out){bool b;if(!out||!owns(o,c,a,MARVEL_SHADOW_GET_VISIBLE))return NS;if(!o->visible_field||!o->visible_field(c,a,&b))return INC;*out=b;return DONE;}
MarvelComponentStatus marvel_original_shadow_set_visible(const MarvelShadowLifecycleOps*o,void*c,const MarvelOriginalShadowCall*a,bool b){if(!owns(o,c,a,MARVEL_SHADOW_SET_VISIBLE))return NS;return o->store_visible&&o->store_visible(c,a,b)?DONE:INC;}
MarvelComponentStatus marvel_original_shadow_lifecycle(const MarvelShadowLifecycleOps*o,void*c,const MarvelOriginalShadowCall*a,MarvelShadowMethod m){
 MarvelOriginalShadowCall child={0};MarvelOriginalAnimatorCall anim={0};MarvelOriginalAnimatorRef r;
 if((m!=MARVEL_SHADOW_INIT&&m!=MARVEL_SHADOW_RESET&&m!=MARVEL_SHADOW_UNINIT)||!owns(o,c,a,m))return NS;
 switch(m){
 case MARVEL_SHADOW_INIT:
  return o->setup_type_visit&&o->setup_type_visit(c,a,&child)&&child.shadow==a->shadow&&child.source_visit&&child.source_visit!=a->source_visit&&owns(o,c,&child,MARVEL_SHADOW_SETUP_TYPE)&&o->setup_shadow_type_2382&&o->setup_shadow_type_2382(c,&child)?DONE:INC;
 case MARVEL_SHADOW_RESET:
  return o->store_animation_state&&o->store_animation_state(c,a,0)&&o->set_override_animation_id_null&&o->set_override_animation_id_null(c,a)&&o->set_force_shadow_from_pit&&o->set_force_shadow_from_pit(c,a,false)?DONE:INC;
 case MARVEL_SHADOW_UNINIT:
  if(!o->blob_animator_field||!o->blob_animator_field(c,a,&r))return INC;
  if(!r)return DONE;
  if(!o->blob_animator_field(c,a,&r)||!r||!o->blob_animator_uninit_visit||!o->blob_animator_uninit_visit(c,a,r,&anim)||anim.animator!=r||!anim.source_visit||anim.source_visit==a->source_visit||!o->animator||!marvel_original_animator_uninit(o->animator,&anim))return INC;
  return o->store_blob_animator&&o->store_blob_animator(c,a,0)?DONE:INC;
 default:return NS;
 }
}
static bool field(const MarvelCharacterShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,bool equipment,MarvelOriginalAnimatorRef*r){return o->shadow_field&&o->shadow_field(c,a,equipment,r);}
static bool visit(const MarvelCharacterShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,MarvelShadowMethod m,MarvelOriginalShadowCall*v){*v=(MarvelOriginalShadowCall){0};return o->shadow&&r&&o->shadow_visit&&o->shadow_visit(c,a,r,m,v)&&v->shadow==r&&v->source_visit&&v->source_visit!=a->source_visit;}
static bool typed(const MarvelCharacterShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,bool equipment){MarvelOriginalAnimatorRef r;int32_t type;MarvelOriginalShadowCall v={0};return field(o,c,a,equipment,&r)&&o->shadow_type&&o->shadow_type(c,a,&type)&&visit(o,c,a,r,MARVEL_SHADOW_SET_TYPE,&v)&&marvel_original_shadow_set_type(o->shadow,c,&v,type)==DONE;}
static bool lifecycle(const MarvelCharacterShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,MarvelShadowMethod m){MarvelOriginalShadowCall v={0};return visit(o,c,a,r,m,&v)&&marvel_original_shadow_lifecycle(o->shadow,c,&v,m)==DONE;}
static bool set_visible(const MarvelCharacterShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,bool b){MarvelOriginalShadowCall v={0};return visit(o,c,a,r,MARVEL_SHADOW_SET_VISIBLE,&v)&&marvel_original_shadow_set_visible(o->shadow,c,&v,b)==DONE;}
static bool init_shadow(const MarvelCharacterShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,bool equipment){
 MarvelOriginalAnimatorRef r,source,component;MarvelOriginalShadowCall v={0};MarvelOriginalComponentCall overlay={0};
 if(!field(o,c,a,equipment,&r))return false;
 if(equipment){if(!o->equipment_overlay_field||!o->equipment_overlay_field(c,a,&component)||!component||!o->equipment_animator_visit||!o->equipment_animator_visit(c,a,component,&overlay)||overlay.component!=component||!overlay.source_visit||overlay.source_visit==a->source_visit||!o->equipment_animator||!o->equipment_animator(c,&overlay,&source))return false;}
 else if(!o->character_animator||!o->character_animator(c,a,&source))return false;
 return visit(o,c,a,r,MARVEL_SHADOW_SET_SOURCE,&v)&&marvel_original_shadow_set_source(o->shadow,c,&v,source)==DONE&&typed(o,c,a,equipment)&&field(o,c,a,equipment,&r)&&lifecycle(o,c,a,r,MARVEL_SHADOW_INIT);
}
MarvelComponentStatus marvel_original_character_shadow_lifecycle(const MarvelCharacterShadowOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterShadowPhase m){
 unsigned entry,exit;MarvelOriginalAnimatorRef r,source;MarvelOriginalShadowCall v={0};bool b;
 switch(m){case MARVEL_CHARACTER_SHADOW_INIT:entry=0x314;exit=0x383;break;case MARVEL_CHARACTER_SHADOW_RESET:entry=0xab;exit=0x119;break;case MARVEL_CHARACTER_SHADOW_UNINIT:entry=0x4e;exit=0x6a;break;default:return NS;}
 if(!o||!a||!a->object||!a->source_visit||!o->owns_phase||!o->owns_phase(c,a,m,entry,exit))return NS;
 if(m==MARVEL_CHARACTER_SHADOW_INIT){
  if(!init_shadow(o,c,a,false)||!o->equipment_overlay_field||!o->equipment_overlay_field(c,a,&r))return INC;
  if(!r)return DONE;
  if(!field(o,c,a,true,&r))return INC;
  return !r||init_shadow(o,c,a,true)?DONE:INC;
 }
 if(m==MARVEL_CHARACTER_SHADOW_UNINIT){
  if(!field(o,c,a,false,&r)||!lifecycle(o,c,a,r,MARVEL_SHADOW_UNINIT)||!field(o,c,a,true,&r))return INC;
  return !r||lifecycle(o,c,a,r,MARVEL_SHADOW_UNINIT)?DONE:INC;
 }
 if(!typed(o,c,a,false)||!field(o,c,a,false,&r)||!lifecycle(o,c,a,r,MARVEL_SHADOW_RESET)||!field(o,c,a,false,&r)||!o->has_shadow||!o->has_shadow(c,a,&b)||!set_visible(o,c,a,r,b)||!o->set_shadow_hidden_spawn_toggled||!o->set_shadow_hidden_spawn_toggled(c,a,false)||!field(o,c,a,true,&r))return INC;
 if(!r)return DONE;
 if(!typed(o,c,a,true)||!field(o,c,a,true,&r)||!lifecycle(o,c,a,r,MARVEL_SHADOW_RESET)||!field(o,c,a,true,&r)||!field(o,c,a,false,&source)||!visit(o,c,a,source,MARVEL_SHADOW_GET_VISIBLE,&v)||marvel_original_shadow_get_visible(o->shadow,c,&v,&b)!=DONE||!set_visible(o,c,a,r,b))return INC;
 return DONE;
}
#undef NS
#undef INC
#undef DONE
