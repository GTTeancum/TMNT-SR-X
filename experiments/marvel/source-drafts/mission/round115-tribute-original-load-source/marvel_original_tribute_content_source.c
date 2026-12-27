#include "marvel_original_tribute_content_source.h"
#if defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_TEXTURE_SOURCE)
#include "marvel_tribute_animator_file_source.h"
#include "marvel_stage01_product_boot_renderer.h"
#include "marvel_product_source_singletons.h"
#include <SDL_timer.h>
#include <stdio.h>
#include <string.h>
static const char key[]="animations/global/tribute/tribute";
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.context==b.context&&a.manager==b.manager&&a.global==b.global;}
static bool live(const MarvelOriginalTributeContentSource*s){
 if(!s||!s->entered||s->failed||!s->ops||!s->disc||!s->process||s->disc->process!=s->process||s->process->typed_disc!=s->disc||
    !s->binary||s->binary->process!=s->process||s->binary->monitor!=s->monitor||s->monitor!=s->process->paris_content_monitor||
    !s->renderer||s->renderer!=s->process->source_pixel_renderer||s->thread!=SDL_ThreadID()||s->thread==s->process->thread)return false;
 const MarvelStage01NativeBootRuntime*b=s->disc->boot;
 const MarvelStage01NativeBootContextInfo*c=b->registry.current;const MarvelProductRegisteredLogoContent*z=&s->disc->logo_source;
 MarvelProductContextSnapshot q={0};
 return c&&c->id==s->context&&c->ticket==s->ticket&&c->worker==s->worker&&c->kind==MARVEL_BOOT_LOGO&&c->registered&&!c->retired&&
    c->base_init==1&&!c->base_reset&&!c->base_uninit&&!c->loaded&&c->actual_source_object==&b->session.logo&&
    b->session.logo.live&&!b->session.logo.logo&&!b->session.logo.transition_requested&&z->prepared&&z->inflight==marvel_source_original_logos&&!z->next&&
    z->ticket==s->ticket&&same(z->consumer,s->manager)&&!s->manager.global&&s->manager.context==s->context&&s->manager.manager&&
    marvel_product_context_state_read(&s->process->source_context_state,&q)&&q.context==s->context&&q.ticket==s->ticket&&
    q.loading_state==0&&q.worker==s->worker&&q.worker_alive&&q.kind==MARVEL_BOOT_LOGO&&q.actual_source_object==c->actual_source_object&&
    !q.serializing&&!q.use_global_content&&marvel_stage01_native_boot_load_on_worker((void*)&b->worker,s->worker,&b->worker.request)&&
    marvel_product_boot_renderer_owns_texture_update((void*)s->renderer,s->context)&&
    marvel_product_frontend_disc_no_uncovered_local_route(s->disc,s->manager);
}
bool marvel_original_tribute_content_owns_route(const MarvelOriginalTributeContentSource*s,MarvelTributeContentPhase phase){
 if(!live(s)||s->phase!=(unsigned)phase||!s->locked||!s->cache||s->process->paris_object_scope!=3||
    phase<MTC_REPLACEMENT||phase>MTC_BINARY)return false;
 const MarvelSourceObjectCacheItem*hit=NULL;
 if(!marvel_source_object_cache_lookup(s->cache,key,&hit)||hit||s->cache->loaded.count)return false;
 if(phase==MTC_REPLACEMENT||phase==MTC_NOTICE)return !s->item&&!s->cache->stack.count;
 return s->item&&marvel_source_object_cache_owns_item(s->cache,s->item)&&!strcmp(s->item->key,key)&&
 !s->item->parent&&!s->item->object&&!s->item->object_identity&&s->cache->stack.count==1&&s->cache->stack.rows[0]==s->item;
}
static bool visit(MarvelOriginalTributeContentSource*s,MarvelTributeContentPhase phase){
 if(!live(s))return false;s->phase=phase;
 if(!s->ops->owns_actual_call(s->ops->ctx,s,phase))return false;
 if(phase==MTC_REPLACEMENT||phase==MTC_NOTICE||phase==MTC_DLC||phase==MTC_BINARY)
  return marvel_product_process_tribute_content_route(s->process,s,phase);
 return true;
}
static bool read_raw(MarvelOriginalTributeContentSource*s){
 extern FILE*tmnx_fopen(const char*,const char*);
 FILE*f=tmnx_fopen("D:/Marvel/Animations/Global/Tribute/Tribute.zpbn","rb");if(!f)return false;
 bool ok=fread(s->raw,1,sizeof s->raw,f)==sizeof s->raw&&!ferror(f);
 if(ok&&!feof(f))ok=fgetc(f)==EOF&&feof(f)&&!ferror(f);if(fclose(f))ok=false;
 if(!ok||!marvel_tribute_animator_file_decode((MarvelCookedBytes){s->raw,sizeof s->raw},s->decoded,sizeof s->decoded,&s->decoded_source))return false;
 s->raw_verified=true;return true;
}
static bool read_owned(void*u,const MarvelOriginalTributeAnimatorSource*a,MarvelCookedBytes b){
 MarvelOriginalTributeContentSource*s=u;
 return live(s)&&s->locked&&s->phase==MTC_READER&&s->process->paris_object_scope==2&&s->raw_verified&&
   a==&s->animator&&a->reader==s->reader&&a->item==s->item&&a->cache==s->cache&&
   b.data==s->decoded_source.data&&b.size==s->decoded_source.size&&
   s->ops->owns_actual_call(s->ops->ctx,s,MTC_READER);
}
static bool return_owned(void*u,const MarvelOriginalTributeAnimatorSource*a){
 MarvelOriginalTributeContentSource*s=u;
 return live(s)&&s->locked&&s->phase==MTC_PUBLISH&&s->process->paris_object_scope==3&&s->raw_verified&&
   a==&s->animator&&a->read&&a->data.read&&a->item==s->item&&a->cache==s->cache&&
   s->ops->owns_actual_call(s->ops->ctx,s,MTC_PUBLISH);
}
static bool texture_phase(void*u,const MarvelOriginalTributeTextureSource*t,MarvelTributeTexturePhase p){
 MarvelOriginalTributeContentSource*s=u;
 return live(s)&&!s->locked&&s->phase==MTC_TEXTURES&&t==&s->texture&&t->animation==&s->animator&&
   s->animator.published&&s->ops->owns_actual_texture_phase(s->ops->ctx,t,p);
}
static bool input(void*u,const MarvelOriginalTributeTextureSource*t){MarvelOriginalTributeContentSource*s=u;return live(s)&&!s->locked&&s->phase==MTC_TEXTURES&&t==&s->texture&&s->ops->owns_actual_native_input(s->ops->ctx,t);}
static bool allocate(void*u,MarvelOriginalTributeTextureSource*t){MarvelOriginalTributeContentSource*s=u;return live(s)&&!s->locked&&s->phase==MTC_TEXTURES&&t==&s->texture&&s->ops->allocate_actual_texture(s->ops->ctx,t);}
static bool upload(void*u,MarvelOriginalTributeTextureSource*t,MarvelCookedBytes b){MarvelOriginalTributeContentSource*s=u;return live(s)&&!s->locked&&s->phase==MTC_TEXTURES&&t==&s->texture&&s->ops->upload_actual_texture(s->ops->ctx,t,b);}
static bool texture_owns(void*u,const MarvelOriginalTributeTextureSource*t,bool uploaded){MarvelOriginalTributeContentSource*s=u;return live(s)&&!s->locked&&(s->phase==MTC_TEXTURES||s->phase==MTC_COMPLETE)&&t==&s->texture&&s->ops->owns_actual_texture(s->ops->ctx,t,uploaded);}
bool marvel_original_tribute_content_load(MarvelOriginalTributeContentSource*s,const MarvelOriginalTributeContentOps*o,MarvelProductFrontendDiscProvider*d,MarvelOriginalBinaryReaders*b,const MarvelProductBootRenderer*r){
 if(!s||s->entered||s->failed||!o||!o->owns_actual_call||!o->owns_actual_cache_history||!o->owns_actual_texture_phase||
    !o->owns_actual_native_input||!o->allocate_actual_texture||!o->upload_actual_texture||!o->owns_actual_texture||!d||!d->process||!d->boot||!b||!r)return false;
 MarvelProductProcessCtor*p=d->process;const MarvelStage01NativeBootContextInfo*c=d->boot->registry.current;
 SDL_mutex*monitor=NULL;MarvelProductContentContext m={0};
 if(!c||!marvel_product_process_content_monitor_read(p,&monitor)||!marvel_product_frontend_disc_read_context(d,&m)||m.global)return false;
 *s=(MarvelOriginalTributeContentSource){.ops=o,.disc=d,.process=p,.binary=b,.renderer=r,.monitor=monitor,.manager=m,
 .context=c->id,.ticket=c->ticket,.worker=d->boot->worker.worker,.thread=SDL_ThreadID(),.entered=true};
 s->animator_ops=(MarvelOriginalTributeAnimatorOps){s,read_owned};s->texture_ops=(MarvelOriginalTributeTextureOps){s,return_owned,texture_phase,input,allocate,upload,texture_owns};
 /* Actual #20055 preloaded dictionary/global IsAssetLoaded before
    selected local manager and source Monitor. No full history from byte cache. */
 MarvelProductContentContext global={.manager=d->global_manager,.global=true};MarvelSourceObjectCache*g=NULL;const MarvelSourceObjectCacheItem*hit=NULL;
 uint64_t names=0;
 if(!visit(s,MTC_SELECT)||p->paris_object_scope!=3||!marvel_product_source_preloaded_names_owns(p->globals->source_singletons,&names)||!names||
    !marvel_product_frontend_disc_typed_cache(d,global,&g)||g!=&p->typed_global||!o->owns_actual_cache_history(o->ctx,s,global,g)||
    !marvel_source_object_cache_lookup(g,key,&hit)||hit||
    !marvel_product_frontend_disc_typed_cache(d,m,&s->cache)||!o->owns_actual_cache_history(o->ctx,s,m,s->cache)||
    s->cache->stack.count||s->cache->loaded.count||SDL_LockMutex(monitor))goto failed;
 s->locked=true;
 if(!marvel_source_object_cache_lookup(s->cache,key,&hit)||hit||!visit(s,MTC_REPLACEMENT))goto failed;
 uint32_t started=SDL_GetTicks();
 if(!visit(s,MTC_NOTICE)||!marvel_source_object_cache_begin(s->cache,key,"Tribute",started,&s->item)||s->item->parent||
    !visit(s,MTC_DLC)||!visit(s,MTC_BINARY)||!visit(s,MTC_RAW)||!read_raw(s))goto failed;
 /* Original #10502 save scope3, write2, #10503 exact type reader/Read. */
 p->paris_object_scope=2;
 MarvelCookedReader cur={.bytes=s->decoded_source};MarvelCookedBytes tag={0};
 if(!marvel_cooked_string(&cur,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.Animator2dDataReadWriter")||
    !(s->reader=marvel_original_binary_readers_retained(b,tag))||!s->reader->source||s->reader->source->type_def!=336||
    !marvel_original_binary_readers_owns_registered(b,s->reader)||!visit(s,MTC_READER)||
    !marvel_original_tribute_animator_read(&s->animator,&s->animator_ops,p,d,b,s->reader,m,s->item,s->decoded_source)||
    !marvel_original_tribute_animator_owns_read(&s->animator,&s->animator.data,s->animator.data.identity,s->decoded_source)||
    !visit(s,MTC_END_READ))goto failed;
 /* Animator2dDataReadWriter inherits BinaryReadWriter #10521 EndRead
    (literal ret, no override). Actual root's MTC_END_READ proof brackets
    this original virtual occurrence on same reader/object; #10502
    restores saved scope before source cache publication. */
 p->paris_object_scope=3;
 if(!visit(s,MTC_PUBLISH)||!marvel_original_tribute_animator_publish(&s->animator,&s->texture_ops))goto failed;
 if(SDL_UnlockMutex(monitor)){s->locked=false;goto failed;}s->locked=false;
 /* Original #16991 now calls #16992 after successful typed return.
    No native source fallback when true physical owner unavailable. */
 if(!visit(s,MTC_TEXTURES)||!marvel_original_tribute_texture_load(&s->texture,&s->animator,&s->texture_ops,r)||
    !visit(s,MTC_COMPLETE)||!marvel_original_tribute_texture_owns_loaded(&s->texture))goto failed;
 s->complete=true;return true;
failed:
 if(s->locked){(void)SDL_UnlockMutex(monitor);s->locked=false;}
 s->failed=true;return false;
}
bool marvel_original_tribute_content_owns_source(const MarvelOriginalTributeContentSource*s,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!live(s)||!s->complete||s->phase!=MTC_COMPLETE||!s->raw_verified||
    !marvel_original_tribute_texture_owns_loaded(&s->texture))return false;
 *out=s->decoded_source;return true;
}
#endif
