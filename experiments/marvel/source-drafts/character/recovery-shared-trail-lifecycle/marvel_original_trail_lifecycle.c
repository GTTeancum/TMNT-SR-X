#include "marvel_original_trail_lifecycle.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
static bool motion_owns(const MarvelMotionTrailLifecycleOps*o,void*c,const MarvelOriginalMotionTrailCall*a,MarvelMotionTrailMethod m){return o&&a&&a->effect&&a->source_visit&&o->owns_body&&o->owns_body(c,a,m);}
MarvelComponentStatus marvel_original_motion_trail_set_target(const MarvelMotionTrailLifecycleOps*o,void*c,const MarvelOriginalMotionTrailCall*a,MarvelOriginalAnimatorRef target){if(!motion_owns(o,c,a,MARVEL_MOTION_TRAIL_SET_TARGET))return NS;return o->store_target&&o->store_target(c,a,target)?DONE:INC;}
MarvelComponentStatus marvel_original_motion_trail_set_filter(const MarvelMotionTrailLifecycleOps*o,void*c,const MarvelOriginalMotionTrailCall*a,MarvelOriginalAnimatorRef filter){if(!motion_owns(o,c,a,MARVEL_MOTION_TRAIL_SET_FILTER))return NS;return o->store_filter&&o->store_filter(c,a,filter)?DONE:INC;}
MarvelComponentStatus marvel_original_motion_trail_reset(const MarvelMotionTrailLifecycleOps*o,void*c,const MarvelOriginalMotionTrailCall*a){
 MarvelOriginalAnimatorRef items;
 if(!motion_owns(o,c,a,MARVEL_MOTION_TRAIL_RESET))return NS;
 return o->store_interval_timer&&o->store_interval_timer(c,a,0.0f)&&o->set_following&&o->set_following(c,a,false)&&o->items&&o->items(c,a,&items)&&items&&o->clear_items&&o->clear_items(c,a,items)?DONE:INC;
}
static bool owns(const MarvelTrailLifecycleOps*o,void*c,const MarvelOriginalTrailCall*a,MarvelTrailMethod m){return o&&a&&a->trail&&a->source_visit&&o->owns_body&&o->owns_body(c,a,m);}
static bool visit(const MarvelTrailLifecycleOps*o,void*c,const MarvelOriginalTrailCall*a,MarvelOriginalAnimatorRef r,MarvelMotionTrailMethod m,MarvelOriginalMotionTrailCall*v){*v=(MarvelOriginalMotionTrailCall){0};return r&&o->motion&&o->effect_visit&&o->effect_visit(c,a,r,m,v)&&v->effect==r&&v->source_visit&&v->source_visit!=a->source_visit;}
MarvelComponentStatus marvel_original_trail_init(const MarvelTrailLifecycleOps*o,void*c,const MarvelOriginalTrailCall*a,bool indexed){
 MarvelOriginalAnimatorRef manager,shader,filter;
 if(!owns(o,c,a,MARVEL_TRAIL_INIT))return NS;
 return o->game_context_singleton&&o->game_context_singleton(c,a,&manager)&&manager&&o->shader_getter&&o->shader_getter(c,a,manager,indexed?139:138,&shader)&&o->construct_filter&&o->construct_filter(c,a,indexed?17905:18006,shader,&filter)&&filter&&o->store_filter_field&&o->store_filter_field(c,a,indexed,filter)?DONE:INC;
}
MarvelComponentStatus marvel_original_trail_setup(const MarvelTrailLifecycleOps*o,void*c,const MarvelOriginalTrailCall*a,MarvelOriginalAnimatorRef target){
 MarvelOriginalAnimatorRef r;MarvelOriginalMotionTrailCall v={0};
 if(!owns(o,c,a,MARVEL_TRAIL_SETUP))return NS;
 return o->effect_field&&o->effect_field(c,a,&r)&&visit(o,c,a,r,MARVEL_MOTION_TRAIL_SET_TARGET,&v)&&marvel_original_motion_trail_set_target(o->motion,c,&v,target)==DONE?DONE:INC;
}
MarvelComponentStatus marvel_original_trail_reset(const MarvelTrailLifecycleOps*o,void*c,const MarvelOriginalTrailCall*a){
 MarvelOriginalAnimatorRef effect,filter;MarvelOriginalMotionTrailCall v={0};bool indexed;
 if(!owns(o,c,a,MARVEL_TRAIL_RESET))return NS;
 if(!o->store_active||!o->store_active(c,a,false)||!o->set_extra_timer||!o->set_extra_timer(c,a,0.0f)||!o->effect_field||!o->effect_field(c,a,&effect)||!visit(o,c,a,effect,MARVEL_MOTION_TRAIL_RESET,&v)||marvel_original_motion_trail_reset(o->motion,c,&v)!=DONE)return INC;
 if(!o->filter_field||!o->filter_field(c,a,true,&filter))return INC;
 indexed=filter!=0;
 if(!o->effect_field(c,a,&effect)||!o->filter_field(c,a,indexed,&filter)||!visit(o,c,a,effect,MARVEL_MOTION_TRAIL_SET_FILTER,&v)||marvel_original_motion_trail_set_filter(o->motion,c,&v,filter)!=DONE)return INC;
 return DONE;
}
#undef NS
#undef INC
#undef DONE
