#ifndef MARVEL_ORIGINAL_CHARACTER_FLASH_INIT_H
#define MARVEL_ORIGINAL_CHARACTER_FLASH_INIT_H
#include "marvel_original_tinted_overlay_lifecycle.h"
#include "marvel_original_animated_object_init.h"
#include "marvel_original_status_visual.h"
typedef enum MarvelCharacterPulseField {MARVEL_CHARACTER_PULSE_SLOW,MARVEL_CHARACTER_PULSE_HEAL,MARVEL_CHARACTER_PULSE_STAGGER} MarvelCharacterPulseField;
typedef struct MarvelCharacterFlashInitOps {
 const MarvelOriginalAnimatedObjectInitOps *animated;
 const MarvelIndexedShaderQueryOps *indexed;
 bool (*owns_phase)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,unsigned);
 bool (*data_has_indexed_visit)(void *,const MarvelOriginalAnimatorCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimationMetadataCall *);
 bool (*game_context_singleton)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*shader_getter)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatorRef *);
 bool (*construct_flash)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
 bool (*store_tinted_flash_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
 bool (*custom_color)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned,MarvelStatusVisualColor *);
 bool (*color_transparent)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelStatusVisualColor *);
 bool (*color_inequality)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelStatusVisualColor,MarvelStatusVisualColor,bool *);
 bool (*settings_singleton)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
 bool (*settings_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelStatusVisualColor *);
 bool (*settings_duration)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,float *);
 bool (*settings_steps)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,int32_t *);
 bool (*create_pulse_17976)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelStatusVisualColor,float,float,float,float,int32_t,MarvelOriginalAnimatorRef *);
 bool (*store_pulse_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelCharacterPulseField,MarvelOriginalAnimatorRef);
} MarvelCharacterFlashInitOps;
MarvelComponentStatus marvel_original_character_flash_init(const MarvelCharacterFlashInitOps *,void *,const MarvelOriginalAnimatedObjectCall *);
#endif
