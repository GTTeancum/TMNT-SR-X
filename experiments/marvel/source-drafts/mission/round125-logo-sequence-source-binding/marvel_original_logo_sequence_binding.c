#include "marvel_original_logo_sequence_binding.h"
#if defined(TMNX_MARVEL_DOTEMU_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE)
#include "anim.h"
#include "marvel_stage01_product_boot_renderer.h"
#include <string.h>
static bool fail(MarvelOriginalLogoSequenceBinding*s){if(s)s->failed=true;return false;}
static bool current(const MarvelOriginalLogoSequenceBinding*s,const MarvelProductFrontendDiscProvider*p){
 const MarvelOriginalTributeLogoBinding*f=s?s->first:NULL;
 return s&&s->prepared&&!s->failed&&s->ops&&f&&f->bound&&!f->failed&&p&&p==f->disc&&p->boot&&f->session==&p->boot->session&&
  f->session->kind==MARVEL_BOOT_LOGO&&f->session->context==f->context&&f->session->logo.live&&!f->session->logo.failed&&
  f->session->logo.logo<3&&f->animator.identity&&f->animator.source_logo==&f->session->logo;
}
static bool same_lease(const MarvelFrontendAnimLease*a,const MarvelFrontendAnimLease*b){
 return a&&b&&a->view&&a->lease&&a->view==b->view&&a->lease==b->lease&&a->resource==b->resource&&
    a->source_generation==b->source_generation&&a->texture_variant==b->texture_variant&&a->palette==b->palette;
}
static bool second_retained(void*u,const MarvelProductFrontendDiscProvider*p,const void*object,uint64_t identity,MarvelCookedBytes bytes){
 const MarvelOriginalLogoSequenceBinding*s=u;const MarvelOriginalDotemuContentSource*d=s?&s->second:NULL;
 if(!current(s,p)||!d->complete||d->failed||!d->published||d->locked||object!=&d->data||identity!=d->data.identity||
    bytes.data!=d->source.data||bytes.size!=5673||d->source.size!=bytes.size||!d->data.read||d->data.initialized||
    s->first->animator.dotemu_data!=object||s->first->animator.data||!d->plain_texture||!d->plain_identity||
    d->data.texture_count!=1||d->data.textures[0]!=d->plain_texture||d->cache!=s->first->content.cache)return false;
 const MarvelSourceObjectCacheItem*anim=NULL,*tex=NULL;
 if(!marvel_source_object_cache_lookup(d->cache,"animations/global/dotemu/dotemu",&anim)||anim!=d->item||anim->object!=object||anim->object_identity!=identity||
    !marvel_source_object_cache_lookup(d->cache,"animations/global/dotemu/dotemutexture",&tex)||!tex||tex->parent!=anim||
    tex->object!=d->plain_texture||tex->object_identity!=d->plain_identity||
    !marvel_source_fna_owns(s->first->content.texture.fna_cache,"Animations\\Global\\Dotemu\\DotemuTexture",d->plain_texture,d->plain_identity,MFNA_TEXTURE2D))return false;
 return s->ops->owns_actual_second_retained(s->ops->ctx,s);
}
static bool previous_retained(void*u,const MarvelProductFrontendDiscProvider*p,const void*object,uint64_t id,MarvelCookedBytes bytes,const MarvelFrontendAnimLease*l){
 const MarvelOriginalLogoSequenceBinding*s=u;const MarvelOriginalTributeLogoBinding*f=s?s->first:NULL;
 if(!current(s,p)||!s->second.complete||!f->content.complete||f->content.failed||f->content.animator.data.initialized||
    object!=&f->content.animator.data||id!=f->content.animator.data.identity||bytes.data!=f->content.decoded_source.data||bytes.size!=1061||
    f->animator.data||f->animator.dotemu_data!=&s->second.data||!f->session->logo_visual||
    !same_lease(l,&f->session->logo_visual->animation)||f->session->logo.logo!=1||!f->session->source_load_inflight)return false;
 uint64_t completed=0;
 const MarvelProductBootRenderer*r=f->renderer;
 if(!r||r->boot!=p->boot||r->in_frame||!marvel_product_boot_renderer_read_completed_frame((void*)r,&completed)||!completed||
    r->completed_context!=f->context||r->completed_frame!=completed||r->last_rendered_current_context!=f->context||
    !r->last_rendered_current_frame||r->last_rendered_current_frame>completed)return false;
 const MarvelSourceObjectCacheItem*old=NULL;
 if(!marvel_source_object_cache_lookup(f->content.cache,"animations/global/tribute/tribute",&old)||old!=f->content.item||old->object!=object||old->object_identity!=id||
    !marvel_source_fna_owns(f->content.texture.fna_cache,"Animations\\Global\\Tribute\\TributeTexture",&f->content.texture.texture,f->content.texture.texture.identity,MFNA_TEXTURE2D))return false;
 return s->ops->owns_actual_previous(s->ops->ctx,s,l);
}
static bool third_retained(void*u,const MarvelProductFrontendDiscProvider*p,const void*object,uint64_t id){
 const MarvelOriginalLogoSequenceBinding*s=u;const MarvelOriginalFmodLogoSource*t=s?&s->third:NULL;
 if(!current(s,p)||!t->loaded||t->failed||!object||object!=t->current_texture||id!=t->texture_identity||s->first->animator.visible)return false;
 const MarvelSourceObjectCacheItem*tex=NULL;
 return marvel_source_object_cache_lookup(s->second.cache,"global/logos/fmod-logo",&tex)&&tex&&tex->object==object&&tex->object_identity==id&&
   marvel_source_fna_owns(s->first->content.texture.fna_cache,"Global\\Logos\\fmod-logo",object,id,MFNA_TEXTURE2D)&&s->ops->owns_actual_static(s->ops->ctx,s);
}
static bool second_load(void*u,MarvelProductFrontendDiscProvider*p,uint64_t context,uint64_t ticket,const void**object,uint64_t*id,MarvelCookedBytes*bytes){
 MarvelOriginalLogoSequenceBinding*s=u;MarvelOriginalTributeLogoBinding*f=s?s->first:NULL;
 if(!current(s,p)||!f->session->source_load_inflight||f->session->logo.logo!=1||context!=f->context||ticket!=f->ticket||
    !object||*object||!id||*id||!bytes||bytes->data||bytes->size||!p->logo_source.later_loading)return fail(s);
 if(!marvel_original_dotemu_content_load(&s->second,s->second_ops,f,f->session->last_visit)||
    !marvel_original_fmod_logo_prepare(&s->third,s->third_ops,&s->second))return fail(s);
 *object=&s->second.data;*id=s->second.data.identity;*bytes=s->second.source;return true;
}
static bool third_load(void*u,MarvelProductFrontendDiscProvider*p,uint64_t context,uint64_t ticket,const void**object,uint64_t*id){
 MarvelOriginalLogoSequenceBinding*s=u;MarvelOriginalTributeLogoBinding*f=s?s->first:NULL;
 if(!current(s,p)||!f->session->source_load_inflight||f->session->logo.logo!=2||context!=f->context||ticket!=f->ticket||
    !object||*object||!id||*id||!p->logo_source.later_loading||!marvel_original_fmod_logo_load(&s->third,f->session->last_visit))return fail(s);
 *object=s->third.current_texture;*id=s->third.texture_identity;return true;
}
static bool first_load(void*u,MarvelStage01NativeBootSession*b,uint64_t id,const MarvelSourceLogoInfo*l){
 MarvelOriginalLogoSequenceBinding*s=u;return s->original_session.load_first(s->original_session.ctx,b,id,l);
}
static bool first_tick(void*u,MarvelStage01NativeBootSession*b,uint64_t id,uint64_t fixed,float dt){
 MarvelOriginalLogoSequenceBinding*s=u;return s->original_session.tick_first(s->original_session.ctx,b,id,fixed,dt);
}
static bool first_draw(void*u,MarvelStage01NativeBootSession*b,uint64_t id){
 MarvelOriginalLogoSequenceBinding*s=u;return s->original_session.draw_first(s->original_session.ctx,b,id);
}
static bool later_load(void*u,MarvelStage01NativeBootSession*b,uint64_t id,const MarvelSourceLogoInfo*l,int animation){
 MarvelOriginalLogoSequenceBinding*s=u;MarvelOriginalTributeLogoBinding*f=s?s->first:NULL;MarvelProductFrontendDiscProvider*p=f?f->disc:NULL;
 if(!current(s,p)||b!=f->session||id!=f->context||!b->source_load_inflight||b->logo.logo<1||b->logo.logo>2||
    l!=marvel_source_original_logos+b->logo.logo||animation!=(l->animated?0:-1))return fail(s);
 MarvelStage01NativeLogoVisual*v=b->logo_visual;unsigned ordinal=b->logo.logo;
 if(!v||!v->prepared||v->failed||v->loads!=ordinal||v->current!=l-1||!v->product||!v->animated_owned||v->static_visible||
    v->product!=&p->logo_source.animation||!v->product->begin_load(v->product->ctx,id,l,ordinal))return fail(s);
 bool ok=false;
 if(ordinal==1){
  MarvelCookedBytes key={(const uint8_t*)l->path,strlen(l->path)};MarvelFrontendAnimLease next={0};
  if(!s->second.complete||!v->product->acquire(v->product->ctx,key,&next)||!next.view||!next.lease||
     !s->ops->owns_actual_second_derived(s->ops->ctx,s,&next)||!v->product->owns(v->product->ctx,key,&next)||
     !marvel_product_frontend_disc_release_previous_logo_view(p,&v->animation))goto done;
  /* Native view holder only; actual same logical Animator has already
     replaced Data and source Position. Never animatorSetData/Init/Tick. */
  v->animation=next;v->animation_key=key;v->animator.set=next.view;v->animator.anim=0;v->animator.visible=true;v->animator.paused=false;
 }else{
  if(!s->third.loaded||!s->ops->owns_actual_static(s->ops->ctx,s))goto done;
  /* Retain real Dotemu derived view until source retirement, hidden. */
  v->animator.visible=false;v->static_visible=true;
 }
 v->current=l;++v->loads;ok=true;
done:
 if(!v->product->end_load(v->product->ctx,id,l,ordinal,ok))ok=false;
 return ok||fail(s);
}
static bool later_tick(void*u,MarvelStage01NativeBootSession*b,uint64_t id,uint64_t fixed,float dt){
 MarvelOriginalLogoSequenceBinding*s=u;MarvelOriginalTributeLogoBinding*f=s?s->first:NULL;
 return (current(s,f?f->disc:NULL)&&b==f->session&&id==f->context&&b->source_tick_inflight&&fixed==b->last_visit&&
    marvel_original_dotemu_logo_tick(&s->third,fixed,dt))||fail(s);
}
static bool draw_prefix(void*u,MarvelStage01NativeBootSession*b,uint64_t id){
 MarvelOriginalLogoSequenceBinding*s=u;MarvelOriginalTributeLogoBinding*f=s?s->first:NULL;
 if(!current(s,f?f->disc:NULL)||b!=f->session||id!=f->context||!b->source_draw_inflight)return fail(s);
 return (!b->logo.logo?s->original_session.draw_prefix(s->original_session.ctx,b,id):s->ops->visit_actual_draw_prefix(s->ops->ctx,s))||fail(s);
}
static bool later_draw(void*u,MarvelStage01NativeBootSession*b,uint64_t id){
 MarvelOriginalLogoSequenceBinding*s=u;MarvelOriginalTributeLogoBinding*f=s?s->first:NULL;
 if(!current(s,f?f->disc:NULL)||b!=f->session||id!=f->context||!b->source_draw_inflight||!s->ops->owns_actual_draw(s->ops->ctx,s))return fail(s);
 MarvelStage01NativeLogoVisual*v=b->logo_visual;
 if(!v||!v->prepared||v->failed||v->loads!=b->logo.logo+1||v->current!=marvel_source_original_logos+b->logo.logo)return fail(s);
 if(b->logo.logo==2){
  if(!v->static_visible||f->animator.visible||!s->third.loaded||!s->ops->owns_actual_static(s->ops->ctx,s)||
     !s->ops->draw_actual_static_hd(s->ops->ctx,s))return fail(s);
 }else{
  const MarvelFrontendAnimLease*l=&v->animation;
  if(!f->animator.visible||v->static_visible||!v->animated_owned||!v->product||!l->view||!l->view->hdr||!l->view->anims||
     l->view->hdr->animCount!=1||l->view->hdr->frameCount!=121||l->view->hdr->msgCount||
     l->view->anims[0].firstFrame||l->view->anims[0].frameCount!=121||l->texture_variant||l->palette||
     f->animator.frame<0||f->animator.frame>=121||f->animator.x!=145||f->animator.y!=23||f->animator.scale!=1||
     !v->product->owns(v->product->ctx,v->animation_key,l)||!s->ops->owns_actual_second_derived(s->ops->ctx,s,l)||
     !v->product->prepare_clip(v->product->ctx,l,0))return fail(s);
  animDrawFrameColored(l->view,l->texture_variant,(uint32_t)f->animator.frame,f->animator.x,f->animator.y,0,false,-1,0xffffffffu);
 }
 ++v->draws;return true;
}
bool marvel_original_logo_sequence_bind(MarvelOriginalLogoSequenceBinding*s,const MarvelOriginalLogoSequenceOps*o,const MarvelOriginalDotemuContentOps*d,const MarvelOriginalFmodLogoOps*t,MarvelOriginalTributeLogoBinding*f){
 if(!s||s->prepared||s->failed||!o||!o->owns_actual_second_retained||!o->owns_actual_previous||!o->owns_actual_second_derived||
    !o->owns_actual_static||!o->visit_actual_draw_prefix||!o->owns_actual_draw||!o->draw_actual_static_hd||!d||!t||!f||!f->bound||f->loaded||
    f->failed||!f->disc||!f->session||f->session->context||f->session->logo_source!=&f->session_ops||
    f->session_ops.ctx!=f||!f->session_ops.load_first||!f->session_ops.tick_first||!f->session_ops.draw_first||!f->session_ops.draw_prefix)return false;
 *s=(MarvelOriginalLogoSequenceBinding){.ops=o,.second_ops=d,.third_ops=t,.first=f,.original_session=f->session_ops};
 s->later_disc=(MarvelProductLaterLogoSourceOps){s,second_load,third_load,second_retained,third_retained,previous_retained};
 if(!marvel_product_frontend_disc_bind_later_logo_source(f->disc,&s->later_disc))return fail(s);
 f->session_ops=(MarvelStage01NativeBootLogoSourceOps){.ctx=s,.load_first=first_load,.tick_first=first_tick,.draw_prefix=draw_prefix,.draw_first=first_draw,.load_later=later_load,.tick_later=later_tick,.draw_later=later_draw};
 s->prepared=true;return true;
}
#endif
