#ifndef MARVEL_STAGE01_SOURCE_BOOT_FRONTEND_H
#define MARVEL_STAGE01_SOURCE_BOOT_FRONTEND_H
#include "cooked_game_settings.h"
#include <stdint.h>
/* Ordinary original GameSettings source fields from full exact typed read.
 * These are actual original qualified context names, not caller-provided
 * aliases or a way to skip LogoScreen/VideoContext to MainMenu. */
typedef struct MarvelSourceBootFrontendFields {
    MarvelCookedBytes source,entry,logo,main_menu,opening_video;
    unsigned found;
    bool ready;
} MarvelSourceBootFrontendFields;
bool marvel_source_boot_frontend_fields_read(MarvelCookedBytes,MarvelSourceBootFrontendFields *);
typedef enum MarvelSourceBootKind { MARVEL_BOOT_LOGO,MARVEL_BOOT_VIDEO,MARVEL_BOOT_MAIN } MarvelSourceBootKind;
typedef struct MarvelSourceLogoInfo {
    const char *path,*sound;
    float position[2],duration,scale;
    uint8_t clear[4];
    bool animated,hd,can_skip;
} MarvelSourceLogoInfo;
extern const MarvelSourceLogoInfo marvel_source_original_logos[3];
/* All callbacks bind the actual entered native ContextManager/source
 * context, original retained resource and actual normal input/audio.
 * No diagnostic elapsed time, fake EOF, acceptance or input. */
typedef struct MarvelSourceBootFrontendOps {
    void *ctx;
    bool (*owns_fields)(void *,const MarvelSourceBootFrontendFields *);
    bool (*owns_context)(void *,MarvelSourceBootKind,uint64_t context);
    bool (*context_init)(void *,uint64_t);
    bool (*context_reset)(void *,uint64_t);
    bool (*context_tick)(void *,uint64_t,float);
    bool (*context_uninit)(void *,uint64_t);
    bool (*display_shader)(void *,uint64_t,bool);
    bool (*clear_current_logo)(void *,uint64_t);
    bool (*load_logo)(void *,uint64_t,const MarvelSourceLogoInfo *,int animation_id);
    bool (*logo_animator_tick)(void *,uint64_t,float);
    bool (*logo_sound_play)(void *,uint64_t,const char *,int32_t instance);
    bool (*logo_sound_stop)(void *,uint64_t,const char *,bool fade);
    bool (*read_context_fade)(void *,uint64_t,unsigned *source_fade_state);
    bool (*fade_in)(void *,uint64_t,float);
    bool (*fade_out)(void *,uint64_t,float,const uint8_t rgba[4],bool);
    bool (*save_loading)(void *,bool *);
    bool (*someone_pressed)(void *,uint64_t,bool source_arg1,bool source_arg2,bool *);
    /* Actual native source transition at original reached occurrence only.
     * Video request owns actual source VideoContext static Path/NextContext.
     * Main request uses exact retained original GameContextMainMenu. */
    bool (*switch_to_video)(void *,uint64_t,MarvelCookedBytes opening_video,MarvelCookedBytes after_video,
                            float duration,const uint8_t rgba[4],bool transition_flag,bool fade_out_music);
    bool (*switch_to_main)(void *,uint64_t,MarvelCookedBytes,float,const uint8_t[4],bool,bool);
    /* Authentic original VideoPlayer owner. Requires actual source file and
     * independently observed native playback state, never timer-synth EOF. */
    bool (*video_create)(void *,uint64_t,MarvelCookedBytes);
    bool (*video_dispose)(void *,uint64_t);
    bool (*video_sampler)(void *,uint64_t,bool anisotropic_clamp);
    bool (*video_play)(void *,uint64_t);
    bool (*video_stop)(void *,uint64_t);
    bool (*video_state)(void *,uint64_t,unsigned *);
    bool (*video_volume)(void *,uint64_t,float);
    bool (*video_muted)(void *,uint64_t,bool);
    bool (*video_mix)(void *,bool *no_sound,float *final_music,float *video_factor,float *app_volume);
    bool (*video_a_or_start)(void *,uint64_t,bool *); /* actual source A then Start queries */
    bool (*video_fade_reset)(void *,uint64_t);
    bool (*video_fade_tick)(void *,uint64_t,float);
    bool (*video_fade_start)(void *,uint64_t,float);
    bool (*video_fade_read)(void *,uint64_t,unsigned *state,float *intensity);
} MarvelSourceBootFrontendOps;
typedef struct MarvelSourceLogoOwner {
    const MarvelSourceBootFrontendOps *ops;
    const MarvelSourceBootFrontendFields *fields;
    uint64_t context;
    size_t logo;
    float remaining;
    bool live,failed,started_sfx,skipped_last,transition_requested;
} MarvelSourceLogoOwner;
bool marvel_source_logo_enter(MarvelSourceLogoOwner *,const MarvelSourceBootFrontendFields *,const MarvelSourceBootFrontendOps *,uint64_t actual);
bool marvel_source_logo_tick(MarvelSourceLogoOwner *,float dt);
bool marvel_source_logo_retire(MarvelSourceLogoOwner *);
typedef enum MarvelSourceOpeningVideoPhase { MARVEL_VIDEO_IDLE,MARVEL_VIDEO_PLAYING,MARVEL_VIDEO_SKIPPING,MARVEL_VIDEO_DONE } MarvelSourceOpeningVideoPhase;
typedef struct MarvelSourceOpeningVideoOwner {
    const MarvelSourceBootFrontendOps *ops;
    const MarvelSourceBootFrontendFields *fields;
    uint64_t context;
    MarvelSourceOpeningVideoPhase phase;
    bool live,failed,transition_requested;
} MarvelSourceOpeningVideoOwner;
bool marvel_source_opening_video_enter(MarvelSourceOpeningVideoOwner *,const MarvelSourceBootFrontendFields *,const MarvelSourceBootFrontendOps *,uint64_t actual);
bool marvel_source_opening_video_tick(MarvelSourceOpeningVideoOwner *,float dt);
bool marvel_source_opening_video_retire(MarvelSourceOpeningVideoOwner *);
#endif
