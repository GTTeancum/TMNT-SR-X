#ifndef MARVEL_ORIGINAL_TINTED_FLASH_PULSE_FACTORY_H
#define MARVEL_ORIGINAL_TINTED_FLASH_PULSE_FACTORY_H
#include "marvel_original_character_component_lifecycle.h"
#include "marvel_original_status_visual.h"
typedef struct MarvelTintedPulseFactoryCall {uint64_t source_visit;} MarvelTintedPulseFactoryCall;
typedef struct MarvelTintedPulsePlan {float fade_in,wait,fade_out,hold,sample_delay;int32_t count;} MarvelTintedPulsePlan;
typedef struct MarvelTintedFlashAnimationCall {MarvelOriginalAnimatorRef animation;uint64_t source_visit;} MarvelTintedFlashAnimationCall;
typedef struct MarvelTintedFlashAnimationCtorOps {
 bool (*owns_body)(void *,const MarvelTintedFlashAnimationCall *,unsigned);
 bool (*object_ctor)(void *,const MarvelTintedFlashAnimationCall *);
 bool (*store_delay)(void *,const MarvelTintedFlashAnimationCall *,float);
 bool (*store_mode)(void *,const MarvelTintedFlashAnimationCall *,int32_t);
 bool (*colors_setter_visit)(void *,const MarvelTintedFlashAnimationCall *,MarvelTintedFlashAnimationCall *);
 bool (*store_colors)(void *,const MarvelTintedFlashAnimationCall *,MarvelOriginalAnimatorRef);
} MarvelTintedFlashAnimationCtorOps;
MarvelComponentStatus marvel_original_tinted_flash_animation_set_colors(const MarvelTintedFlashAnimationCtorOps *,void *,const MarvelTintedFlashAnimationCall *,MarvelOriginalAnimatorRef);
MarvelComponentStatus marvel_original_tinted_flash_animation_ctor(const MarvelTintedFlashAnimationCtorOps *,void *,const MarvelTintedFlashAnimationCall *,int32_t,float,MarvelOriginalAnimatorRef);
typedef struct MarvelTintedPulseFactoryOps {
 const MarvelTintedFlashAnimationCtorOps *ctor;
 bool (*owns_factory)(void *,const MarvelTintedPulseFactoryCall *);
 bool (*system_math_max_single)(void *,float,float,float *);
 bool (*system_math_ceiling)(void *,double,double *);
 bool (*clr_conv_i4)(void *,double,int32_t *);
 bool (*new_color_array)(void *,const MarvelTintedPulseFactoryCall *,int32_t,MarvelOriginalAnimatorRef *);
 bool (*fill_original_pulse_colors)(void *,const MarvelTintedPulseFactoryCall *,MarvelOriginalAnimatorRef,const MarvelTintedPulsePlan *,MarvelStatusVisualColor,int32_t);
 bool (*allocate_animation_for_ctor)(void *,const MarvelTintedPulseFactoryCall *,MarvelTintedFlashAnimationCall *);
} MarvelTintedPulseFactoryOps;
MarvelComponentStatus marvel_original_tinted_pulse_plan(const MarvelTintedPulseFactoryOps *,void *,const MarvelTintedPulseFactoryCall *,float,float,float,float,MarvelTintedPulsePlan *);
MarvelComponentStatus marvel_original_tinted_flash_create_pulse(const MarvelTintedPulseFactoryOps *,void *,const MarvelTintedPulseFactoryCall *,int32_t,MarvelStatusVisualColor,float,float,float,float,int32_t,MarvelOriginalAnimatorRef *);
#endif
