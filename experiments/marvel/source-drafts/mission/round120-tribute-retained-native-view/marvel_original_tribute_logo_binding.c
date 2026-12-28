#include "marvel_original_tribute_logo_binding.h"
#if defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_DISC_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_LOGO_SESSION_SOURCE)
#include "marvel_first_logo_retained_scope.h"
#include "marvel_tribute_native_frame_scope.h"
#include "anim.h"
#include <string.h>
static bool fail(MarvelOriginalTributeLogoBinding*s){if(s)s->failed=true;return false;}
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.context==b.context&&a.manager==b.manager&&a.global==b.global;}
static bool base(const MarvelOriginalTributeLogoBinding*s){
 return s&&s->bound&&!s->failed&&s->ctor&&s->ops&&s->disc&&s->disc->boot&&s->session==&s->disc->boot->session&&
  s->animator.source_logo==&s->session->logo&&s->context==s->session->context&&s->session->kind==MARVEL_BOOT_LOGO&&
  s->session->logo.logo==0&&s->session->logo.live&&!s->session->logo.failed&&!s->session->logo.transition_requested;
}
/* Never call R115 worker-only source proof from the joined main thread.
   Same retained actual cache/object/texture and root physical lease. */
static bool retained(void*u,const MarvelProductFrontendDiscProvider*d,const void*object,uint64_t identity,MarvelCookedBytes bytes){
 const MarvelOriginalTributeLogoBinding*s=u;const MarvelOriginalTributeContentSource*c=s?&s->content:NULL;
 if(!base(s)||d!=s->disc||!s->loaded||!c->complete||c->failed||c->locked||c->phase!=MTC_COMPLETE||!c->raw_verified||
    !c->animator.published||!c->animator.read||c->animator.failed||!c->animator.data.read||c->animator.data.failed||c->animator.data.initialized||
    c->context!=s->context||c->ticket!=s->ticket||c->disc!=d||c->process!=d->process||c->renderer!=s->renderer||
    c->animator.data.identity!=identity||object!=&c->animator.data||bytes.data!=c->decoded_source.data||bytes.size!=1061||
    c->decoded_source.size!=bytes.size||c->animator.data.decoded.data!=bytes.data||c->animator.data.decoded.size!=bytes.size||
    s->animator.data!=object||!s->animator.done||s->animator.failed||!s->tick.positioned||s->tick.data!=object||s->tick.failed)return false;
 const MarvelProductRegisteredLogoContent*z=&d->logo_source;MarvelProductContextSnapshot q={0};
 const MarvelStage01NativeBootContextInfo*info=d->boot->registry.current;
 if(!info||!info->registered||info->retired||info->base_uninit||info->actual_source_object!=&s->session->logo||
    info->id!=s->context||info->ticket!=s->ticket||!same(c->manager,z->consumer)||c->manager.global||
    !marvel_product_context_state_read(&d->process->source_context_state,&q)||q.serializing||q.context!=s->context||q.ticket!=s->ticket||q.kind!=MARVEL_BOOT_LOGO)return false;
 bool loader=q.worker_alive&&marvel_stage01_native_boot_load_on_worker((void*)&d->boot->worker,c->worker,&d->boot->worker.request);
 if(!marvel_first_logo_retained_scope(q.worker_alive,q.worker,c->worker,loader,z->inflight==marvel_source_original_logos,z->inflight!=NULL,z->next,SDL_ThreadID()==d->process->thread,info->loaded))return false;
 const MarvelOriginalTributeTextureSource*t=&c->texture;const MarvelTributeTextureObject*x=&t->texture;
 const MarvelSourceObjectCacheItem*anim=NULL,*tex=NULL;
 if(!t->complete||t->failed||t->locked||t->phase!=MTT_DONE||t->animation!=&c->animator||t->disc!=d||t->typed!=c->cache||
    !c->cache||!c->item||!t->item||c->cache->stack.count!=2||c->cache->loaded.count!=2||c->cache->manager!=c->manager.manager||
    c->cache->stack.rows[0]!=c->item||c->cache->stack.rows[1]!=t->item||c->item->parent||t->item->parent!=c->item||
    c->item->children.count!=1||c->item->children.rows[0]!=t->item||
    !marvel_source_object_cache_lookup(c->cache,"animations/global/tribute/tribute",&anim)||anim!=c->item||anim->object!=object||anim->object_identity!=identity||
    !marvel_source_object_cache_lookup(c->cache,"animations/global/tribute/tributetexture",&tex)||tex!=t->item||tex->object!=x||tex->object_identity!=x->identity||
    !t->fna_cache||t->fna_cache->manager!=c->manager.manager||!marvel_source_fna_owns(t->fna_cache,"Animations\\Global\\Tribute\\TributeTexture",x,x->identity,MFNA_TEXTURE2D)||
    c->animator.data.texture_count!=1||c->animator.data.textures[0]!=x||!x->registered||!x->constructed||!x->uploaded||x->disposed||
    !x->identity||!x->weak_identity||!x->resource||!x->lease||!x->native.data||x->native.width!=512||x->native.height!=512||
    x->native.fmt!=GPU_RGBA8||x->native.size!=1048576||x->width!=387||x->height!=339||x->level_count!=1||x->format||
    !x->graphics_resource.self_reference||x->graphics_resource.self_reference->identity!=x->weak_identity)return false;
 return s->ops->owns_actual_retained(s->ops->ctx,s,loader);
}
static bool disc_load(void*u,MarvelProductFrontendDiscProvider*d,uint64_t context,uint64_t ticket,const void**object,uint64_t*identity,MarvelCookedBytes*bytes){
 MarvelOriginalTributeLogoBinding*s=u;
 if(!base(s)||s->loaded||!s->session->source_load_inflight||d!=s->disc||context!=s->context||ticket!=s->ticket||
    !d->logo_source.first_loading||d->logo_source.inflight!=marvel_source_original_logos||!object||*object||!identity||*identity||!bytes||bytes->data||bytes->size)return fail(s);
 const char*k=marvel_source_original_logos[0].path;MarvelCookedBytes path={(const uint8_t*)k,strlen(k)};
 if(!marvel_original_logo_animator_load_tribute(&s->animator,&s->content,s->content_ops,d,s->binary,s->renderer,path)||
    !marvel_original_tribute_logo_position(&s->tick,s->tick_ops,&s->session->logo,&s->animator))return fail(s);
 if(!marvel_original_tribute_content_owns_source(&s->content,bytes))return fail(s);
 *object=&s->content.animator.data;*identity=s->content.animator.data.identity;s->loaded=true;return true;
}
static bool session_load(void*u,MarvelStage01NativeBootSession*b,uint64_t id,const MarvelSourceLogoInfo*l){
 MarvelOriginalTributeLogoBinding*s=u;return (base(s)&&b==s->session&&id==s->context&&b->source_load_inflight&&
  l==marvel_source_original_logos&&marvel_stage01_native_logo_visual_load(b->logo_visual,id,l,0)&&s->loaded)||fail(s);
}
static bool session_tick(void*u,MarvelStage01NativeBootSession*b,uint64_t id,uint64_t fixed,float dt){
 MarvelOriginalTributeLogoBinding*s=u;return (base(s)&&s->loaded&&b==s->session&&id==s->context&&b->source_tick_inflight&&
  fixed==b->last_visit&&marvel_original_tribute_logo_tick(&s->tick,fixed,dt))||fail(s);
}
static bool session_draw_prefix(void*u,MarvelStage01NativeBootSession*b,uint64_t id){
 MarvelOriginalTributeLogoBinding*s=u;return (base(s)&&s->loaded&&b==s->session&&id==s->context&&b->source_draw_inflight&&
    s->ops->visit_actual_draw_prefix(s->ops->ctx,s))||fail(s);
}
static bool session_draw(void*u,MarvelStage01NativeBootSession*b,uint64_t id){
 MarvelOriginalTributeLogoBinding*s=u;
 if(!base(s)||!s->loaded||b!=s->session||id!=s->context||!b->source_draw_inflight||!s->ops->owns_actual_draw(s->ops->ctx,s))return fail(s);
 MarvelStage01NativeLogoVisual*v=b->logo_visual;const MarvelFrontendAnimLease*l=v?&v->animation:NULL;uint32_t frame=0;
 if(!v||!v->prepared||v->failed||!v->product||!v->animated_owned||v->static_visible||v->loads!=1||v->current!=marvel_source_original_logos||
    !l||!l->view||!l->view->hdr||!l->view->anims||!l->resource||!l->lease||l->texture_variant||l->palette||
    !marvel_tribute_native_frame_scope(l->view->hdr->animCount,l->view->hdr->frameCount,l->view->hdr->msgCount,
      l->view->anims[0].firstFrame,l->view->anims[0].frameCount,s->animator.frame,&frame)||
    !v->product->owns(v->product->ctx,v->animation_key,l)||!s->ops->owns_actual_derived(s->ops->ctx,s,l)||
    !v->product->prepare_clip(v->product->ctx,l,0)||s->animator.frame<0||s->animator.frame>=21||
    !s->animator.visible||s->animator.x!=112||s->animator.y!=95||s->animator.scale!=1)return fail(s);
 /* No second Animator.Tick or native time. Genuine original source frame
    index after R117 exact source updates and derived frame map proof. */
 animDrawFrameColored(l->view,l->texture_variant,frame,s->animator.x,s->animator.y,0,false,-1,0xffffffffu);
 ++v->draws;return true;
}
bool marvel_original_tribute_logo_binding_ctor(MarvelOriginalTributeLogoBinding*s,const MarvelLogoAnimatorOps*o,MarvelSourceLogoOwner*logo,uint64_t identity){
 if(!s||s->ctor||s->bound||s->failed||!marvel_original_logo_animator_ctor(&s->animator,o,logo,identity))return false;
 s->ctor=true;return true;
}
bool marvel_original_tribute_logo_binding_bind(MarvelOriginalTributeLogoBinding*s,const MarvelOriginalTributeLogoBindingOps*o,const MarvelOriginalTributeContentOps*co,const MarvelOriginalTributeTickOps*to,MarvelProductFrontendDiscProvider*d,MarvelStage01NativeBootSession*b,MarvelOriginalBinaryReaders*binary,const struct MarvelProductBootRenderer*r,uint64_t id,uint64_t ticket){
 if(!s||!s->ctor||s->bound||s->failed||!o||!o->owns_actual_retained||!o->owns_actual_derived||!o->visit_actual_draw_prefix||!o->owns_actual_draw||!co||!to||!d||!d->boot||
    b!=&d->boot->session||s->animator.source_logo!=&b->logo||!binary||!r||!id||!ticket||b->context||
    d->logo_source.consumer.context!=id||d->logo_source.ticket!=ticket)return false;
 s->ops=o;s->content_ops=co;s->tick_ops=to;s->disc=d;s->session=b;s->binary=binary;s->renderer=r;s->context=id;s->ticket=ticket;
 s->disc_ops=(MarvelProductFirstLogoSourceOps){s,disc_load,retained};s->session_ops=(MarvelStage01NativeBootLogoSourceOps){s,session_load,session_tick,session_draw_prefix,session_draw};
 if(!marvel_product_frontend_disc_bind_first_logo_source(d,&s->disc_ops,id,ticket)||!marvel_stage01_native_boot_session_bind_logo_source(b,&s->session_ops))return fail(s);
 s->bound=true;return true;
}
#endif
