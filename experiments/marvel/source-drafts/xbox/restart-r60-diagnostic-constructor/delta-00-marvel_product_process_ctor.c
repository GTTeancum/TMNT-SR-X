#include "marvel_product_process_ctor.h"
#include <locale.h>
#include <stdlib.h>
#include <string.h>
#include <nxdk/mount.h>
static MarvelProductProcessCtor *exit_owner;
static bool fail(MarvelProductProcessCtor*p){if(p)p->failed=true;return false;}
static bool live(const MarvelProductProcessCtor*p){return p&&p->prepared&&!p->failed&&p->source&&p->globals&&p->boot&&p->content&&p->serial&&p->generation&&
 p->source->owns_application(p->source->ctx,p->generation,p->boot);}
static bool same_thread(const MarvelProductProcessCtor*p){return live(p)&&p->thread&&p->thread==SDL_ThreadID();}
static bool epoch(void*u,uint64_t g){MarvelProductProcessCtor*p=u;return live(p)&&g==p->generation;}
static bool source_load(void*u,uint64_t g,MarvelCookedBytes k){MarvelProductProcessCtor*p=u;return epoch(p,g)&&p->context&&p->content_root&&
 !strcmp(p->content_root,"Content")&&p->source->owns_actual_global_load(p->source->ctx,g,k);}
