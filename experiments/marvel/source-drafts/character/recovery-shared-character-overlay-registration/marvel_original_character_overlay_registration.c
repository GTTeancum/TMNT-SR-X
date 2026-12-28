#include "marvel_original_character_overlay_registration.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
static bool own(const MarvelCharacterOverlayRegistrationOps*o,void*c,const MarvelOriginalComponentCall*a,unsigned m){return o&&a&&a->component&&a->source_visit&&o->owns_component_method&&o->owns_component_method(c,a,m);}
MarvelComponentStatus marvel_original_component_set_name(const MarvelCharacterOverlayRegistrationOps*o,void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef name){
 if(!own(o,c,a,1185))return NS;
 return o->store_name&&o->store_name(c,a,name)?DONE:INC;
}
MarvelComponentStatus marvel_original_overlay_set_animation_path(const MarvelCharacterOverlayRegistrationOps*o,void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef path){
 MarvelOriginalAnimatorRef animator;MarvelOriginalAnimatorCall visit={0};
 if(!own(o,c,a,1224))return NS;
 if(!o->overlay_animator||!o->overlay_animator(c,a,&animator)||!animator||!o->animator_path_visit||!o->animator_path_visit(c,a,animator,&visit)||visit.animator!=animator||!visit.source_visit||visit.source_visit==a->source_visit)return INC;
 return o->set_animator_path_16842&&o->set_animator_path_16842(c,&visit,path)?DONE:INC;
}
static bool child(const MarvelCharacterOverlayRegistrationOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalComponentCall*v){
 *v=(MarvelOriginalComponentCall){0};return r&&o->component_visit&&o->component_visit(c,a,r,m,v)&&v->component==r&&v->source_visit&&v->source_visit!=a->source_visit;
}
static bool register_component(const MarvelCharacterOverlayRegistrationOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelComponentMethod m,MarvelOriginalAnimatorRef r){
 MarvelOriginalAnimatedObjectCall v={0};return o->component&&o->registration_visit&&o->registration_visit(c,a,m,r,&v)&&v.object==a->object&&v.source_visit&&v.source_visit!=a->source_visit&&marvel_original_character_component_lifecycle(o->component,c,&v,m,r)==DONE;
}
MarvelComponentStatus marvel_original_character_overlay_registration(const MarvelCharacterOverlayRegistrationOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterOverlayPhase m){
 MarvelOriginalAnimatorRef r,name,anim,path;MarvelOriginalComponentCall v={0};bool has;
 if(!o||!a||!a->object||!a->source_visit||(m!=MARVEL_CHAR_OVERLAY_INIT&&m!=MARVEL_CHAR_OVERLAY_UNINIT)||!o->owns_phase||!o->owns_phase(c,a,m))return NS;
 if(m==MARVEL_CHAR_OVERLAY_INIT){
  if(!o->has_overlay_virtual||!o->has_overlay_virtual(c,a,&has))return INC;
  if(!has)return DONE;
  if(!o->new_overlay_1271||!o->new_overlay_1271(c,a,&r)||!r||!o->overlay_literal||!o->overlay_literal(c,a,&name)||!name||!child(o,c,a,r,1185,&v)||marvel_original_component_set_name(o,c,&v,name)!=DONE)return INC;
  if(!o->character_animator||!o->character_animator(c,a,&anim)||!anim||!o->character_animator_path||!o->character_animator_path(c,a,anim,&path)||!child(o,c,a,r,1224,&v)||marvel_original_overlay_set_animation_path(o,c,&v,path)!=DONE)return INC;
  if(!o->store_overlay_field||!o->store_overlay_field(c,a,r)||!o->overlay_field||!o->overlay_field(c,a,&r))return INC;
  return register_component(o,c,a,MARVEL_CHARACTER_ADD_COMPONENT,r)?DONE:INC;
 }
 if(!o->overlay_field||!o->overlay_field(c,a,&r))return INC;
 if(!r)return DONE;
 if(!o->overlay_field(c,a,&r)||!register_component(o,c,a,MARVEL_CHARACTER_REMOVE_COMPONENT,r))return INC;
 return o->store_overlay_field&&o->store_overlay_field(c,a,0)?DONE:INC;
}
#undef NS
#undef INC
#undef DONE
