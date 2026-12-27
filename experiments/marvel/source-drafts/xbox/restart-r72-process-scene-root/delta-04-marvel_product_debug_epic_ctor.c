#include "marvel_product_debug_epic_ctor.h"
static bool live(const MarvelProductDebugEpicCtor*p){return p&&p->prepared&&!p->failed&&p->globals&&p->globals->prepared&&!p->globals->failed&&p->ops;}
static bool fail(MarvelProductDebugEpicCtor*p){if(p)p->failed=true;return false;}
static bool next(MarvelProductDebugEpicCtor*p,uint64_t*out){MarvelProductGlobalServices*g=p->globals;if(!marvel_product_global_services_identity_begin(g))return false;bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;return marvel_product_global_services_identity_end(g)&&ok;}
bool marvel_product_debug_epic_prepare(MarvelProductDebugEpicCtor*p,const MarvelProductDebugEpicOps*o,MarvelProductGlobalServices*g){if(!p||p->prepared||!o||!g||!g->prepared||g->constructed||!o->owns_actual_ctor||!o->read_actual_debug_config_absent||!o->read_actual_editor_mode||!o->read_actual_epic_provider||!o->initialize_actual_epic_platform)return false;*p=(MarvelProductDebugEpicCtor){.ops=o,.globals=g,.prepared=true};return live(p);}
bool marvel_product_debug_epic_supports(MarvelProductCtorStep v){return v==MARVEL_CTOR_DEBUG_SETTINGS||v==MARVEL_CTOR_EPIC_INIT;}
bool marvel_product_debug_epic_visit(void*u,MarvelProductCtorStep v,MarvelCookedBytes bytes,uint64_t*out){
 MarvelProductDebugEpicCtor*p=u;if(!live(p)||!out||bytes.data||bytes.size||!marvel_product_debug_epic_supports(v)||!marvel_product_global_services_ctor_current(p->globals,v)||!p->ops->owns_actual_ctor(p->ops->ctx,v))return fail(p);
 if(v==MARVEL_CTOR_DEBUG_SETTINGS){
  bool absent=false;if(p->debug_initialized||p->debug||!p->ops->read_actual_debug_config_absent(p->ops->ctx,&absent)||!absent||!next(p,&p->debug))return fail(p);
  /* Original GameDebugSettings.Create invokes Load(false), source absent
   * leaves singleton null. new GameDebugSettings -> DebugSettings ctor
   * constructs 11 original categories in order, exact nested records. */
  p->debug_timer=1.f;
  for(unsigned i=0;i<11;++i){if(!next(p,p->category+i))return fail(p);
   if(i==4){if(!next(p,&p->debug_info))return fail(p);p->filter_type="";p->filter_name="";p->specific_enemy_attack="";}
   if(i==9){if(!next(p,&p->network_log)||!next(p,&p->object_log))return fail(p);}
  }
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  /* #9244 LogOutput ctor and #9309 base ctor leave actual CLR
     Enabled and AssetLoading booleans false, no source setter. */
  p->log_output_enabled=false;p->log_output_asset_loading=false;
#endif
  p->cheat_display_activations=true;p->debug_initialized=true;/* source DebugSettings.Init literal ret */
  *out=p->debug;
 }else{
  bool editor=true,provider=true,success=true,available=true;
  if(p->epic_attempted||p->epic_visit||!p->ops->read_actual_editor_mode(p->ops->ctx,&editor)||editor||
     !p->ops->read_actual_epic_provider(p->ops->ctx,&provider)||provider||
     !p->ops->initialize_actual_epic_platform(p->ops->ctx,&available,&success)||available||success||!next(p,&p->epic_visit))return fail(p);
  /* Native compatible Epic platform absent. Original source Initialize
   * non-success returns immediately before _initialized/interface and any
   * account action. This is actual unavailable-platform projection, not
   * invented successful original EOS call. */
  p->epic_attempted=true;p->epic_available=available;p->epic_initialized=success;*out=p->epic_visit;
 }return marvel_product_debug_epic_owns(p,v,*out)||fail(p);
}
bool marvel_product_debug_epic_owns(void*u,MarvelProductCtorStep v,uint64_t id){
 MarvelProductDebugEpicCtor*p=u;if(!live(p)||!id)return false;
 if(v==MARVEL_CTOR_DEBUG_SETTINGS){
  if(!p->debug_initialized||id!=p->debug||p->debug_timer!=1.f||!p->cheat_display_activations||!p->debug_info||!p->network_log||!p->object_log||!p->filter_type||*p->filter_type||!p->filter_name||*p->filter_name||!p->specific_enemy_attack||*p->specific_enemy_attack)return false;
  for(unsigned i=0;i<11;++i)if(!p->category[i])return false;return true;
 }
 bool provider=true;return v==MARVEL_CTOR_EPIC_INIT&&id==p->epic_visit&&p->epic_attempted&&!p->epic_initialized&&!p->epic_available&&p->ops->read_actual_epic_provider(p->ops->ctx,&provider)&&!provider;
}

#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_product_debug_epic_asset_log_read(const MarvelProductDebugEpicCtor*p,bool*enabled,bool*assets){
 if(!p||!enabled||!assets||!p->category[9]||!marvel_product_debug_epic_owns((void*)p,MARVEL_CTOR_DEBUG_SETTINGS,p->debug))return false;
 *enabled=p->log_output_enabled;*assets=p->log_output_asset_loading;return true;
}
#endif
