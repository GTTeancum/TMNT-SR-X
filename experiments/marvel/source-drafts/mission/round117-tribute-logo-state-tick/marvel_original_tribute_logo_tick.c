#include "marvel_original_tribute_logo_tick.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <math.h>
static bool fail(MarvelOriginalTributeLogoTick*t){if(t)t->failed=true;return false;}
static bool phase(MarvelOriginalTributeLogoTick*t,MarvelOriginalTributeTickPhase p,uint64_t visit,float dt){
 t->phase=p;return t->ops->owns_actual_visit(t->ops->ctx,t,p,visit,dt)||fail(t);
}
static bool valid(const MarvelOriginalTributeLogoTick*t){
 const MarvelOriginalLogoAnimatorState*a=t?t->animator:NULL;const MarvelTributeSourceAnimator*d=a?a->data:NULL;
 return t&&!t->failed&&t->ops&&t->logo&&t->logo->live&&!t->logo->failed&&!t->logo->logo&&!t->logo->transition_requested&&
   a&&a->source_logo==t->logo&&a->ctor&&a->done&&!a->failed&&a->data==t->data&&a->identity&&d&&d->read&&
   !d->initialized&&!d->failed&&d->frame_count==21&&d->meta.clips==1&&d->texture_count==1&&d->textures[0]&&
   a->animation_id==0&&a->frame>=0&&a->frame<21&&a->cycle_last&&!a->reversed&&a->loop_frame==0&&
   !a->freeze_allowed&&!a->looping_sound&&!a->paused&&!a->blinking&&a->speed==1.f&&a->scale==1.f;
}
bool marvel_original_tribute_logo_position(MarvelOriginalTributeLogoTick*t,const MarvelOriginalTributeTickOps*o,MarvelSourceLogoOwner*l,MarvelOriginalLogoAnimatorState*a){
 if(!t||t->positioned||t->failed||t->ops||!o||!o->owns_actual_visit||!o->read_actual_scene_active||!o->read_actual_editor||!l||!a)return false;
 *t=(MarvelOriginalTributeLogoTick){.ops=o,.logo=l,.animator=a,.data=a->data};
 if(!valid(t)||a->x!=0||a->y!=0||!phase(t,MTL_POSITION,0,0))return fail(t);
 /* #1834 SetPosition(Vector2) -> #16904 -> #16892 literal Position2D store.
    Authored row first _logoPos is read from the actual static table. There
    is NO SetScale in this branch; scale remains source constructor1. */
 const MarvelSourceLogoInfo*row=marvel_source_original_logos;
 if(!row->animated||row->position[0]!=112||row->position[1]!=95||row->scale!=1||row->duration!=5)return fail(t);
 a->x=row->position[0];a->y=row->position[1];t->positioned=true;return true;
}
static bool newframe(MarvelOriginalTributeLogoTick*t,uint64_t visit,float dt){
 MarvelOriginalLogoAnimatorState*a=t->animator;
 a->changed=true;
 if(a->animation_messages){
  const void*active=NULL;bool editor=true;
  if(!phase(t,MTL_FRAME_ACTIVE,visit,dt)||!t->ops->read_actual_scene_active(t->ops->ctx,t,&active)||active)return fail(t);
  ++a->active_reads;
  if(!phase(t,MTL_FRAME_EDITOR,visit,dt)||!t->ops->read_actual_editor(t->ops->ctx,t,&editor)||editor)return fail(t);
  ++a->editor_reads;++a->message_lists;++t->frame_gates;
 }
 return true;
}
bool marvel_original_tribute_logo_tick(MarvelOriginalTributeLogoTick*t,uint64_t fixed,float dt){
 if(!valid(t)||!t->positioned||t->inflight||!fixed||fixed<=t->last_fixed||!isfinite(dt)||dt<0||
    t->animator->x!=112||t->animator->y!=95||!phase(t,MTL_TICK,fixed,dt))return fail(t);
 t->inflight=true;t->current_fixed=fixed;
 MarvelOriginalLogoAnimatorState*a=t->animator;const MarvelTributeSourceAnimator*d=t->data;
 /* #16914 BlinkType initial None, then HasJustChangedFrame=false.
    This narrowly scoped Logo has no pause/reverse/blink/looping sound.
    Source data never Init on this path. */
 a->changed=false;bool previously_finished=a->finished;a->finished=false;
 a->delay-=dt*a->speed;
 if(a->delay<0.00001f){
  a->delay=0;
  if(a->frame==20){
   /* CycleOnLastFrame original true: final frame first marks Finished;
      next actual Tick sees prior Finished and loops to LoopFrame0. */
   a->looped_once=true;
   if(previously_finished){
    a->frame=a->loop_frame;a->time=0;
    if(!newframe(t,fixed,dt))goto bad;
   }else a->finished=true;
  }else{
   if(!d->frames[a->frame].read||!isfinite(d->frames[a->frame].source.duration)||d->frames[a->frame].source.duration<=0)goto bad;
   a->time+=d->frames[a->frame].source.duration;++a->frame;
   if(!newframe(t,fixed,dt))goto bad;
  }
  if(a->changed){
   if(!d->frames[a->frame].read||!isfinite(d->frames[a->frame].source.duration)||d->frames[a->frame].source.duration<=0)goto bad;
   a->delay=d->frames[a->frame].source.duration;
  }
 }
 if(d->initialized||!phase(t,MTL_TICK_DONE,fixed,dt))goto bad;
 t->last_fixed=fixed;t->current_fixed=0;t->inflight=false;return true;
bad:t->inflight=false;t->current_fixed=0;return fail(t);
}
#endif
