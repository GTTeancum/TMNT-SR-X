#include "marvel_original_character_flash_init.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
typedef struct PulseMethods {unsigned custom,color,fade_in,fade_out,steps;MarvelCharacterPulseField field;} PulseMethods;
static bool data(const MarvelCharacterFlashInitOps*o,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorCall*v,MarvelOriginalAnimatorRef*r){
 const MarvelOriginalAnimatedObjectInitOps*i=o->animated;
 if(!i||!i->animator_init||!i->animator_init->lifecycle||!i->animator_init->lifecycle->setter||!i->animator_init->lifecycle->setter->play)return false;
 const MarvelOriginalAnimatorQueryOps*q=i->animator_init->lifecycle->setter->play->query;
 MarvelOriginalAnimatorRef animator;*v=(MarvelOriginalAnimatorCall){0};
 return i->animator&&i->animator(i->ctx,a,&animator)&&animator&&i->animator_visit&&i->animator_visit(i->ctx,a,animator,16815,v)&&v->animator==animator&&v->source_visit&&v->source_visit!=a->source_visit&&marvel_original_animator_get_animation_data(q,v,r);
}
static bool select_flash(const MarvelCharacterFlashInitOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 MarvelOriginalAnimatorCall v={0};MarvelOriginalAnimationMetadataCall child={0};MarvelOriginalAnimatorRef r,manager,shader,fx;bool indexed=false;
 if(!data(o,a,&v,&r))return false;
 if(r){
  if(!data(o,a,&v,&r)||!r||!o->data_has_indexed_visit||!o->data_has_indexed_visit(c,&v,r,&child)||child.object!=r||!child.source_visit||child.source_visit==v.source_visit||child.source_visit==a->source_visit||!marvel_original_animator_data_has_indexed_shader(o->indexed,c,&child,&indexed))return false;
 }
 return o->game_context_singleton&&o->game_context_singleton(c,a,&manager)&&manager&&o->shader_getter&&o->shader_getter(c,a,manager,indexed?139:138,&shader)&&o->construct_flash&&o->construct_flash(c,a,indexed?17903:17943,shader,&fx)&&fx&&o->store_tinted_flash_field&&o->store_tinted_flash_field(c,a,fx);
}
static bool settings(const MarvelCharacterFlashInitOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){return o->settings_singleton&&o->settings_singleton(c,a,r)&&*r;}
static bool pulse(const MarvelCharacterFlashInitOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,const PulseMethods*p){
 MarvelStatusVisualColor color,transparent;bool custom;MarvelOriginalAnimatorRef manager,fx;float fade_in,fade_out;int32_t steps;
 if(!o->custom_color||!o->custom_color(c,a,p->custom,&color)||!o->color_transparent||!o->color_transparent(c,a,&transparent)||!o->color_inequality||!o->color_inequality(c,a,color,transparent,&custom))return false;
 if(custom){if(!o->custom_color(c,a,p->custom,&color))return false;}
 else if(!settings(o,c,a,&manager)||!o->settings_color||!o->settings_color(c,a,manager,p->color,&color))return false;
 if(!settings(o,c,a,&manager)||!o->settings_duration||!o->settings_duration(c,a,manager,p->fade_in,&fade_in)||!settings(o,c,a,&manager)||!o->settings_duration(c,a,manager,p->fade_out,&fade_out)||!settings(o,c,a,&manager)||!o->settings_steps||!o->settings_steps(c,a,manager,p->steps,&steps))return false;
 return o->create_pulse_17976&&o->create_pulse_17976(c,a,0,color,fade_in,0.0f,fade_out,0.0f,steps,&fx)&&fx&&o->store_pulse_field&&o->store_pulse_field(c,a,p->field,fx);
}
MarvelComponentStatus marvel_original_character_flash_init(const MarvelCharacterFlashInitOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 static const PulseMethods p[]={ {5065,3382,3384,3386,3388,MARVEL_CHARACTER_PULSE_SLOW},{5067,3390,3392,3394,3396,MARVEL_CHARACTER_PULSE_HEAL},{5069,3398,3400,3402,3404,MARVEL_CHARACTER_PULSE_STAGGER} };unsigned i;
 if(!o||!a||!a->object||!a->source_visit||!o->owns_phase||!o->owns_phase(c,a,0x41,0x194))return NS;
 if(!select_flash(o,c,a))return INC;
 for(i=0;i<sizeof(p)/sizeof(p[0]);++i)if(!pulse(o,c,a,&p[i]))return INC;
 return DONE;
}
#undef NS
#undef INC
#undef DONE
