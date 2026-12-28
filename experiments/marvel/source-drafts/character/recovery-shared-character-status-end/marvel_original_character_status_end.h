#ifndef MARVEL_ORIGINAL_CHARACTER_STATUS_END_H
#define MARVEL_ORIGINAL_CHARACTER_STATUS_END_H
#include "marvel_original_status_list.h"
typedef struct MarvelStatusEndFX MarvelStatusEndFX;
typedef struct MarvelStatusEndAnimator MarvelStatusEndAnimator;
typedef struct MarvelStatusEndFlashRef MarvelStatusEndFlashRef;
typedef struct MarvelStatusEndAudioManager MarvelStatusEndAudioManager;
typedef struct MarvelStatusEndCharacterInfo MarvelStatusEndCharacterInfo;
typedef struct MarvelStatusEndSoundID MarvelStatusEndSoundID;
typedef enum MarvelStatusEndMethod { MARVEL_STATUS_END_CHARACTER=5528, MARVEL_STATUS_END_ENEMY=7412, MARVEL_STATUS_END_PLAYER=9714 } MarvelStatusEndMethod;
typedef enum MarvelStatusEndFXField { MARVEL_STATUS_END_SLOWED_FX=0, MARVEL_STATUS_END_BURNING_FX=1, MARVEL_STATUS_END_COSMIC_FX=4 } MarvelStatusEndFXField;
typedef enum MarvelStatusEndRetainedField { MARVEL_STATUS_END_BURN_INSTIGATOR, MARVEL_STATUS_END_RESIDUAL_BURN, MARVEL_STATUS_END_RESIDUAL_COSMIC } MarvelStatusEndRetainedField;
typedef struct MarvelStatusEndOps {
    bool (*qualify)(void *, MarvelOriginalStatusOwner *, MarvelOriginalStatusRow *, MarvelStatusEndMethod);
    bool (*type)(void *, MarvelOriginalStatusRow *, int32_t *);
    bool (*fx_field)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndFXField, MarvelStatusEndFX **);
    bool (*fx_active)(void *, MarvelStatusEndFX *, bool *);
    bool (*fx_animator)(void *, MarvelStatusEndFX *, MarvelStatusEndAnimator **);
    bool (*has_animation)(void *, MarvelStatusEndAnimator *, const char *, bool *);
    bool (*play_animation)(void *, MarvelStatusEndFX *, const char *, bool, float);
    bool (*override_die_on_finish)(void *, MarvelStatusEndFX *, bool, bool);
    bool (*stop_fx)(void *, MarvelStatusEndFX *);
    bool (*clear_fx_field)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndFXField);
    bool (*clear_retained_field)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndRetainedField);
    bool (*flash_property)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndFlashRef **);
    bool (*flash_active)(void *, MarvelStatusEndFlashRef *, bool *);
    bool (*slow_flash_field)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndFlashRef **);
    bool (*stop_flash)(void *, MarvelStatusEndFlashRef *);
    bool (*enemy_flash_field)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndFlashRef **);
    bool (*flash_animation)(void *, MarvelStatusEndFlashRef *, MarvelStatusEndFlashRef **);
    bool (*enemy_burning_flash_field)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndFlashRef **);
    bool (*virtual_stop_tinted_flash_effect)(void *, MarvelOriginalStatusOwner *);
    bool (*set_animation_offset_zero)(void *, MarvelOriginalStatusOwner *);
    bool (*character_animator)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndAnimator **);
    bool (*set_animator_color_white)(void *, MarvelStatusEndAnimator *);
    bool (*audio_singleton)(void *, MarvelStatusEndAudioManager **);
    bool (*current_character_info)(void *, MarvelOriginalStatusOwner *, const MarvelStatusEndCharacterInfo **);
    bool (*infinite_energy_end_sound)(void *, const MarvelStatusEndCharacterInfo *, const MarvelStatusEndSoundID **);
    bool (*play_sound)(void *, MarvelStatusEndAudioManager *, const MarvelStatusEndSoundID *, int32_t);
} MarvelStatusEndOps;
MarvelStatusListResult marvel_original_character_status_end(const MarvelStatusEndOps *, void *, MarvelOriginalStatusOwner *, MarvelOriginalStatusRow *, MarvelStatusEndMethod);
#endif
