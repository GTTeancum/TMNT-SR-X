#ifndef MARVEL_DOTEMU_LOGICAL_TICK_H
#define MARVEL_DOTEMU_LOGICAL_TICK_H
#include "marvel_original_dotemu_animator_source.h"
#include "marvel_original_logo_animator_state.h"
#include <math.h>
#ifdef TMNX_MARVEL_DOTEMU_SOURCE
/* #16914 source arithmetic on the SAME retained Animator fields. Visible
   is deliberately not a gate: third static Logo still calls Animator.Tick. */
static inline bool marvel_dotemu_logical_tick(MarvelOriginalLogoAnimatorState*a,const MarvelDotemuSourceAnimator*d,float dt,void*u,bool(*changed)(void*)){
 if(!a||!d||a->dotemu_data!=d||a->data||d->initialized||!d->read||d->failed||d->frame_count!=121||
    a->paused||a->blinking||a->reversed||!a->cycle_last||a->loop_frame||a->looping_sound||a->freeze_allowed||
    a->frame<0||a->frame>=121||a->speed!=1||!isfinite(dt)||dt<0||!changed)return false;
 a->changed=false;bool was=a->finished;a->finished=false;a->delay-=dt*a->speed;
 if(a->delay<0.00001f){
  a->delay=0;
  if(a->frame==120){a->looped_once=true;if(was){a->frame=0;a->time=0;a->changed=true;if(!changed(u))return false;}else a->finished=true;}
  else{if(!d->frames[a->frame].read||!isfinite(d->frames[a->frame].source.duration)||d->frames[a->frame].source.duration<=0)return false;
   a->time+=d->frames[a->frame].source.duration;++a->frame;a->changed=true;if(!changed(u))return false;}
  if(a->changed){if(!d->frames[a->frame].read||!isfinite(d->frames[a->frame].source.duration)||d->frames[a->frame].source.duration<=0)return false;
   a->delay=d->frames[a->frame].source.duration;}
 }
 return !d->initialized;
}
#endif
#endif
