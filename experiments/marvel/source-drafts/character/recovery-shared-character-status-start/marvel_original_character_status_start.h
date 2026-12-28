#ifndef MARVEL_ORIGINAL_CHARACTER_STATUS_START_H
#define MARVEL_ORIGINAL_CHARACTER_STATUS_START_H
#include "marvel_original_character_status_end.h"
typedef struct MarvelStatusStartString MarvelStatusStartString;
typedef struct MarvelStatusStartPool MarvelStatusStartPool;
typedef struct MarvelStatusStartObject MarvelStatusStartObject;
typedef struct MarvelStatusStartAnimationID MarvelStatusStartAnimationID;
typedef struct MarvelStatusStartVector3 { float x,y,z; } MarvelStatusStartVector3;
typedef enum MarvelStatusStartMethod { MARVEL_STATUS_START_SHOW_SLOW=5526, MARVEL_STATUS_START_CHARACTER=5527, MARVEL_STATUS_START_ENEMY=7411, MARVEL_STATUS_START_PLAYER=9713 } MarvelStatusStartMethod;
typedef struct MarvelStatusStartOps {
    bool (*qualify)(void *, MarvelOriginalStatusOwner *, MarvelOriginalStatusRow *, MarvelStatusStartMethod);
    bool (*despawn)(void *, MarvelStatusEndFX *);
    bool (*path_field)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndFXField, const MarvelStatusStartString **);
    bool (*string_is_null_or_empty)(void *, const MarvelStatusStartString *, bool *);
    bool (*virtual_link_offset)(void *, MarvelOriginalStatusOwner *, MarvelStatusStartVector3 *);
    bool (*virtual_facing_right)(void *, MarvelOriginalStatusOwner *, bool *);
    bool (*pool_singleton)(void *, MarvelStatusStartPool **);
    bool (*virtual_position)(void *, MarvelOriginalStatusOwner *, MarvelStatusStartVector3 *);
    bool (*spawn_object)(void *, MarvelStatusStartPool *, const MarvelStatusStartString *, MarvelStatusStartVector3, bool, bool, bool, int32_t, MarvelStatusStartObject **);
    bool (*cast_fx)(void *, MarvelStatusStartObject *, MarvelStatusEndFX **);
    bool (*publish_fx_field)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndFXField, MarvelStatusEndFX *);
    bool (*set_link_offset)(void *, MarvelStatusEndFX *, MarvelStatusStartVector3);
    bool (*set_link)(void *, MarvelStatusEndFX *, MarvelOriginalStatusOwner *);
    bool (*set_die_on_player_null)(void *, MarvelStatusEndFX *, bool);
    bool (*start_animation)(void *, MarvelStatusEndFX *, const MarvelStatusStartAnimationID **);
    bool (*animation_id_empty)(void *, const MarvelStatusStartAnimationID *, bool *);
    bool (*animation_id_value)(void *, const MarvelStatusStartAnimationID *, const MarvelStatusStartString **);
    bool (*play_animation_source_id)(void *, MarvelStatusEndFX *, const MarvelStatusStartString *, bool, float);
    bool (*set_cosmic_damage_timer)(void *, MarvelOriginalStatusOwner *, float);
    bool (*set_cosmic_additional_hits)(void *, MarvelOriginalStatusOwner *, int32_t);
    bool (*virtual_start_tinted_flash_effect)(void *, MarvelOriginalStatusOwner *, MarvelStatusEndFlashRef *, int32_t);
    bool (*infinite_energy_start_sound)(void *, const MarvelStatusEndCharacterInfo *, const MarvelStatusEndSoundID **);
} MarvelStatusStartOps;
MarvelStatusListResult marvel_original_character_status_start(const MarvelStatusEndOps *, const MarvelStatusStartOps *, void *, MarvelOriginalStatusOwner *, MarvelOriginalStatusRow *, MarvelStatusStartMethod);
#endif
