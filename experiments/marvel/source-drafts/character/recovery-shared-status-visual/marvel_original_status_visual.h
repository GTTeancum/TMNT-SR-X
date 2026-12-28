#ifndef MARVEL_ORIGINAL_STATUS_VISUAL_H
#define MARVEL_ORIGINAL_STATUS_VISUAL_H
#include "marvel_original_character_status_end.h"
typedef enum MarvelStatusVisualMethod { MARVEL_STATUS_VISUAL_COSMIC_ANIMATION=5530, MARVEL_STATUS_VISUAL_CHARACTER_BURN_STARTED=5573, MARVEL_STATUS_VISUAL_ENEMY_BURN_STARTED=7415 } MarvelStatusVisualMethod;
typedef struct MarvelStatusVisualColor { uint8_t r,g,b,a; } MarvelStatusVisualColor;
typedef struct MarvelStatusVisualOps {
    bool (*qualify)(void *,MarvelOriginalStatusOwner *,MarvelStatusVisualMethod);
    bool (*local_timer_field)(void *,MarvelOriginalStatusOwner *,float *);
    bool (*system_math_sin)(void *,double,double *);
    bool (*character_animator)(void *,MarvelOriginalStatusOwner *,MarvelStatusEndAnimator **);
    bool (*color_white)(void *,MarvelStatusVisualColor *);
    bool (*color_black)(void *,MarvelStatusVisualColor *);
    bool (*color_construct)(void *,float,float,float,float,MarvelStatusVisualColor *);
    bool (*set_anim_color)(void *,MarvelStatusEndAnimator *,MarvelStatusVisualColor);
    bool (*burn_detonation_time)(void *,MarvelOriginalStatusOwner *,float *);
    bool (*set_burn_auto_detonation_timer)(void *,MarvelOriginalStatusOwner *,float);
} MarvelStatusVisualOps;
MarvelStatusListResult marvel_original_update_cosmic_hold_animation(const MarvelStatusVisualOps *,void *,MarvelOriginalStatusOwner *);
MarvelStatusListResult marvel_original_on_burning_started(const MarvelStatusVisualOps *,void *,MarvelOriginalStatusOwner *,MarvelStatusVisualMethod,bool);
#endif
