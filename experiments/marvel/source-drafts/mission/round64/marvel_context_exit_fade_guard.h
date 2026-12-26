#ifndef MARVEL_CONTEXT_EXIT_FADE_GUARD_H
#define MARVEL_CONTEXT_EXIT_FADE_GUARD_H
#include "scene.h"
/* Original #20037: short circuit before Fadestate when !_exiting.
   Original Covered=1 corresponds to native FADER_FADED_OUT. */
static inline bool marvel_context_original_should_exit(bool exiting,unsigned native,bool*out){
 if(!out)return false;
 if(!exiting){*out=false;return true;}
 if(native!=FADER_FADED_IN&&native!=FADER_FADING_OUT&&native!=FADER_FADED_OUT&&native!=FADER_FADING_IN)return false;
 *out=native==FADER_FADED_OUT;return true;
}
#endif
