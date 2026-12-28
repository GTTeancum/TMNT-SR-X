#include "marvel_original_fmod_logo_source.h"
#if defined(TMNX_MARVEL_DOTEMU_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE)
#include "marvel_stage01_product_boot_renderer.h"
#include "marvel_dotemu_logical_tick.h"
#include <math.h>
static bool fail(MarvelOriginalFmodLogoSource*s){if(s)s->failed=true;return false;}
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.context==b.context&&a.manager==b.manager&&a.global==b.global;}
static bool current(const MarvelOriginalFmodLogoSource*s,uint64_t fixed){
 const MarvelOriginalDotemuContentSource*d=s?s->second:NULL;const MarvelOriginalTributeLogoBinding*f=d?d->first:NULL;
 const MarvelProductFrontendDiscProvider*p=f?f->disc:NULL;const MarvelStage01NativeBootRuntime*b=p?p->boot:NULL;
 const MarvelStage01NativeBootContextInfo*c=b?b->registry.current:NULL;MarvelProductContextSnapshot q={0};
 return s&&s->prepared&&!s->failed&&s->ops&&d&&d->complete&&!d->failed&&d->published&&f&&f->loaded&&!f->failed&&p&&p->process&&b&&c&&
  f->session==&b->session&&c->registered&&c->loaded&&!c->retired&&!c->base_uninit&&c->kind==MARVEL_BOOT_LOGO&&c->id==f->context&&c->ticket==f->ticket&&
  c->actual_source_object==&f->session->logo&&f->session->logo.live&&!f->session->logo.failed&&!f->session->logo.transition_requested&&
  (f->session->logo.logo==1||f->session->logo.logo==2)&&f->session->last_visit==fixed&&fixed&&
  b->manager.ticking&&!b->manager.worker&&!b->manager.request_pending&&b->manager.current==c->id&&
  SDL_ThreadID()==p->process->thread&&marvel_product_context_state_read(&p->process->source_context_state,&q)&&
  q.context==c->id&&q.ticket==c->ticket&&q.kind==MARVEL_BOOT_LOGO&&!q.worker&&!q.worker_alive&&!q.serializing&&
  q.actual_source_object==c->actual_source_object&&same(d->manager,p->logo_source.consumer)&&
  f->animator.dotemu_data==&d->data&&!f->animator.data&&f->animator.identity&&f->animator.animation_id==0&&
  !d->data.initialized&&d->data.read&&!d->data.failed&&d->data.frame_count==121&&d->data.texture_count==1;
}
static bool visit(MarvelOriginalFmodLogoSource*s,MarvelFmodLogoPhase p,uint64_t fixed,float dt){
 if(!current(s,fixed))return fail(s);s->phase=p;return s->ops->owns_actual_call(s->ops->ctx,s,p,fixed,dt)||fail(s);
}
bool marvel_original_fmod_logo_prepare(MarvelOriginalFmodLogoSource*s,const MarvelOriginalFmodLogoOps*o,MarvelOriginalDotemuContentSource*d){
 if(!s||s->prepared||s->failed||!o||!o->owns_actual_call||!o->owns_actual_cache_history||!o->load_actual_texture||!o->owns_actual_texture||
  !o->read_actual_scene_active||!o->read_actual_editor||!d||!d->complete||d->failed||!d->first)return false;
 *s=(MarvelOriginalFmodLogoSource){.ops=o,.second=d,.prepared=true};return true;
}
bool marvel_original_fmod_logo_load(MarvelOriginalFmodLogoSource*s,uint64_t fixed){
 if(!current(s,fixed)||s->loaded||s->ticking)return fail(s);
 MarvelOriginalDotemuContentSource*d=s->second;MarvelOriginalTributeLogoBinding*f=d->first;MarvelProductFrontendDiscProvider*p=f->disc;
 MarvelOriginalLogoAnimatorState*a=&f->animator;const MarvelSourceLogoInfo*l=marvel_source_original_logos+2;
 if(f->session->logo.logo!=2||p->logo_source.next!=2||p->logo_source.inflight!=l||!a->visible||a->x!=145||a->y!=23||a->scale!=1||
    l->animated||!l->hd||l->position[0]!=0||l->position[1]!=0||l->duration!=2||l->scale!=1||l->can_skip||l->sound[0]||
    !f->renderer||!marvel_product_boot_renderer_owns_texture_update((void*)f->renderer,f->context)||!visit(s,MFL_SELECT,fixed,0))return fail(s);
 MarvelProductContextSnapshot q={0};MarvelSourceObjectCache*g=NULL;const MarvelSourceObjectCacheItem*hit=NULL;
 MarvelProductContentContext global={.manager=p->global_manager,.global=true};
 if(!marvel_product_context_state_read(&p->process->source_context_state,&q)||q.use_global_content||
    !d->cache||d->cache->stack.count!=4||d->cache->loaded.count!=4||d->cache->stack.rows[2]!=d->item||!d->cache->stack.rows[3]||d->cache->stack.rows[3]->object!=d->plain_texture||
    !s->ops->owns_actual_cache_history(s->ops->ctx,s,d->manager,d->cache)||
    !marvel_product_frontend_disc_typed_cache(p,global,&g)||!s->ops->owns_actual_cache_history(s->ops->ctx,s,global,g)||
    !marvel_source_object_cache_lookup(g,"global/logos/fmod-logo",&hit)||hit||
    !marvel_source_object_cache_lookup(d->cache,"global/logos/fmod-logo",&hit)||hit)return fail(s);
 /* #1834 nonanimated branch actual default LoadContent<Texture2D>. The
    genuine source local ContentManager creates exactly one new object;
    no source Animator path/ID/Init call. */
 if(!visit(s,MFL_LOAD,fixed,0)||!s->ops->load_actual_texture(s->ops->ctx,s,&s->current_texture,&s->texture_identity)||
    !s->current_texture||!s->texture_identity||s->current_texture==d->plain_texture||s->texture_identity==d->plain_identity||
    !s->ops->owns_actual_texture(s->ops->ctx,s,s->current_texture,s->texture_identity)||d->cache->stack.count!=5||d->cache->loaded.count!=5)return fail(s);
 const MarvelSourceObjectCacheItem*tex=NULL;
 if(!marvel_source_object_cache_lookup(d->cache,"global/logos/fmod-logo",&tex)||!tex||tex->object!=s->current_texture||tex->object_identity!=s->texture_identity||
    tex->parent!=d->cache->stack.rows[3]||!f->content.texture.fna_cache||
    !marvel_source_fna_owns(f->content.texture.fna_cache,"Global\\Logos\\fmod-logo",s->current_texture,s->texture_identity,MFNA_TEXTURE2D)||
    !visit(s,MFL_VISIBLE,fixed,0))return fail(s);
 /* Actual #1834 _currentLogo now source static texture. Only Animator.Visible
    false; retained Dotemu Animator Data/ID/frame/Delay/color/Position unchanged. */
 a->visible=false;
 if(!visit(s,MFL_COMPLETE,fixed,0))return fail(s);s->loaded=true;return true;
}
typedef struct DotemuTickCall {MarvelOriginalFmodLogoSource*s;uint64_t fixed;float dt;} DotemuTickCall;
static bool changed(void*u){
 DotemuTickCall*c=u;MarvelOriginalFmodLogoSource*s=c->s;uint64_t fixed=c->fixed;float dt=c->dt;
 MarvelOriginalLogoAnimatorState*a=&s->second->first->animator;
 if(a->animation_messages){
  const void*active=NULL;bool editor=true;
  if(!visit(s,MFL_FRAME_ACTIVE,fixed,dt)||!s->ops->read_actual_scene_active(s->ops->ctx,s,&active)||active)return fail(s);++a->active_reads;
  if(!visit(s,MFL_FRAME_EDITOR,fixed,dt)||!s->ops->read_actual_editor(s->ops->ctx,s,&editor)||editor)return fail(s);++a->editor_reads;++a->message_lists;
 }
 return true;
}
bool marvel_original_dotemu_logo_tick(MarvelOriginalFmodLogoSource*s,uint64_t fixed,float dt){
 if(!current(s,fixed)||s->ticking||fixed<=s->last_fixed||!isfinite(dt)||dt<0)return fail(s);
 MarvelOriginalLogoAnimatorState*a=&s->second->first->animator;MarvelDotemuSourceAnimator*d=&s->second->data;
 unsigned index=s->second->first->session->logo.logo;
 if((index==1&&(!a->visible||s->loaded))||(index==2&&(a->visible||!s->loaded))||
    a->frame<0||a->frame>=121||!a->cycle_last||a->reversed||a->paused||a->blinking||a->loop_frame||
    a->looping_sound||a->freeze_allowed||a->speed!=1||!visit(s,MFL_TICK,fixed,dt))return fail(s);
 /* #1832 invokes Animator.Tick even while static Logo's Animator invisible.
    Same original retained state, same #16914 one-frame advance. */
 s->ticking=true;s->current_fixed=fixed;DotemuTickCall call={s,fixed,dt};
 if(!marvel_dotemu_logical_tick(a,d,dt,&call,changed))goto bad;
 if(d->initialized||!visit(s,MFL_TICK_DONE,fixed,dt))goto bad;
 s->last_fixed=fixed;s->current_fixed=0;s->ticking=false;return true;
bad:s->current_fixed=0;s->ticking=false;return fail(s);
}
#endif
