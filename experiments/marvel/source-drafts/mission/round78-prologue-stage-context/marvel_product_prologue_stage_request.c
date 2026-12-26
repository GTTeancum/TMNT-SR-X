#include "marvel_product_prologue_stage_request.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
static const char stage_type[]="Paris.Engine.Stages.Stage, ParisEngine, Version=1.0.0.0, Culture=neutral, PublicKeyToken=null";
static bool fail(MarvelProductPrologueStageRequest*o){if(o)o->failed=true;return false;}
static bool live(const MarvelProductPrologueStageRequest*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->entry&&o->entry->prepared&&!o->entry->failed&&o->entry->story&&
 o->binding&&o->binding->bound&&!o->binding->main_only&&o->binding==o->entry->story->binding&&
 o->cutscene&&o->binding->app&&!o->binding->app->failed;
}
bool marvel_product_prologue_stage_request_prepare(MarvelProductPrologueStageRequest*o,const MarvelProductPrologueSwitchOwner*e,const MarvelProductPrologueCutsceneSource*c,const MarvelProductPrologueStageRequestOps*h){
 if(!o||o->prepared||!e||!e->story||!e->story->binding||!c||!h||!h->ctx||!h->owns_actual_end||!h->owns_actual_stage_data_get||
 !e->story->binding->app||e->story->binding->app->handed_off)return false;
 MarvelProductPrologueStageRequest q={.ops=h,.entry=e,.cutscene=c,.binding=e->story->binding,.prepared=true};
 if(!live(&q))return false;*o=q;return true;
}
static bool old_source(const MarvelProductPrologueStageRequest*o){
 if(!live(o)||!o->entry->complete||!o->entry->requested||!o->entry->stage||!o->entry->static_owner||!o->entry->list||
 !o->cutscene->prepared||o->cutscene->failed||!o->cutscene->reset||!o->cutscene->end_called||
 o->cutscene->registry!=&o->binding->registry||!o->cutscene->info||o->cutscene->info->kind!=MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE||
 o->cutscene->info->ticket!=o->entry->ticket||o->cutscene->static_owner!=o->entry->static_owner||
 o->cutscene->source_list!=o->entry->list||o->entry->story->store->globals->data->current_stage!=o->entry->stage)return false;
 return true;
}
static bool actual_end(const MarvelProductPrologueStageRequest*o,MarvelCookedBytes path,bool music){
 if(!old_source(o)||!o->cutscene->phase||o->cutscene->phase!=MARVEL_PROLOGUE_END||
 !marvel_cooked_string_equals(path,stage_type)||!o->cutscene->last_tick||o->cutscene->uninitialized)return false;
 const MarvelProductPostbootRootBinding*b=o->binding;
 const MarvelStage01ProductApplicationOwner*a=b->app;
 MarvelProductPostbootRegistrySnapshot s={0};
 if(!a->handed_off||!a->in_context_visit||a->last_context!=o->cutscene->last_tick||a->last_dispatch!=o->cutscene->last_tick||
 !b->loader.source_inflight||b->loader.popup_gate_live||b->loader.last_visit!=o->cutscene->last_tick||
 b->loader.main_thread!=SDL_ThreadID()||a->contexts->pending||a->contexts->loader_worker||
 !marvel_product_postboot_registry_read(&b->registry,&s)||!s.loaded||s.kind!=MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE||
 s.source.context!=o->cutscene->info->context||s.source.ticket!=o->cutscene->info->ticket||s.source.worker||
 b->registry.current!=o->cutscene->info||s.source.actual_source_object!=o->cutscene->info->object||
 (s.source.loading_state!=4&&s.source.loading_state!=5))return false;
 return o->ops->owns_actual_end(o->ops->ctx,o,o->cutscene->last_tick,path,music);
}
bool marvel_product_prologue_stage_request_next(void*u,MarvelCookedBytes path,float duration,const uint8_t rgba[4],bool add,bool music){
 MarvelProductPrologueStageRequest*o=u;const uint8_t black[]={0,0,0,255};
 if(!o||o->requested||o->requesting||o->ticket||duration!=1.f||!rgba||memcmp(rgba,black,4)||add||!actual_end(o,path,music))return false;
 o->cutscene_context=o->cutscene->info->context;o->cutscene_ticket=o->cutscene->info->ticket;o->visit=o->cutscene->last_tick;
 o->path=path;o->request=(MarvelNYNativeFrontendSwitch){.target=MARVEL_NY_NATIVE_PROLOGUE_STAGE,.source_context=o->cutscene_context,
 .source_visit=o->visit,.duration=duration,.rgba={0,0,0,255},.transition_flag=false,.fade_out_music=music};
 o->requesting=true;
 bool ok=marvel_ny_native_context_request_frontend(o->binding->app->contexts,&o->request,&o->ticket)&&o->ticket;
 o->requesting=false;if(!ok)return fail(o);o->requested=true;return true;
}
bool marvel_product_prologue_stage_request_owns_switch(void*u,const MarvelNYNativeCurrentContext*c,const MarvelNYNativeFrontendSwitch*s,uint64_t t){
 MarvelProductPrologueStageRequest*o=u;
 if(!old_source(o)||!c||!s||c->kind!=MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE||c->actual_context!=o->cutscene_context||
 s->target!=MARVEL_NY_NATIVE_PROLOGUE_STAGE||s->source_context!=o->cutscene_context||s->source_visit!=o->visit||
 s->duration!=o->request.duration||memcmp(s->rgba,o->request.rgba,4)||s->transition_flag||
 s->fade_out_music!=o->request.fade_out_music)return false;
 if(!t)return o->requesting&&!o->requested&&actual_end(o,o->path,s->fade_out_music);
 return o->requested&&!o->requesting&&t==o->ticket;
}
bool marvel_product_prologue_stage_request_read_path(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t w,MarvelCookedBytes*out){
 MarvelProductPrologueStageRequest*o=u;
 if(!out||!old_source(o)||!o->requested||o->requesting||k!=MARVEL_NY_NATIVE_PROLOGUE_STAGE||t!=o->ticket||!w||
 !o->cutscene->uninitialized||!marvel_cooked_string_equals(o->path,stage_type))return false;
 MarvelProductPostbootLoader*l=&o->binding->loader;
 if(l->target!=k||l->old.kind!=MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE||l->old.actual_context!=o->cutscene_context||
 SDL_AtomicGet(&l->diagnostic_phase)!=22||!marvel_product_postboot_loader_owns_worker(l,t,w))return false;
 *out=o->path;return true;
}
bool marvel_product_prologue_stage_request_owns_request(void*u,uint64_t t,uint64_t w,MarvelCookedBytes path){
 MarvelCookedBytes a={0};return marvel_product_prologue_stage_request_read_path(u,MARVEL_NY_NATIVE_PROLOGUE_STAGE,t,w,&a)&&a.data==path.data&&a.size==path.size;
}
static bool stage_data_scope(const MarvelProductPrologueStageRequest*o,uint64_t t){
 if(!old_source(o)||!o->requested||o->requesting||!t||t!=o->ticket||o->cutscene->uninitialized)return false;
 const MarvelProductPostbootLoader*l=&o->binding->loader;const MarvelNYNativeContextOwner*c=o->binding->app->contexts;
 MarvelNYNativeAsyncState s={0};
 return l->source_inflight&&l->main_thread==SDL_ThreadID()&&!l->worker&&!l->thread&&
 c->pending&&c->pending_is_frontend&&c->pending_ticket==t&&c->pending_target==MARVEL_NY_NATIVE_PROLOGUE_STAGE&&
 c->loader_ticket==t&&c->loader_target==MARVEL_NY_NATIVE_PROLOGUE_STAGE&&c->loader_worker&&
 c->loader_old.kind==MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE&&c->loader_old.actual_context==o->cutscene_context&&
 marvel_product_context_state_postboot_read_async(l->state,&s)&&s.ticket==t&&!s.worker&&!s.worker_alive&&s.loading_state==0&&
 o->ops->owns_actual_stage_data_get(o->ops->ctx,o,t);
}
bool marvel_product_prologue_stage_request_owns_gameinfo_getter(const MarvelProductPrologueStageRequest*o){return o&&o->getter_live&&stage_data_scope(o,o->ticket);}
bool marvel_product_prologue_stage_request_read_stage_data(void*u,const MarvelNYNativeCurrentContext*old,uint64_t t,const MarvelStageDataObject**out){
 MarvelProductPrologueStageRequest*o=u;
 if(!out||!old||!o||old->kind!=MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE||old->actual_context!=o->cutscene_context||
 o->getter_live||!stage_data_scope(o,t))return false;
 MarvelProductSourceSingletons*s=o->entry->story->singletons;uint64_t actual=0;
 o->getter_live=true;bool ok=marvel_product_source_game_info_get(s,&actual)&&actual==s->game_info;o->getter_live=false;
 if(!ok||!stage_data_scope(o,t))return false;
 const MarvelStageDataObject*d=s->globals->data->current_stage;
 if(!d||d!=o->entry->stage)return false;*out=d;return true;
}
#endif
