#include "marvel_original_video_logical_source.h"
#if defined(TMNX_MARVEL_VIDEO_LOGICAL_SOURCE) && defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE) && defined(TMNX_MARVEL_FNA_RETIRE_SOURCE)
#include <string.h>
#include "marvel_product_context_state.h"
#include <SDL_timer.h>
static const char key[]="videos/mci_introanimation";
static bool fail(MarvelOriginalVideoLogicalSource*s){if(s)s->failed=true;return false;}
static bool scope(MarvelOriginalVideoLogicalSource*s,MarvelStage01NativeBootSession*b,uint64_t id,bool retiring){
 if(!s||!s->bound||s->failed||!s->runtime||b!=&s->runtime->session||b->kind!=MARVEL_BOOT_VIDEO||
    b->context!=id||b->video_context!=id||!b->opening.live||b->opening.context!=id||
    !s->runtime->registry.current||!s->runtime->worker.worker||b->video_source!=&s->runtime->video_proof.source||
    !marvel_stage01_native_boot_load_on_worker(&s->runtime->worker,s->runtime->worker.worker,&s->runtime->worker.request))return false;
 MarvelProductContextSnapshot snap={0};
 if(!s->runtime->source_context_state||!marvel_product_context_state_read(s->runtime->source_context_state,&snap)||
    snap.handed_off||!snap.worker_alive||snap.loading_state!=0||snap.worker!=s->runtime->worker.worker||
    snap.context!=id||snap.kind!=MARVEL_BOOT_VIDEO||snap.actual_source_object!=&b->opening||snap.serializing||snap.editor||
    (!retiring&&snap.use_global_content))return false;
 const MarvelStage01NativeBootContextInfo*c=s->runtime->registry.current;
 const MarvelBootContextRequest*q=&s->runtime->worker.request;
 if(c->id!=id||c->kind!=MARVEL_BOOT_VIDEO||!c->registered||c->retired||
    c->actual_source_object!=&b->opening||!c->content_assigned||!c->source_content_manager||!c->source_content_manager_identity||
    c->base_init!=1||snap.ticket!=c->ticket)return false;
 if(retiring)return c==s->record&&id==s->context&&c->ticket==s->ticket&&c->source_content_manager==s->manager&&
    c->source_content_manager_identity==s->manager->identity&&q->from==MARVEL_BOOT_VIDEO&&q->target==MARVEL_BOOT_MAIN&&q->source_context==id&&
    c->loaded&&c->base_uninit==1&&b->opening.transition_requested&&s->load_complete&&s->fsm_complete;
 return !c->loaded&&!c->base_reset&&!c->base_uninit&&q->from==MARVEL_BOOT_LOGO&&q->target==MARVEL_BOOT_VIDEO&&q->ticket==c->ticket&&
    c->worker==s->runtime->worker.worker;
}
static bool visit(MarvelOriginalVideoLogicalSource*s,MarvelVideoLogicalPhase p){s->phase=p;return s->ops->owns_actual_phase(s->ops->ctx,s,p);}
static bool begin(void*u,MarvelStage01NativeBootSession*b,uint64_t id){
 MarvelOriginalVideoLogicalSource*s=u;
 if(!scope(s,b,id,false)||s->phase||s->player_field||s->video_field||b->video_source->verified||b->video.prepared)return fail(s);
 s->record=s->runtime->registry.current;s->context=id;s->ticket=s->record->ticket;s->worker=s->record->worker;s->thread=SDL_ThreadID();
 if(!visit(s,MVLS_PLAYER)||!s->ops->owns_actual_ctor(s->ops->ctx,s))return fail(s);
 uint64_t ids[8]={0};
 for(unsigned i=0;i<8;++i){if(!s->ops->next_identity(s->ops->ctx,&ids[i])||!ids[i])return fail(s);for(unsigned j=0;j<i;++j)if(ids[j]==ids[i])return fail(s);}
 s->player=(MarvelOriginalVideoPlayerSource){.identity=ids[0],.stopwatch=ids[6],.volume=1,.constructed=true,
    .array_lengths={3,3,3,3,4,1}};
 /* #2448 first five arrays then Stopwatch then final videoTexture[1]. */
 for(unsigned i=0;i<5;++i)s->player.arrays[i]=ids[1+i];s->player.arrays[5]=ids[7];
 s->player_field=&s->player;
 if(!visit(s,MVLS_LOAD_BEGIN))return fail(s);
 s->load_inflight=true;
 if(!s->ops->begin_actual_load(s->ops->ctx,s))return fail(s);
 const MarvelSourceObjectCacheItem*hit=NULL;const MarvelFnaObjectEntry*fna=NULL;
 MarvelSourceFnaManager*m=s->manager;
 if(!m||m!=(const void*)s->record->source_content_manager||m->identity!=s->record->source_content_manager_identity||
    m->generation!=b->generation||!m->registry||!marvel_source_fna_manager_owns(m->registry,m,m->identity)||!m->typed||!m->cache||
    !s->item||!marvel_source_object_cache_owns_item(m->typed,s->item)||strcmp(s->item->key,key)||s->item->object||s->item->parent||
    m->typed->stack.count!=1||m->typed->stack.rows[0]!=s->item||m->typed->loaded.count||
    !marvel_source_object_cache_lookup(m->typed,key,&hit)||hit||
    !marvel_source_fna_lookup(m->cache,key,&fna)||fna||m->cache->loaded_count||m->cache->disposable_count||
    !s->device||!s->device_identity||m->cached_graphics_device!=s->device||m->cached_graphics_device_identity!=s->device_identity)return fail(s);
 return true;
}
static bool finish(void*u,MarvelStage01NativeBootSession*b,uint64_t id,bool physical_ok){
 MarvelOriginalVideoLogicalSource*s=u;
 if(!s||!s->load_inflight)return false;
 bool ok=physical_ok&&scope(s,b,id,false)&&s->thread==SDL_ThreadID()&&s->phase==MVLS_LOAD_BEGIN&&
    s->player_field==&s->player&&!s->video_field&&!b->video.prepared&&b->video_source->verified&&!b->video_source->failed&&
    b->video_source->proof==&s->runtime->video_proof.proof&&b->video_source->generation==b->generation&&
    visit(s,MVLS_LOAD_RETURN)&&s->ops->owns_actual_raw_video(s->ops->ctx,s,b->video_source);
 if(ok){
  const MarvelStage01OriginalVideoProof*p=b->video_source->proof;uint64_t identity=0;
  ok=p->source_width==1920&&p->source_height==1080&&p->fps==60&&s->ops->next_identity(s->ops->ctx,&identity)&&identity&&identity!=s->player.identity&&identity!=s->device_identity;
  if(ok){
   s->asset=(MarvelOriginalVideoAssetSource){.identity=identity,.device_identity=s->device_identity,.device=s->device,.source_generation=b->video_source->generation,
      .width=p->source_width,.height=p->source_height,.fps=(float)p->fps,.ctor_duration_max=true,.needs_duration_hack=true};
   memcpy(s->asset.source_sha,p->source_sha,sizeof s->asset.source_sha);
   /* FNA #4255 base Load stores dictionary, no IDisposable add;
      original Paris #9777 then publishes same source object. */
   ok=marvel_source_fna_publish(s->manager->cache,key,&s->asset,identity,MFNA_VIDEO)&&
      marvel_source_object_cache_publish(s->manager->typed,s->item,&s->asset,identity,SDL_GetTicks())&&
      s->manager->cache->loaded_count==1&&!s->manager->cache->disposable_count;
  }
 }
 bool ended=s->ops->end_actual_load(s->ops->ctx,s,ok);s->load_inflight=false;
 if(!ok||!ended)return fail(s);
 s->asset.published=true;s->video_field=&s->asset;s->load_complete=true;
 if(!visit(s,MVLS_FSM_INIT)||!s->ops->init_actual_fsm(s->ops->ctx,s))return fail(s);
 s->fsm_complete=true;return true;
}
static bool dispose_before(void*u,MarvelStage01NativeBootSession*b,uint64_t id){
 MarvelOriginalVideoLogicalSource*s=u;
 if(!scope(s,b,id,true)||s->phase!=MVLS_FSM_INIT||s->player_field!=&s->player||s->video_field!=&s->asset||
    !s->asset.published||!s->player.constructed||s->player.disposed||!b->video.prepared||b->media_call!=5||
    !marvel_source_fna_owns(s->manager->cache,key,&s->asset,s->asset.identity,MFNA_VIDEO)||!visit(s,MVLS_VIDEO_CLEAR))return fail(s);
 s->video_field=NULL;return true;
}
static bool dispose_after(void*u,MarvelStage01NativeBootSession*b,uint64_t id){
 MarvelOriginalVideoLogicalSource*s=u;
 if(!scope(s,b,id,true)||s->phase!=MVLS_VIDEO_CLEAR||s->video_field||s->player_field!=&s->player||
    b->video.prepared||b->video.texture_live||b->video.frame_file||b->video.frame_buffer||b->video.audio.prepared||b->media_call!=5||
    !visit(s,MVLS_PLAYER_DISPOSED))return fail(s);
 s->player.disposed=true;s->player_field=NULL;
 /* Original Video object remains in actual source dictionaries through
    subsequent R112 manager Unload. Never fabricate Video.Dispose. */
 return true;
}
bool marvel_original_video_logical_bind(MarvelOriginalVideoLogicalSource*s,const MarvelVideoLogicalOps*o,MarvelStage01NativeBootRuntime*r){
 if(!s||s->bound||s->failed||!o||!o->owns_actual_phase||!o->owns_actual_ctor||!o->next_identity||!o->begin_actual_load||
    !o->owns_actual_raw_video||!o->end_actual_load||!o->init_actual_fsm||!r||!r->ops||
    !r->ops->construct_actual_video_logical||!r->ops->retire_actual_video_source||!r->ops->retire_actual_video_logical)return false;
 #ifdef TMNX_MARVEL_TRIBUTE_LOGO_SESSION_SOURCE
 if(!r->ops->retire_actual_logo_source)return false;
#else
 return false; /* strict source-recovery chain requires real old Logo retirement */
#endif
 s->ops=o;s->runtime=r;
 s->session_ops=(MarvelStage01NativeBootVideoLogicalOps){s,begin,finish,dispose_before,dispose_after};
 s->bound=marvel_stage01_native_boot_session_bind_video_logical(&r->session,&s->session_ops);return s->bound||fail(s);
}
#endif
