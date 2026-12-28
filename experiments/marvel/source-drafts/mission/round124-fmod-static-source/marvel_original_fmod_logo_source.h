#ifndef MARVEL_ORIGINAL_FMOD_LOGO_SOURCE_H
#define MARVEL_ORIGINAL_FMOD_LOGO_SOURCE_H
#include "marvel_original_dotemu_content_source.h"
#if defined(TMNX_MARVEL_DOTEMU_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE)
typedef struct MarvelOriginalFmodLogoSource MarvelOriginalFmodLogoSource;
typedef enum MarvelFmodLogoPhase { MFL_SELECT=1,MFL_LOAD,MFL_VISIBLE,MFL_COMPLETE,MFL_TICK,MFL_FRAME_ACTIVE,MFL_FRAME_EDITOR,MFL_TICK_DONE } MarvelFmodLogoPhase;
typedef struct MarvelOriginalFmodLogoOps {
 void*ctx;
 /* Actual same original #1834 third source load or #1832 actual fixed
    Tick on second/third, original current renderer/source gates. */
 bool(*owns_actual_call)(void*,const MarvelOriginalFmodLogoSource*,MarvelFmodLogoPhase,uint64_t,float);
 bool(*owns_actual_cache_history)(void*,const MarvelOriginalFmodLogoSource*,MarvelProductContentContext,const MarvelSourceObjectCache*);
 /* Actual default Texture2D LoadContent #1834 with actual source manager,
    raw manifest and FNA reader/constructor/upload; distinct native
    physical source texture once, not derived art or substitute. */
 bool(*load_actual_texture)(void*,MarvelOriginalFmodLogoSource*,const void**,uint64_t*);
 bool(*owns_actual_texture)(void*,const MarvelOriginalFmodLogoSource*,const void*,uint64_t);
 bool(*read_actual_scene_active)(void*,const MarvelOriginalFmodLogoSource*,const void**);
 bool(*read_actual_editor)(void*,const MarvelOriginalFmodLogoSource*,bool*);
} MarvelOriginalFmodLogoOps;
struct MarvelOriginalFmodLogoSource {
 const MarvelOriginalFmodLogoOps*ops;
 MarvelOriginalDotemuContentSource*second;
 const void*current_texture;
 uint64_t texture_identity,last_fixed,current_fixed;
 unsigned phase;
 bool prepared,loaded,failed,ticking;
};
/* Actual source same retained Dotemu Animator, not a new one. Bind before
   second logo's first tick; third Load only at its real opaque source branch. */
bool marvel_original_fmod_logo_prepare(MarvelOriginalFmodLogoSource*,const MarvelOriginalFmodLogoOps*,MarvelOriginalDotemuContentSource*);
bool marvel_original_fmod_logo_load(MarvelOriginalFmodLogoSource*,uint64_t actual_fixed);
bool marvel_original_dotemu_logo_tick(MarvelOriginalFmodLogoSource*,uint64_t actual_fixed,float actual_dt);
#endif
#endif
