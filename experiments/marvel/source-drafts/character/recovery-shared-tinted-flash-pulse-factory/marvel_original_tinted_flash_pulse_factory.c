#include "marvel_original_tinted_flash_pulse_factory.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
static bool own_ctor(const MarvelTintedFlashAnimationCtorOps*o,void*c,const MarvelTintedFlashAnimationCall*a,unsigned m){return o&&a&&a->animation&&a->source_visit&&o->owns_body&&o->owns_body(c,a,m);}
MarvelComponentStatus marvel_original_tinted_flash_animation_set_colors(const MarvelTintedFlashAnimationCtorOps*o,void*c,const MarvelTintedFlashAnimationCall*a,MarvelOriginalAnimatorRef colors){if(!own_ctor(o,c,a,17972))return NS;return o->store_colors&&o->store_colors(c,a,colors)?DONE:INC;}
MarvelComponentStatus marvel_original_tinted_flash_animation_ctor(const MarvelTintedFlashAnimationCtorOps*o,void*c,const MarvelTintedFlashAnimationCall*a,int32_t mode,float delay,MarvelOriginalAnimatorRef colors){
 MarvelTintedFlashAnimationCall child={0};if(!own_ctor(o,c,a,17968))return NS;
 return o->object_ctor&&o->object_ctor(c,a)&&o->store_delay&&o->store_delay(c,a,delay)&&o->store_mode&&o->store_mode(c,a,mode)&&o->colors_setter_visit&&o->colors_setter_visit(c,a,&child)&&child.animation==a->animation&&child.source_visit&&child.source_visit!=a->source_visit&&marvel_original_tinted_flash_animation_set_colors(o,c,&child,colors)==DONE?DONE:INC;
}
MarvelComponentStatus marvel_original_tinted_pulse_plan(const MarvelTintedPulseFactoryOps*o,void*c,const MarvelTintedPulseFactoryCall*a,float fade_in,float wait,float fade_out,float hold,MarvelTintedPulsePlan*out){
 MarvelTintedPulsePlan p={0};float total,ratio;double rounded;
 if(!o||!a||!a->source_visit||!out||!o->owns_factory||!o->owns_factory(c,a))return NS;
 p.sample_delay=0.01f;
 if(!o->system_math_max_single||!o->system_math_max_single(c,fade_in,0.0f,&p.fade_in)||!o->system_math_max_single(c,wait,0.0f,&p.wait)||!o->system_math_max_single(c,fade_out,0.0f,&p.fade_out)||!o->system_math_max_single(c,hold,0.0f,&p.hold))return INC;
 total=p.fade_in+p.wait;total=total+p.fade_out;total=total+p.hold;ratio=total/p.sample_delay;
 if(!o->system_math_ceiling||!o->system_math_ceiling(c,(double)ratio,&rounded)||!o->clr_conv_i4||!o->clr_conv_i4(c,rounded,&p.count))return INC;
 *out=p;return DONE;
}
MarvelComponentStatus marvel_original_tinted_flash_create_pulse(const MarvelTintedPulseFactoryOps*o,void*c,const MarvelTintedPulseFactoryCall*a,int32_t mode,MarvelStatusVisualColor color,float fade_in,float wait,float fade_out,float hold,int32_t steps,MarvelOriginalAnimatorRef*out){
 MarvelTintedPulsePlan p;MarvelOriginalAnimatorRef colors;MarvelTintedFlashAnimationCall ctor={0};MarvelComponentStatus r;
 if(!out)return NS;
 r=marvel_original_tinted_pulse_plan(o,c,a,fade_in,wait,fade_out,hold,&p);if(r!=DONE)return r;
 if(!o->new_color_array||!o->new_color_array(c,a,p.count,&colors)||p.count<0||!colors)return INC;
 if(p.count&&(!o->fill_original_pulse_colors||!o->fill_original_pulse_colors(c,a,colors,&p,color,steps)))return INC;
 if(!o->allocate_animation_for_ctor||!o->allocate_animation_for_ctor(c,a,&ctor)||!ctor.animation||!ctor.source_visit||ctor.source_visit==a->source_visit||marvel_original_tinted_flash_animation_ctor(o->ctor,c,&ctor,mode,p.sample_delay,colors)!=DONE)return INC;
 *out=ctor.animation;return DONE;
}
#undef NS
#undef INC
#undef DONE
