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
 !o->owns_application||!o->owns_actual_global_load||!o->owns_actual_initial_filter||!o->actual_exit||!o->owns_application(o->ctx,gen,b))return false;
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
static bool context_idle(const MarvelProductProcessCtor*p){const MarvelBootContextManager*m=&p->boot->manager;
 return !p->boot->prepared&&!m->prepared&&!m->current&&!m->request_pending&&!m->worker&&m->loading_state==5;}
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
  p->message_lock=SDL_CreateMutex();p->asset_registry_lock=SDL_CreateMutex();
  if(!p->message_lock||!p->asset_registry_lock||p->message_lock==p->asset_registry_lock)return fail(p);
  p->content_root="Content";p->boot->manager.loading_state=5;p->loading_text=-1;p->delay_hide_splash=10;
  p->threaded_load=p->threaded_save=p->display_enabled=true;p->use_global_content=false;
  /* Original constructor owns an empty loading Animator; no ANM data or
   * clip is bound before actual later ContextManager.Init. */
  p->loading_animation=(Animator){.visible=true,.playSpeed=1,.marvelLoopingSound=-1};
  /* Original FadeFX constructor sets Black, remaining CLR default. */
  gContextFade=(ContextFade){.color={0,0,0,255}};
  *out=p->context=++*p->serial;return context_idle(p);
 }
 return false;
}
bool marvel_product_process_ctor_owns(void*u,MarvelProductCtorStep s,uint64_t id){
 MarvelProductProcessCtor*p=u;if(!live(p)||!id||p->globals->generation!=p->generation||p->globals->serial!=p->serial)return false;
 if(s==MARVEL_CTOR_PARIS_ENGINE)return id==p->paris&&p->thread&&nxIsDriveMounted('D')&&tmnxOriginalPreRendererInputReady();
 if(s==MARVEL_CTOR_PROJECT_CULTURE_EXIT)return id==p->project&&exit_owner==p&&p->exit_registered&&p->project_name&&p->culture&&!strcmp(p->project_name,"Game")&&!strcmp(p->culture,"en-US");
 if(s==MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT)return id==p->context&&p->message_lock&&p->asset_registry_lock&&p->message_lock!=p->asset_registry_lock&&
  p->content->prepared&&p->content->ops==&p->content_ops&&p->globals->content==p->content&&p->threaded_load&&p->threaded_save&&
  !p->use_global_content&&p->content_root&&!strcmp(p->content_root,"Content")&&(p->boot->prepared||context_idle(p));
 return false;
}
bool marvel_product_process_ctor_bind_leaves(MarvelProductProcessCtor*p,MarvelProductGlobalProviderOps*o){
 if(!live(p)||!o||p->globals->prepared)return false;
 for(unsigned i=MARVEL_CTOR_PARIS_ENGINE;i<=MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT;i++){
   if(o->ctor[i].visit||o->ctor[i].owns||o->ctor[i].ctx)return false;
 }
 for(unsigned i=MARVEL_CTOR_PARIS_ENGINE;i<=MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT;i++)o->ctor[i]=(MarvelProductCtorLeaf){p,marvel_product_process_ctor_visit,marvel_product_process_ctor_owns};return true;
}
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
