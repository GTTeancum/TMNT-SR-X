#include "marvel_original_logo_animator_state.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <math.h>
static bool step(MarvelOriginalLogoAnimatorState*a,MarvelLogoAnimatorPhase p){
 if(!a||!a->ops||!a->identity||!a->source_logo||a->failed||a->done)return false;
 a->phase=p;
 if(!a->ops->owns_actual_call(a->ops->ctx,a,p)){a->failed=true;return false;}return true;
}
static bool reject(MarvelOriginalLogoAnimatorState*a){if(a)a->failed=true;return false;}
bool marvel_original_logo_animator_ctor(MarvelOriginalLogoAnimatorState*a,const MarvelLogoAnimatorOps*o,const void*logo,uint64_t identity){
 if(!a||a->identity||a->ctor||a->failed||!logo||!identity||!o||!o->owns_actual_call||!o->read_actual_debug_enabled||!o->read_actual_scene_active||!o->read_actual_editor)return false;
 *a=(MarvelOriginalLogoAnimatorState){.ops=o,.identity=identity,.source_logo=logo};
 if(!step(a,MLA_CTOR))return false;
 /* #16808, CLR zero before ctor. No AudioMessageEnabled=true or Animator.Init. */
 static const uint8_t empty[1]={0};
 a->blink_original_color=UINT32_MAX;a->path=(MarvelCookedBytes){empty,0};a->animation_messages=true;
 a->speed=1;a->visible=true;a->anim_color=UINT32_MAX;a->visible_on_screen=true;a->audible_on_screen=true;a->scale=1;
 a->ctor=true;return true;
}
bool marvel_original_logo_animator_begin_path(MarvelOriginalLogoAnimatorState*a,MarvelCookedBytes path){
 if(!a||!a->ctor||a->phase!=MLA_CTOR||a->data||a->path.size||!marvel_cooked_string_equals(path,"Animations\\Global\\Tribute\\Tribute")||!step(a,MLA_PATH))return reject(a);
 /* #16842 stores prior AudioMessageEnabled, then false, then exact source path. */
 a->old_audio_messages=a->audio_messages;a->audio_messages=false;a->path=path;
 return true;
}
static bool debug_disabled(MarvelOriginalLogoAnimatorState*a,MarvelLogoAnimatorPhase p){
 bool enabled=true;if(!step(a,p)||!a->ops->read_actual_debug_enabled(a->ops->ctx,a,&enabled)||enabled)return reject(a);
 ++a->debug_reads;return true;
}
static bool set_id_zero(MarvelOriginalLogoAnimatorState*a){
 const MarvelTributeSourceAnimator*d=a->data;
 if(!d||!d->read||d->initialized||d->failed||d->frame_count!=21||d->meta.clips!=1||!d->frames[0].read||!d->clip_read)return reject(a);
 /* #16854 setter always sets Paused=false, Visible=true before first DebugSettings. */
 a->paused=false;a->visible=true;if(!debug_disabled(a,MLA_DEBUG_FIRST))return false;
 if(a->animation_id==0)return true; /* original #1834 repeat has no frame/message restart */
 if(a->animation_id!=-1||!isfinite(d->frames[0].source.duration)||d->frames[0].source.duration<=0)return reject(a);
 a->animation_id=0;a->reversed=false;a->frame=0;a->looped_once=false;a->looping_sound=NULL;a->time=0;a->finished=false;
 a->cycle_last=d->clip.cycle_last;a->freeze_allowed=d->clip.freeze_allowed_only;a->loop_frame=d->clip.loop_frame;
 a->delay=d->frames[0].source.duration;
 /* #16887 sets true, gets CurrentFrame twice, #16902 gates. Original
    first source Logo expected actual Scene2d.Active null; no source claim
    if this is a different occurrence. No invented Scene or disabled gate. */
 a->changed=true;
 if(a->animation_messages){
  const void*active=NULL;bool editor=true;
  if(!step(a,MLA_FRAME_ACTIVE)||!a->ops->read_actual_scene_active(a->ops->ctx,a,&active)||active)return reject(a);
  ++a->active_reads;
  if(!step(a,MLA_FRAME_EDITOR)||!a->ops->read_actual_editor(a->ops->ctx,a,&editor)||editor)return reject(a);
  ++a->editor_reads;
  /* Exact R113 read admits zero frame messages only, including frame0. */
  ++a->message_lists;
 }
 return debug_disabled(a,MLA_DEBUG_SECOND);
}
bool marvel_original_logo_animator_finish_path(MarvelOriginalLogoAnimatorState*a,const MarvelTributeSourceAnimator*d){
 if(!a||!a->ctor||a->phase!=MLA_PATH||a->data||!d||!d->read||d->failed||d->initialized||!d->identity||
    d->frame_count!=21||d->meta.clips!=1||d->texture_count!=1||!d->textures[0]||d->meta.shader_palette.size||
    !step(a,MLA_DATA))return reject(a);
 /* #16901 backing write only; never calls Animator2dData.Init. Force
    true sets _currentAnimationID=-1 then source setter with clamped 0. */
 a->data=d;a->frame=0;a->time=0;
 if(a->animation_id!=0)return reject(a);
 a->animation_id=-1;if(!set_id_zero(a))return false;
 /* #16863 literal zero, #16860 range check on actual one Textures;
    #16867 returns zero with null shader palette, #16866 no write. */
 a->texture_id=0;a->delay=0;a->finished=false;
 if(!step(a,MLA_DELEGATE)||a->animation_data_changed)return reject(a);
 if(!step(a,MLA_AUDIO_RESTORE))return false;a->audio_messages=a->old_audio_messages;
 /* Game.exe #1834 calls explicit CurrentAnimationID(0) AFTER path setter. */
 if(!step(a,MLA_EXPLICIT_ID)||!set_id_zero(a)||!step(a,MLA_COMPLETE)||d->initialized)return reject(a);
 a->done=true;return true;
}
#endif
#if defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_TEXTURE_SOURCE)
bool marvel_original_logo_animator_load_tribute(MarvelOriginalLogoAnimatorState*a,MarvelOriginalTributeContentSource*s,const MarvelOriginalTributeContentOps*o,MarvelProductFrontendDiscProvider*d,MarvelOriginalBinaryReaders*b,const struct MarvelProductBootRenderer*r,MarvelCookedBytes path){
 if(!a||!d||!d->boot||a->source_logo!=&d->boot->session.logo||
    !marvel_original_logo_animator_begin_path(a,path)||
    !marvel_original_tribute_content_load(s,o,d,b,r))return reject(a);
 MarvelCookedBytes bytes={0};
 if(!marvel_original_tribute_content_owns_source(s,&bytes)||bytes.data!=s->animator.data.decoded.data||
    bytes.size!=s->animator.data.decoded.size)return reject(a);
 return marvel_original_logo_animator_finish_path(a,&s->animator.data);
}
#endif
