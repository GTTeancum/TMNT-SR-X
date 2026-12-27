#ifndef MARVEL_ORIGINAL_LOGO_ANIMATOR_STATE_H
#define MARVEL_ORIGINAL_LOGO_ANIMATOR_STATE_H
#include "marvel_original_tribute_animator_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelOriginalLogoAnimatorState MarvelOriginalLogoAnimatorState;
typedef enum MarvelLogoAnimatorPhase {
 MLA_CTOR=1, MLA_PATH, MLA_DATA, MLA_DEBUG_FIRST, MLA_FRAME_ACTIVE, MLA_FRAME_EDITOR,
 MLA_DEBUG_SECOND, MLA_DELEGATE, MLA_AUDIO_RESTORE, MLA_EXPLICIT_ID, MLA_COMPLETE
} MarvelLogoAnimatorPhase;
typedef struct MarvelLogoAnimatorOps {
 void*ctx;
 bool(*owns_actual_call)(void*,const MarvelOriginalLogoAnimatorState*,MarvelLogoAnimatorPhase);
 /* These are genuine source getter occurrences, not a guessed false.
    Scope only the original #16854/16902 calls below. */
 bool(*read_actual_debug_enabled)(void*,const MarvelOriginalLogoAnimatorState*,bool*);
 bool(*read_actual_scene_active)(void*,const MarvelOriginalLogoAnimatorState*,const void**);
 bool(*read_actual_editor)(void*,const MarvelOriginalLogoAnimatorState*,bool*);
} MarvelLogoAnimatorOps;
struct MarvelOriginalLogoAnimatorState {
 const MarvelLogoAnimatorOps*ops;
 const MarvelTributeSourceAnimator*data;
 const void*source_logo,*animation_data_changed,*override_texture,*looping_sound;
 uint64_t identity;
 MarvelCookedBytes path;
 uint32_t blink_original_color,anim_color;
 float speed,scale,x,y,time,delay;
 int animation_id,frame,texture_id,palette_id,loop_frame,align_screen;
 unsigned phase,debug_reads,active_reads,editor_reads,message_lists;
 bool ctor,failed,done,audio_messages,old_audio_messages,animation_messages,
 visible,visible_on_screen,audible_on_screen,hflip,vflip,changed,paused,finished,
 blinking,reversed,looped_once,cycle_last,freeze_allowed;
};
/* Logical backing of actual original #1825 Animator2d allocated by the
   source root. identity must be that same durable object, not atlas/view. */
bool marvel_original_logo_animator_ctor(MarvelOriginalLogoAnimatorState*,const MarvelLogoAnimatorOps*,const void*,uint64_t);
bool marvel_original_logo_animator_begin_path(MarvelOriginalLogoAnimatorState*,MarvelCookedBytes);
bool marvel_original_logo_animator_finish_path(MarvelOriginalLogoAnimatorState*,const MarvelTributeSourceAnimator*);
#endif
#if defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_TEXTURE_SOURCE)
#include "marvel_original_tribute_content_source.h"
/* Actual first #1834 first call: before legacy native view asset lock.
   The source path remains failed if actual content owner is unavailable. */
bool marvel_original_logo_animator_load_tribute(MarvelOriginalLogoAnimatorState*,MarvelOriginalTributeContentSource*,const MarvelOriginalTributeContentOps*,MarvelProductFrontendDiscProvider*,MarvelOriginalBinaryReaders*,const struct MarvelProductBootRenderer*,MarvelCookedBytes);
#endif
#endif
