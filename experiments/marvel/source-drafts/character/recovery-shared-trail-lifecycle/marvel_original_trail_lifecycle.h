#ifndef MARVEL_ORIGINAL_TRAIL_LIFECYCLE_H
#define MARVEL_ORIGINAL_TRAIL_LIFECYCLE_H
#include "marvel_original_character_component_lifecycle.h"
typedef struct MarvelOriginalTrailCall {MarvelOriginalAnimatorRef trail;uint64_t source_visit;} MarvelOriginalTrailCall;
typedef struct MarvelOriginalMotionTrailCall {MarvelOriginalAnimatorRef effect;uint64_t source_visit;} MarvelOriginalMotionTrailCall;
typedef enum MarvelTrailMethod { MARVEL_TRAIL_INIT=2349,MARVEL_TRAIL_SETUP=2350,MARVEL_TRAIL_RESET=2351 } MarvelTrailMethod;
typedef enum MarvelMotionTrailMethod { MARVEL_MOTION_TRAIL_SET_FILTER=17950,MARVEL_MOTION_TRAIL_SET_TARGET=17952,MARVEL_MOTION_TRAIL_RESET=17955 } MarvelMotionTrailMethod;
typedef struct MarvelMotionTrailLifecycleOps {
 bool (*owns_body)(void *,const MarvelOriginalMotionTrailCall *,MarvelMotionTrailMethod);
 bool (*store_target)(void *,const MarvelOriginalMotionTrailCall *,MarvelOriginalAnimatorRef);
 bool (*store_filter)(void *,const MarvelOriginalMotionTrailCall *,MarvelOriginalAnimatorRef);
 bool (*store_interval_timer)(void *,const MarvelOriginalMotionTrailCall *,float);
 bool (*set_following)(void *,const MarvelOriginalMotionTrailCall *,bool);
 bool (*items)(void *,const MarvelOriginalMotionTrailCall *,MarvelOriginalAnimatorRef *);
 bool (*clear_items)(void *,const MarvelOriginalMotionTrailCall *,MarvelOriginalAnimatorRef);
} MarvelMotionTrailLifecycleOps;
MarvelComponentStatus marvel_original_motion_trail_set_target(const MarvelMotionTrailLifecycleOps *,void *,const MarvelOriginalMotionTrailCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_motion_trail_set_filter(const MarvelMotionTrailLifecycleOps *,void *,const MarvelOriginalMotionTrailCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_motion_trail_reset(const MarvelMotionTrailLifecycleOps *,void *,const MarvelOriginalMotionTrailCall *);
typedef struct MarvelTrailLifecycleOps {
 const MarvelMotionTrailLifecycleOps *motion;
 bool (*owns_body)(void *,const MarvelOriginalTrailCall *,MarvelTrailMethod);
 bool (*game_context_singleton)(void *,const MarvelOriginalTrailCall *,MarvelOriginalAnimatorRef *);
 bool (*shader_getter)(void *,const MarvelOriginalTrailCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatorRef *);
 bool (*construct_filter)(void *,const MarvelOriginalTrailCall *,unsigned,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
 bool (*filter_field)(void *,const MarvelOriginalTrailCall *,bool,MarvelOriginalAnimatorRef *);
 bool (*store_filter_field)(void *,const MarvelOriginalTrailCall *,bool,MarvelOriginalAnimatorRef);
 bool (*effect_field)(void *,const MarvelOriginalTrailCall *,MarvelOriginalAnimatorRef *);
 bool (*effect_visit)(void *,const MarvelOriginalTrailCall *,MarvelOriginalAnimatorRef,MarvelMotionTrailMethod,MarvelOriginalMotionTrailCall *);
 bool (*store_active)(void *,const MarvelOriginalTrailCall *,bool);
 bool (*set_extra_timer)(void *,const MarvelOriginalTrailCall *,float);
} MarvelTrailLifecycleOps;
MarvelComponentStatus marvel_original_trail_init(const MarvelTrailLifecycleOps *,void *,const MarvelOriginalTrailCall *,bool);
MarvelComponentStatus marvel_original_trail_setup(const MarvelTrailLifecycleOps *,void *,const MarvelOriginalTrailCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_trail_reset(const MarvelTrailLifecycleOps *,void *,const MarvelOriginalTrailCall *);
#endif
