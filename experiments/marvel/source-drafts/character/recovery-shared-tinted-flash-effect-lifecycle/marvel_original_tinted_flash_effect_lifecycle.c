#include "marvel_original_tinted_flash_effect_lifecycle.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
static bool owns(const MarvelTintedFlashEffectOps*o,void*c,const MarvelOriginalTintedFlashCall*a,MarvelTintedFlashEffectMethod m){return o&&a&&a->fx&&a->source_visit&&(a->kind==MARVEL_TINTED_FLASH_INDEXED||a->kind==MARVEL_TINTED_FLASH_STANDARD)&&o->owns_body&&o->owns_body(c,a,m);}
static bool child(const MarvelTintedFlashEffectOps*o,void*c,const MarvelOriginalTintedFlashCall*a,MarvelTintedFlashEffectMethod m,MarvelOriginalTintedFlashCall*v){*v=(MarvelOriginalTintedFlashCall){0};return o->generic_visit&&o->generic_visit(c,a,m,v)&&v->fx==a->fx&&v->kind==a->kind&&v->source_visit&&v->source_visit!=a->source_visit;}
static bool editor(const MarvelTintedFlashEffectOps*o,void*c,const MarvelOriginalTintedFlashCall*a,bool*b){MarvelOriginalAnimatorRef r;return o->context_singleton&&o->context_singleton(c,a,&r)&&r&&o->editor_mode&&o->editor_mode(c,a,r,b);}
MarvelComponentStatus marvel_original_tinted_flash_generic_ctor(const MarvelTintedFlashEffectOps*o,void*c,const MarvelOriginalTintedFlashCall*a,MarvelOriginalAnimatorRef shader){bool ignored;if(!owns(o,c,a,MARVEL_TINTED_FLASH_GENERIC_CTOR))return NS;return o->object_ctor&&o->object_ctor(c,a)&&editor(o,c,a,&ignored)&&o->store_shader&&o->store_shader(c,a,shader)?DONE:INC;}
MarvelComponentStatus marvel_original_tinted_flash_effect_ctor(const MarvelTintedFlashEffectOps*o,void*c,const MarvelOriginalTintedFlashCall*a,MarvelOriginalAnimatorRef shader){
 MarvelOriginalTintedFlashCall v={0};if(!a||!owns(o,c,a,a->kind==MARVEL_TINTED_FLASH_INDEXED?MARVEL_TINTED_FLASH_INDEXED_CTOR:MARVEL_TINTED_FLASH_STANDARD_CTOR))return NS;
 return child(o,c,a,MARVEL_TINTED_FLASH_GENERIC_CTOR,&v)&&marvel_original_tinted_flash_generic_ctor(o,c,&v,shader)==DONE?DONE:INC;
}
MarvelComponentStatus marvel_original_tinted_flash_effect_lifecycle(const MarvelTintedFlashEffectOps*o,void*c,const MarvelOriginalTintedFlashCall*a,MarvelTintedFlashEffectMethod m){
 MarvelOriginalTintedFlashCall v={0};MarvelOriginalAnimatorRef shader,data;bool is_editor;
 if((m!=MARVEL_TINTED_FLASH_EFFECT_INIT&&m!=MARVEL_TINTED_FLASH_EFFECT_UNINIT&&m!=MARVEL_TINTED_FLASH_EFFECT_RESET&&m!=MARVEL_TINTED_FLASH_EFFECT_STOP)||!owns(o,c,a,m))return NS;
 switch(m){
 case MARVEL_TINTED_FLASH_EFFECT_INIT:
  if(!editor(o,c,a,&is_editor))return INC;
  if(is_editor)return DONE;
  return o->shader_field&&o->shader_field(c,a,&shader)&&o->create_shader_data&&o->create_shader_data(c,a,shader,&data)&&o->store_typed_shader_data&&o->store_typed_shader_data(c,a,data)?DONE:INC;
 case MARVEL_TINTED_FLASH_EFFECT_UNINIT:return o->initobj_shader&&o->initobj_shader(c,a)&&o->initobj_shader_data&&o->initobj_shader_data(c,a)?DONE:INC;
 case MARVEL_TINTED_FLASH_EFFECT_RESET:return child(o,c,a,MARVEL_TINTED_FLASH_EFFECT_STOP,&v)&&marvel_original_tinted_flash_effect_lifecycle(o,c,&v,MARVEL_TINTED_FLASH_EFFECT_STOP)==DONE?DONE:INC;
 case MARVEL_TINTED_FLASH_EFFECT_STOP:return o->set_interruptible&&o->set_interruptible(c,a,true)&&o->store_active&&o->store_active(c,a,false)&&o->store_animation&&o->store_animation(c,a,0)&&o->initobj_nullable_color&&o->initobj_nullable_color(c,a)&&o->store_timer&&o->store_timer(c,a,0.0f)?DONE:INC;
 default:return NS;
 }
}
#undef NS
#undef INC
#undef DONE
