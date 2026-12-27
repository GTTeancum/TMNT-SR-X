#include "marvel_prologue_scene_content_load.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_source_singletons.h"
#include <string.h>
MarvelCookedBytes marvel_prologue_scene_content_cache_key(void){
 /* #12517 NormalizePath, #9774 IsAssetLoaded and #9777 Load both
    ToLower. Native slash normalization preserves the same source key. */
 static const uint8_t s[]="level/scene2d/levelprologue/levelprologue";
 return (MarvelCookedBytes){s,sizeof s-1};
}
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){
 return a.context==b.context&&a.manager==b.manager&&a.global==b.global;
}
static bool owner(const MarvelPrologueSceneContentLoad*o){
 const MarvelProductProcessCtor*p=o?o->process:NULL;
 const MarvelProductFrontendDiscProvider*d=o?o->disc:NULL;
 SDL_mutex*monitor=NULL;
 if(o&&o->lock_ready&&(!marvel_product_process_content_monitor_read(p,&monitor)||monitor!=o->content_lock))return false;
 return o&&o->prepared&&!o->failed&&o->ops&&p&&p->prepared&&!p->failed&&p->source&&p->boot&&p->globals&&
  p->generation==o->generation&&d&&d->prepared&&!d->failed&&d->process==p&&d->boot==p->boot&&d->globals==p->globals&&d->generation==p->generation&&
  p->source->owns_application(p->source->ctx,p->generation,p->boot);
}
bool marvel_prologue_scene_content_prepare(MarvelPrologueSceneContentLoad*o,const MarvelPrologueSceneContentOps*s,MarvelProductFrontendDiscProvider*d,MarvelProductProcessCtor*p){
 if(!o||o->prepared||!s||!d||!p||!p->prepared||!p->generation||!s->owns_actual_static_backing||
    !s->owns_diagnostic_call||!s->owns_actual_manager||!s->read_actual_scene_cache||!s->owns_original_no_replacement||!s->visit_actual_dlc_lookup_miss||
    !s->visit_asset_load_notice||!s->begin_actual_cache_item||!s->owns_actual_cache_item||!s->read_actual_scene_reader||
    !s->owns_actual_scene_reader||!s->construct_scene||!s->owns_actual_scene||!s->read_scene||!s->end_scene_read||!s->publish_scene)return false;
 *o=(MarvelPrologueSceneContentLoad){.ops=s,.disc=d,.process=p,.generation=p->generation,.prepared=true};
 /* Registration does not imply either source static ctor occurred. The
    disc may not be prepared until later process source startup. */
 return true;
}
static bool process_prepared(const MarvelPrologueSceneContentLoad*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->process&&o->process->prepared&&!o->process->failed&&
    o->generation==o->process->generation;
}
bool marvel_prologue_scene_content_cctor_lock(MarvelPrologueSceneContentLoad*o){
 if(!process_prepared(o)||o->lock_ready||o->entered||o->content_lock||
    !marvel_product_process_content_monitor_read(o->process,&o->content_lock))return false;
 /* Attach the genuine already-retained cctor receipt, never allocate
    a second lock in the future Scene diagnostic owner. Actual prior
    source loads must still prove use of this same backing. */
 o->lock_ready=true;return true;
}
bool marvel_prologue_scene_content_cctor_scope(MarvelPrologueSceneContentLoad*o){
 if(!process_prepared(o)||o->scope_ready||o->entered||!o->lock_ready||
    o->process->thread!=SDL_ThreadID()||!o->process->paris_object_scope_initialized||
    !o->process->engine_binary_complete||o->process->engine_binary_input||o->process->engine_binary_read)return false;
 /* Attach the actual already-reached process static field under the
    same Monitor, never manufacture a second .cctor after startup. */
 if(SDL_TryLockMutex(o->content_lock))return false;
 bool ok=o->process->paris_object_scope==3;
 if(SDL_UnlockMutex(o->content_lock))ok=false;
 if(ok)o->scope_ready=true;return ok;
}
static bool context(const MarvelPrologueSceneContentLoad*o,MarvelProductContextSnapshot*s,MarvelProductContentContext*c){
 if(!owner(o)||!s||!c||o->process->thread!=SDL_ThreadID()||o->thread!=SDL_ThreadID()||
    !marvel_product_context_state_read(&o->process->source_context_state,s)||
    s->generation!=o->generation||!s->context||!s->ticket||s->kind!=MARVEL_BOOT_MAIN||
    s->loading||s->loading_state!=5||s->worker_alive||s->worker||s->just_done||s->exiting||s->serializing||
    !s->actual_source_object||o->process->boot->manager.request_pending||
    !marvel_product_frontend_disc_read_context(o->disc,c)||c->global||!c->manager||c->context!=s->context)return false;
 const MarvelStage01NativeBootContextInfo*b=o->process->boot->registry.current;
 return b&&b->registered&&b->loaded&&!b->retired&&b->id==s->context&&b->ticket==s->ticket&&
        b->actual_source_object==s->actual_source_object&&o->process->boot->manager.current==s->context;
}
static bool route_current(const MarvelPrologueSceneContentLoad*o){
 MarvelProductContextSnapshot s={0};MarvelProductContentContext c={0};
 return owner(o)&&o->entered&&o->visit&&o->phase!=MPC_FAILED&&context(o,&s,&c)&&
   s.context==o->current.context&&s.ticket==o->current.ticket&&s.manager==o->current.manager&&
   s.actual_source_object==o->current.actual_source_object&&s.handed_off==o->current.handed_off&&
   s.use_global_content==o->current.use_global_content&&same(c,o->consumer)&&
   o->ops->owns_actual_static_backing(o->ops->ctx,o)&&
   o->ops->owns_diagnostic_call(o->ops->ctx,o,o->visit,&s);
}
static bool current(const MarvelPrologueSceneContentLoad*o){return o&&o->locked&&route_current(o);}
static bool raw_absent(MarvelPrologueSceneContentLoad*o){
 MarvelProductFrontendDiscProvider*p=o->disc;
 const char*n=marvel_prologue_named_content_key(MARVEL_PROLOGUE_NAMED_SCENE);
 /* Byte caches in the existing native port are not typed Scene entries.
    Fail closed if either already contains this key, rather than creating
    an independent source object behind existing decoded content ownership. */
 MarvelStage01ProductGlobalContent*g=o->process->content;
 if(!g||!g->lock||SDL_LockMutex(g->lock))return false;
 bool absent=true;for(size_t i=0;i<g->count;i++)if(!strcmp(g->files[i].key,n))absent=false;
 if(SDL_UnlockMutex(g->lock)||!absent||!marvel_product_frontend_disc_lock(p))return false;
 unsigned matches=0;
 for(size_t i=0;i<p->contexts_used;i++){
  const MarvelProductFrontendDiscContext*c=p->contexts+i;
  if(!c->allocated||!c->attached||c->retired||!same(c->source,o->consumer))continue;
  ++matches;for(size_t j=0;j<c->count;j++)if(!strcmp(c->files[j].key,n))absent=false;
 }
 return marvel_product_frontend_disc_unlock(p)&&absent&&matches==1;
}
static bool miss(MarvelPrologueSceneContentLoad*o,MarvelProductContentContext c,MarvelPrologueCacheVisit phase){
 bool found=false;const void*object=NULL;
 return o->ops->owns_actual_manager(o->ops->ctx,c)&&o->ops->read_actual_scene_cache(o->ops->ctx,c,marvel_prologue_scene_content_cache_key(),phase,&found,&object)&&!found&&!object;
}
bool marvel_prologue_scene_content_owns_constructor(const MarvelPrologueSceneContentLoad*o,MarvelCookedBytes b){
 return current(o)&&o->phase==MPC_SCENE_CTOR&&o->process->paris_object_scope==2&&o->saved_binary_scope==3&&
   o->reader&&!o->scene&&o->cache_item&&o->ops->owns_actual_cache_item(o->ops->ctx,o,o->cache_item,false)&&
   o->ops->owns_actual_scene_reader(o->ops->ctx,o,o->reader)&&
   marvel_prologue_named_content_owns(&o->file,MARVEL_PROLOGUE_NAMED_SCENE,b);
}
bool marvel_prologue_scene_content_owns_read(const MarvelPrologueSceneContentLoad*o,const void*s,MarvelCookedBytes b){
 return current(o)&&o->phase==MPC_SCENE_READ&&o->process->paris_object_scope==3&&o->saved_scene_scope==2&&
   s&&s==o->scene&&o->ops->owns_actual_scene(o->ops->ctx,o,s)&&
   marvel_prologue_named_content_owns(&o->file,MARVEL_PROLOGUE_NAMED_SCENE,b);
}
bool marvel_prologue_scene_content_load_diagnostic(MarvelPrologueSceneContentLoad*o,uint64_t v,const void**out){
 if(!owner(o)||!v||!out||*out||o->entered||o->locked||o->phase!=MPC_IDLE||!o->lock_ready||!o->scope_ready||
    !o->content_lock||o->process->thread!=SDL_ThreadID()||
    !o->ops->owns_actual_static_backing(o->ops->ctx,o))return false;
 o->thread=SDL_ThreadID();o->visit=v;
 if(!context(o,&o->current,&o->consumer)||!o->ops->owns_diagnostic_call(o->ops->ctx,o,v,&o->current))return false;
 o->entered=true;o->phase=MPC_CALL;
 bool ok=false;MarvelProductContentContext global={.manager=o->disc->global_manager,.global=true};
 MarvelProductSourceSingletons*ss=o->process->globals->source_singletons;
 /* #20055 actual names dictionary + global IsAssetLoaded occurs before
    selected ParisContentManager.Load acquires its static Monitor.
    This first diagnostic supports only an actual source fresh scene. */
 if(!route_current(o)||!global.manager||!ss||!marvel_product_source_preloaded_names_owns(ss,&o->names)||!o->names||
    !miss(o,global,MPC_GLOBAL_IS_LOADED))goto done;
 /* #20057 default ForceGlobal from live UseGlobalContent. Names empty and
    actual global miss; this real main source thread is independently not
    _globalLoadingThread. ForceReload=false. */
 if(o->disc->source->owns_current_global_worker(o->disc->source->ctx,o->generation))goto done;
 o->manager=o->current.use_global_content?global:o->consumer;
 if(!o->ops->owns_actual_manager(o->ops->ctx,o->manager))goto done;
 /* #9775 main TryEnter. Restricted first diagnostic supports only the
    actually uncontended scope; no fabricated waits/Threading.Run. */
 if(SDL_TryLockMutex(o->content_lock))goto done;
 o->locked=true;
 if(o->process->paris_object_scope!=3)goto done;
 /* #9777 actual selected manager TryGetValue before AssetPack route. */
 if(!current(o)||!miss(o,o->manager,MPC_MANAGER_TRY_GET)||!raw_absent(o)||
    !o->ops->owns_original_no_replacement(o->ops->ctx,o)||!o->ops->visit_asset_load_notice(o->ops->ctx,o,false))goto done;
 o->phase=MPC_CACHE_CTOR;
 if(!o->ops->begin_actual_cache_item(o->ops->ctx,o,&o->cache_item)||!o->cache_item||
    !o->ops->owns_actual_cache_item(o->ops->ctx,o,o->cache_item,false)||
    !o->ops->visit_actual_dlc_lookup_miss(o->ops->ctx,o))goto done;
 o->phase=MPC_FILE;
 if(!current(o)||!marvel_prologue_named_content_open(&o->file,MARVEL_PROLOGUE_NAMED_SCENE))goto done;
 /* #10502 original BinaryReader + save/set static ParisObject scope2. */
 o->saved_binary_scope=o->process->paris_object_scope;o->process->paris_object_scope=2;o->phase=MPC_BINARY_SCOPE;
 MarvelCookedReader r={.bytes=o->file.decoded};MarvelCookedBytes tag={0};
 if(!marvel_cooked_string(&r,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.Scene2dReadWriter")||
    !o->ops->read_actual_scene_reader(o->ops->ctx,o,tag,&o->reader)||!o->reader||
    !o->ops->owns_actual_scene_reader(o->ops->ctx,o,o->reader))goto done;
 o->phase=MPC_SCENE_CTOR;
 if(!marvel_prologue_scene_content_owns_constructor(o,o->file.decoded)||
    !o->ops->construct_scene(o->ops->ctx,o,&o->scene)||!o->scene||
    !o->ops->owns_actual_scene(o->ops->ctx,o,o->scene))goto done;
 /* #2307 base Read invokes virtual BeginRead, #13246 save2, set3. */
 o->saved_scene_scope=o->process->paris_object_scope;o->process->paris_object_scope=3;o->phase=MPC_SCENE_READ;
 if(!marvel_prologue_scene_content_owns_read(o,o->scene,o->file.decoded)||
    !o->ops->read_scene(o->ops->ctx,o,o->scene,o->file.decoded)||!marvel_prologue_scene_content_owns_read(o,o->scene,o->file.decoded))goto done;
 o->phase=MPC_SCENE_END;
 if(!current(o)||!o->ops->end_scene_read(o->ops->ctx,o,o->scene))goto done;
 /* #2311 virtual Scene.EndRead restores preceding value, then #10502
    restores prior original binary input scope only after successful Read. */
 o->process->paris_object_scope=o->saved_scene_scope;
 if(o->process->paris_object_scope!=2||o->saved_binary_scope!=3)goto done;
 o->process->paris_object_scope=o->saved_binary_scope;
 o->phase=MPC_PUBLISH;
 if(!current(o)||!o->ops->owns_actual_scene(o->ops->ctx,o,o->scene)||
    !o->ops->publish_scene(o->ops->ctx,o,o->scene)||!o->ops->owns_actual_cache_item(o->ops->ctx,o,o->cache_item,true))goto done;
 o->published=true;bool found=false;const void*object=NULL;
 if(!o->ops->read_actual_scene_cache(o->ops->ctx,o->manager,marvel_prologue_scene_content_cache_key(),MPC_CACHE_RECEIPT,&found,&object)||!found||object!=o->scene||
    !o->ops->visit_asset_load_notice(o->ops->ctx,o,true)||!current(o))goto done;
 o->phase=MPC_RETURN;*out=o->scene;ok=true;
done:
 /* Original #9777 finally exits lock, not a synthetic cache or Scene unwind.
    Failure retains true partial source state/file and requires real source
    retirement; no fake Dispose, scope restore, or Scene.Init. */
 if(o->locked&&SDL_UnlockMutex(o->content_lock))ok=false;
 o->locked=false;
 if(!ok){o->failed=true;o->phase=MPC_FAILED;*out=NULL;}
 return ok;
}
#endif