bool marvel_product_process_ctor_prepare(MarvelProductProcessCtor*p,const MarvelProductProcessCtorOps*o,MarvelProductGlobalServices*g,MarvelStage01NativeBootRuntime*b,MarvelStage01ProductGlobalContent*c,uint64_t gen,uint64_t*serial){
 if(!p||p->prepared||!o||!g||g->prepared||!b||b->prepared||b->manager.prepared||!c||c->prepared||!gen||!serial||
 !o->owns_application||!o->owns_actual_global_load||!o->owns_actual_initial_filter||!o->actual_exit||!o->owns_actual_use_global_write||!o->owns_application(o->ctx,gen,b))return false;
 *p=(MarvelProductProcessCtor){.source=o,.globals=g,.boot=b,.content=c,.generation=gen,.serial=serial,.prepared=true};
 p->content_ops=(MarvelStage01ProductGlobalContentOps){p,epoch,source_load};
 /* Mutex/cache storage reservation only, no source activation or load. */
 return marvel_stage01_product_global_content_prepare(c,&p->content_ops,gen)||fail(p);
}
bool marvel_product_process_exit(MarvelProductProcessCtor*p){
 if(!p||p!=exit_owner||!p->exit_registered||p->exit_called||!p->project||!p->source||!p->source->actual_exit)return false;
 p->exit_called=true;p->source->actual_exit(p->source->ctx,p->generation);return true;
}
static void source_exit_handler(void){if(exit_owner&&!exit_owner->exit_called)(void)marvel_product_process_exit(exit_owner);}
static bool context_idle(const MarvelProductProcessCtor*p){const MarvelBootContextManager*m=&p->boot->manager;MarvelProductContextSnapshot source={0};
 /* Original constructor initially stores5; original ContextManager.Init
  * later writes0 even with no ContextInfo or worker/request yet. Keep
  * actual shared source state and native manager equal across that edge. */
 return !p->boot->prepared&&!m->prepared&&!m->current&&!m->request_pending&&!m->worker&&
  marvel_product_context_state_read(&p->source_context_state,&source)&&!source.context&&!source.worker&&!source.handed_off&&
  source.loading_state==m->loading_state&&source.loading_state==(p->source_context_state.context_initialized?0u:5u);
}
bool marvel_product_process_ctor_visit(void*u,MarvelProductCtorStep s,MarvelCookedBytes b,uint64_t*out){
 MarvelProductProcessCtor*p=u;
 if(!live(p)||!p->globals->prepared||p->globals->generation!=p->generation||p->globals->serial!=p->serial||p->globals->content!=p->content||
 !out||*out||b.data||b.size||*p->serial==UINT64_MAX||!marvel_product_global_services_ctor_current(p->globals,s))return false;
 if(s==MARVEL_CTOR_PARIS_ENGINE){
  if(p->paris||p->boot->prepared||!nxIsDriveMounted('D')||!tmnxOriginalPreRendererInputStart())return fail(p);
  p->thread=SDL_ThreadID();if(!same_thread(p))return fail(p);*out=p->paris=++*p->serial;return true;
 }
 if(!same_thread(p)||!p->paris||!tmnxOriginalPreRendererInputReady())return fail(p);
 if(s==MARVEL_CTOR_PROJECT_CULTURE_EXIT){
  if(p->project||exit_owner||p->context||!setlocale(LC_ALL,"C")||strcmp(setlocale(LC_ALL,NULL),"C")||
     strcmp(localeconv()->decimal_point,".")||atexit(source_exit_handler))return fail(p);
  /* Original en-US managed source culture; native C locale projection for
   * invariant numeric/typed parsing, not an assertion of OS en-US locale. */
  p->project_name="Game";p->culture="en-US";p->exit_registered=true;exit_owner=p;*out=p->project=++*p->serial;return true;
 }
 if(s==MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT){
  if(!p->project||p->context||p->boot->prepared||p->boot->manager.prepared||p->boot->manager.current||
     p->content->count||p->content->source_bytes||p->message_lock||p->asset_registry_lock)return fail(p);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  /* Game.exe Paris .ctor #36 new ParisContentManager at 0x59 precedes
     native ContextManager ctor at 0x65. The original static Monitor
     initializer #9797 therefore precedes both ContextManager locks.
     Allocate exactly once at this real process source occurrence. */
  if(p->paris_content_cctor||p->paris_content_monitor)return fail(p);
  p->paris_content_monitor=SDL_CreateMutex();
  if(!p->paris_content_monitor)return fail(p);
  p->paris_content_cctor=true;
#endif
  p->message_lock=SDL_CreateMutex();p->asset_registry_lock=SDL_CreateMutex();
  if(!p->message_lock||!p->asset_registry_lock||p->message_lock==p->asset_registry_lock)return fail(p);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(p->paris_content_monitor==p->message_lock||p->paris_content_monitor==p->asset_registry_lock||
     p->paris_content_monitor==p->content->lock)return fail(p);
#endif
  p->content_root="Content";p->boot->manager.loading_state=5;p->loading_text=-1;p->delay_hide_splash=10;
  p->threaded_load=p->threaded_save=p->display_enabled=true;
  /* Original constructor owns an empty loading Animator; no ANM data or
   * clip is bound before actual later ContextManager.Init. */
  p->loading_animation=(Animator){.visible=true,.playSpeed=1,.marvelLoopingSound=-1};
  /* Original FadeFX constructor sets Black, remaining CLR default. */
  gContextFade=(ContextFade){.color={0,0,0,255}};
  *out=p->context=++*p->serial;
  if(!marvel_product_context_state_prepare(&p->source_context_state,p->boot,p->globals,p->context,p->generation,p->source->ctx,p->source->owns_actual_use_global_write))return fail(p);
  p->boot->source_context_state=&p->source_context_state;return context_idle(p);
 }
 return false;
}
bool marvel_product_process_ctor_owns(void*u,MarvelProductCtorStep s,uint64_t id){
 MarvelProductProcessCtor*p=u;if(!live(p)||!id||p->globals->generation!=p->generation||p->globals->serial!=p->serial)return false;
 if(s==MARVEL_CTOR_PARIS_ENGINE)return id==p->paris&&p->thread&&nxIsDriveMounted('D')&&tmnxOriginalPreRendererInputReady();
 if(s==MARVEL_CTOR_PROJECT_CULTURE_EXIT)return id==p->project&&exit_owner==p&&p->exit_registered&&p->project_name&&p->culture&&!strcmp(p->project_name,"Game")&&!strcmp(p->culture,"en-US");
 if(s==MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT)return id==p->context&&p->message_lock&&p->asset_registry_lock&&p->message_lock!=p->asset_registry_lock&&
  p->content->prepared&&p->content->ops==&p->content_ops&&p->globals->content==p->content&&p->threaded_load&&p->threaded_save&&
  p->boot->source_context_state==&p->source_context_state&&marvel_product_context_state_owns_boot(&p->source_context_state,p->boot,p->globals)&&p->content_root&&!strcmp(p->content_root,"Content")&&(p->boot->prepared||context_idle(p));
 return false;
}
bool marvel_product_process_ctor_bind_leaves(MarvelProductProcessCtor*p,MarvelProductGlobalProviderOps*o){
 if(!live(p)||!o||p->globals->prepared)return false;
 for(unsigned i=MARVEL_CTOR_PARIS_ENGINE;i<=MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT;i++){
   if(o->ctor[i].visit||o->ctor[i].owns||o->ctor[i].ctx)return false;
 }
 for(unsigned i=MARVEL_CTOR_PARIS_ENGINE;i<=MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT;i++)o->ctor[i]=(MarvelProductCtorLeaf){p,marvel_product_process_ctor_visit,marvel_product_process_ctor_owns};return true;
}
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_product_process_content_monitor_read(const MarvelProductProcessCtor*p,SDL_mutex**out){
 if(!p||!out||!p->paris_content_cctor||!p->paris_content_monitor||
    p->paris_content_monitor==p->message_lock||p->paris_content_monitor==p->asset_registry_lock||
    !p->content||p->paris_content_monitor==p->content->lock||
    !marvel_product_process_ctor_owns((void*)p,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT,p->context))return false;
 *out=p->paris_content_monitor;return true;
}
#endif
bool marvel_product_process_context_read(const MarvelProductProcessCtor*p,uint64_t*out,bool*load,bool*save){
 if(!p||!out||!load||!save||!marvel_product_process_ctor_owns((void*)p,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT,p->context))return false;
 *out=p->context;*load=p->threaded_load;*save=p->threaded_save;return true;
}
bool marvel_product_process_early_filter(MarvelProductProcessCtor*p,unsigned mode){
 if(!live(p)||!p->context||!context_idle(p)||p->initial_filter_applied||mode!=0||
   !p->source->owns_actual_initial_filter(p->source->ctx,p->context,mode))return fail(p);
 p->display_shader=p->display_data=NULL;p->early_filter=mode;p->initial_filter_applied=true;return true;
}
bool marvel_product_process_initial_filter_owns(const MarvelProductProcessCtor*p){return live(p)&&p->context&&p->initial_filter_applied&&!p->early_filter&&!p->display_shader&&!p->display_data;}
