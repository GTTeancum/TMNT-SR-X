#include "marvel_original_tribute_animator_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_source_sha256.h"
#include <math.h>
#include <string.h>
typedef struct Read {MarvelTributeSourceAnimator*a;void*ctx;bool(*newid)(void*,uint64_t*);} Read;
static bool digest(MarvelCookedBytes b){
 static const char sha[]="1eb766c68f1082200af7c4a989bcfaca50953d57f603684597d548fd128c1d81";
 static const char hex[]="0123456789abcdef";uint8_t d[32];
 if(!b.data||b.size!=1061)return false;marvel_source_sha256(b.data,b.size,d);
 for(unsigned i=0;i<32;i++)if(sha[i*2]!=hex[d[i]>>4]||sha[i*2+1]!=hex[d[i]&15])return false;return true;
}
static bool id(Read*r,uint64_t*out){return !*out&&r->newid(r->ctx,out)&&*out;}
static bool ids(Read*r,uint64_t*p,unsigned n){for(unsigned i=0;i<n;i++)if(!id(r,p+i))return false;return true;}
static bool begin_clip(void*u,size_t c){
 Read*r=u;return c==0&&!r->a->clip_identity&&id(r,&r->a->clip_identity)&&id(r,&r->a->frame_list);
}
static bool begin_frame(void*u,size_t c,size_t f){
 Read*r=u;MarvelTributeSourceAnimator*a=r->a;
 if(c||f>=21||!a->clip_identity||f!=a->frame_ctor||f!=a->frame_count)return false;
 MarvelTributeSourceFrame*q=a->frames+f;
 if(!id(r,&q->identity)||!ids(r,q->lists,4)||!ids(r,q->dicts,3))return false;
 ++a->frame_ctor;return true;
}
static bool no_anchor(void*u,size_t c,size_t f,size_t i,MarvelCookedBytes n,float x,float y){(void)u;(void)c;(void)f;(void)i;(void)n;(void)x;(void)y;return false;}
static bool no_box(void*u,size_t c,size_t f,size_t i,bool attack,MarvelCookedRect r,MarvelCookedBytes n){(void)u;(void)c;(void)f;(void)i;(void)attack;(void)r;(void)n;return false;}
static bool no_message(void*u,size_t c,size_t f,size_t i,const MarvelCookedFrameMessage*m){(void)u;(void)c;(void)f;(void)i;(void)m;return false;}
static bool no_palette(void*u,size_t i,MarvelCookedBytes n){(void)u;(void)i;(void)n;return false;}
static bool frame(void*u,size_t c,size_t f,const MarvelCookedFrame*x){
 MarvelTributeSourceAnimator*a=((Read*)u)->a;
 if(c||f>=21||f!=a->frame_count||a->frame_ctor!=f+1||!x||x->texture_id||!isfinite(x->duration)||x->duration<=0||
 !isfinite(x->x)||!isfinite(x->y)||x->atlas_rect.x<0||x->atlas_rect.y<0||x->atlas_rect.w<0||x->atlas_rect.h<0||
 x->atlas_rect.x+x->atlas_rect.w>387||x->atlas_rect.y+x->atlas_rect.h>339)return false;
 a->frames[f].source=*x;a->frames[f].read=true;++a->frame_count;return true;
}
static bool clip(void*u,size_t c,const MarvelCookedClip*x){
 MarvelTributeSourceAnimator*a=((Read*)u)->a;
 if(c||a->clip_read||a->frame_count!=21||!x||!marvel_cooked_string_equals(x->name,"Tributelogo")||x->frame_count!=21||!x->cycle_last||x->loop_frame||x->freeze_allowed_only)return false;
 a->clip=*x;a->clip_read=true;return true;
}
static bool filename(void*u,size_t i,MarvelCookedBytes n){
 MarvelTributeSourceAnimator*a=((Read*)u)->a;
 if(i||a->filename.data||!marvel_cooked_string_equals(n,"TributeTexture"))return false;a->filename=n;return true;
}
bool marvel_tribute_source_animator_read_fields(MarvelTributeSourceAnimator*a,MarvelCookedBytes b,void*u,bool(*newid)(void*,uint64_t*)){
 if(!a||a->identity||a->read||a->failed||!newid||!digest(b))return false;
 Read r={a,u,newid};a->decoded=b;
 /* #16967 actual new Animations/TextureFilenames, source palette flag
    true, PaletteNames/Textures, Path empty, case-insensitive name map.
    Five distinct source collection identities, no source texture loaded. */
 if(!id(&r,&a->identity)||!ids(&r,a->collections,2))goto failed;
 a->shader_palette_enabled=true;
 if(!ids(&r,a->collections+2,2))goto failed;
 static const uint8_t empty[]={0};a->path=(MarvelCookedBytes){empty,0};
 if(!id(&r,&a->collections[4]))goto failed;
 MarvelCookedAnimatorOps o={.ctx=&r,.anchor=no_anchor,.hitbox=no_box,.message=no_message,.frame=frame,.clip=clip,.palette=no_palette,.texture=filename};
 MarvelCookedAnimatorCtorOps c={.ctx=&r,.begin_clip=begin_clip,.begin_frame=begin_frame};
 if(!marvel_cooked_animator_constructed(b,&o,&c,&a->meta)||!a->clip_read||a->frame_count!=21||
    a->meta.clips!=1||a->meta.texture_count!=1||a->meta.base_texture_count!=1||a->meta.palette_count||
    a->meta.shader_palette.size||!a->filename.data||a->textures[0]||a->texture_count||a->initialized)goto failed;
 a->read=true;return true;
failed:a->failed=true;return false;
}
#endif
#if defined(TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT) && defined(TMNX_MARVEL_BINARY_READER_SOURCE)
static bool live(const MarvelOriginalTributeAnimatorSource*s,MarvelCookedBytes b){
 const MarvelProductProcessCtor*p=s?s->process:NULL;const MarvelProductFrontendDiscProvider*d=s?s->disc:NULL;
 if(!s||!s->entered||s->failed||!p||!d||d->process!=p||p->typed_disc!=d||!s->ops||!s->binary||s->binary->process!=p||
    s->binary->monitor!=p->paris_content_monitor||p->paris_object_scope!=2||s->thread!=SDL_ThreadID()||
    s->manager.global||!s->context||!s->ticket||!s->worker||!s->cache||!s->item||
    !s->reader||!s->reader->source||s->reader->source->type_def!=336||s->reader->linked_type_def!=2841||s->reader->linked_assembly!=2||
    !marvel_original_binary_readers_owns_registered(s->binary,s->reader))return false;
 const MarvelStage01NativeBootRuntime*boot=d->boot;
 const MarvelStage01NativeBootContextInfo*info=boot->registry.current;MarvelProductContextSnapshot q={0};MarvelSourceObjectCache*z=NULL;
 const MarvelProductRegisteredLogoContent*l=&d->logo_source;
 if(!info||info->kind!=MARVEL_BOOT_LOGO||info->id!=s->context||info->ticket!=s->ticket||info->actual_source_object!=&boot->session.logo||
    !info->registered||info->retired||info->base_uninit||info->base_init!=1||info->base_reset||info->loaded||info->worker!=s->worker||
    !boot->session.logo.live||boot->session.logo.logo||boot->session.logo.transition_requested||!l->prepared||l->inflight!=marvel_source_original_logos||l->next||
    l->consumer.global||l->consumer.context!=s->manager.context||l->consumer.manager!=s->manager.manager||l->ticket!=s->ticket||
    !marvel_product_context_state_read(&p->source_context_state,&q)||q.context!=s->context||q.ticket!=s->ticket||q.kind!=MARVEL_BOOT_LOGO||
    q.worker!=s->worker||!q.worker_alive||q.actual_source_object!=info->actual_source_object||q.serializing||q.use_global_content||
    !marvel_stage01_native_boot_load_on_worker((void*)&boot->worker,s->worker,&boot->worker.request)||
    !marvel_product_frontend_disc_typed_cache((MarvelProductFrontendDiscProvider*)d,s->manager,&z)||z!=s->cache||
    !marvel_source_object_cache_owns_item(z,s->item)||strcmp(s->item->key,"animations/global/tribute/tribute")||
    s->item->object||s->item->object_identity||z->stack.count!=1||z->loaded.count||z->stack.rows[0]!=s->item||s->item->parent)return false;
 const MarvelSourceObjectCacheItem*hit=NULL;
 MarvelProductContentContext global={.manager=d->global_manager,.global=true};MarvelSourceObjectCache*g=NULL;
 return marvel_product_frontend_disc_typed_cache((MarvelProductFrontendDiscProvider*)d,global,&g)&&g==&p->typed_global&&
   marvel_source_object_cache_lookup(g,s->item->key,&hit)&&!hit&&marvel_source_object_cache_lookup(z,s->item->key,&hit)&&!hit&&
   s->ops->owns_actual_read(s->ops->ctx,s,b);
}
static bool original_id(void*u,uint64_t*out){
 MarvelOriginalTributeAnimatorSource*s=u;MarvelProductGlobalServices*g=s->process->globals;
 if(!out||*out||!live(s,s->data.decoded)||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
bool marvel_original_tribute_animator_read(MarvelOriginalTributeAnimatorSource*s,const MarvelOriginalTributeAnimatorOps*o,MarvelProductProcessCtor*p,MarvelProductFrontendDiscProvider*d,MarvelOriginalBinaryReaders*binary,const MarvelOriginalBinaryReader*r,MarvelProductContentContext manager,MarvelSourceObjectCacheItem*i,MarvelCookedBytes b){
 if(!s||s->entered||s->failed||!o||!o->owns_actual_read||!p||!d||!binary||!r||!r->source||!i||manager.global||
    !digest(b)||!p->boot||!p->boot->registry.current)return false;
 const MarvelStage01NativeBootContextInfo*c=p->boot->registry.current;MarvelSourceObjectCache*z=NULL;
 if(!marvel_product_frontend_disc_typed_cache(d,manager,&z))return false;
 *s=(MarvelOriginalTributeAnimatorSource){.ops=o,.process=p,.disc=d,.binary=binary,.reader=r,.manager=manager,.cache=z,.item=i,
  .context=c->id,.ticket=c->ticket,.worker=p->boot->worker.worker,.thread=SDL_ThreadID(),.entered=true};
 if(!live(s,b)||!marvel_tribute_source_animator_read_fields(&s->data,b,s,original_id)||!live(s,b)){s->failed=true;return false;}
 s->read=true;return true;
}
bool marvel_original_tribute_animator_owns_read(const MarvelOriginalTributeAnimatorSource*s,const void*object,uint64_t id,MarvelCookedBytes b){
 return s&&s->read&&s->data.read&&!s->data.failed&&object==&s->data&&id&&id==s->data.identity&&
   b.data==s->data.decoded.data&&b.size==s->data.decoded.size&&!s->data.initialized&&!s->data.texture_count&&live(s,b);
}
#endif
