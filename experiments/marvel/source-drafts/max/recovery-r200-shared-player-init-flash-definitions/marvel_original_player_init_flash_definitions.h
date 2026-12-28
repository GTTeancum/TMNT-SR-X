#ifndef MARVEL_ORIGINAL_PLAYER_INIT_FLASH_DEFINITIONS_H
#define MARVEL_ORIGINAL_PLAYER_INIT_FLASH_DEFINITIONS_H
#include "marvel_original_animator_play_request.h"

/* Source typed Color value representation is supplied by actual provider,
 * never an inferred packed-channel order. No physical FX construction. */
typedef struct MarvelOriginalPlayerFlashColor { uint32_t packed; } MarvelOriginalPlayerFlashColor;
typedef enum MarvelOriginalPlayerFlashDuration { MARVEL_PLAYER_FLASH_FADE_IN, MARVEL_PLAYER_FLASH_FADE_OUT } MarvelOriginalPlayerFlashDuration;
typedef enum MarvelOriginalPlayerFlashField { MARVEL_PLAYER_SPAWN_OUT_FLASH, MARVEL_PLAYER_PASSIVE_FLASH } MarvelOriginalPlayerFlashField;
typedef struct MarvelOriginalPlayerFlashDefinitionOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    /* Exact completed actual Player.Init R199 [0088,0119) receipt. */
    bool (*completed_animators)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*new_color_array)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalAnimatorRef *);
    bool (*color_white)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerFlashColor *);
    bool (*color_ctor_rgba)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,int32_t,int32_t,int32_t,MarvelOriginalPlayerFlashColor *);
    bool (*color_array_store)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalPlayerFlashColor);
    /* Original Engine #17968 ctor, external actual typed source owner. */
    bool (*new_tinted_flash_animation)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,float,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*store_flash)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerFlashField,MarvelOriginalAnimatorRef);
    bool (*custom_flash_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerFlashColor *);
    bool (*color_transparent)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerFlashColor *);
    bool (*color_inequality)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerFlashColor,MarvelOriginalPlayerFlashColor,bool *);
    bool (*game_settings)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*default_flash_color)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalPlayerFlashColor *);
    bool (*custom_flash_duration)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalPlayerFlashDuration,float *);
    bool (*default_flash_duration)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalPlayerFlashDuration,float *);
    bool (*custom_flash_step_count)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t *);
    bool (*default_flash_step_count)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,int32_t *);
    /* Exact Engine #17976 CreatePulse source call. Actual implementation
     * separate, no generated flash frames or output in this owner. */
    bool (*create_pulse)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalPlayerFlashColor,float,float,float,float,int32_t,MarvelOriginalAnimatorRef *);
    /* Actual Engine #9370 direct backing field setter, no network work. */
    bool (*set_update_network_frequency)(void *,const MarvelOriginalAnimatedObjectCall *,float);
} MarvelOriginalPlayerFlashDefinitionOps;
bool marvel_original_player_init_flash_definitions(const MarvelOriginalPlayerFlashDefinitionOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
