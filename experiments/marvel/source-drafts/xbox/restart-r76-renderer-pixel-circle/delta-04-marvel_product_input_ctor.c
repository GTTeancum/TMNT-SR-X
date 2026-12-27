#include "marvel_product_input_ctor.h"
#include <SDL.h>
#include <string.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_process_ctor.h"
#endif
#ifdef TMNX_MARVEL_PRODUCT_BOOT_INPUT_CTOR
#include "tmnx-original-process.h"
#endif
static bool live(const MarvelProductInputCtor*p){return p&&p->prepared&&!p->failed&&p->ops&&p->globals&&p->globals->prepared&&!p->globals->failed&&p->main_thread;}
static bool fail(MarvelProductInputCtor*p){if(p)p->failed=true;return false;}
static bool next(MarvelProductInputCtor*p,uint64_t*out){if(!marvel_product_global_services_identity_begin(p->globals))return false;bool ok=*p->globals->serial<UINT64_MAX;if(ok)*out=++*p->globals->serial;return marvel_product_global_services_identity_end(p->globals)&&ok;}
bool marvel_product_input_ctor_prepare(MarvelProductInputCtor*p,const MarvelProductInputCtorOps*o,MarvelProductGlobalServices*g){
 if(!p||p->prepared||!o||!g||!g->prepared||g->constructed||!o->owns_actual_ctor||!o->owns_actual_input_backend||!o->read_actual_steam_initialized)return false;
 *p=(MarvelProductInputCtor){.ops=o,.globals=g,.main_thread=SDL_ThreadID(),.prepared=true};return live(p);
}
bool marvel_product_input_ctor_supports(MarvelProductCtorStep v){return v>=MARVEL_CTOR_INPUT_MANAGER&&v<=MARVEL_CTOR_INPUT_INIT;}
static bool source(MarvelProductInputCtor*p){return live(p)&&p->ops->owns_actual_input_backend(p->ops->ctx)&&(SDL_WasInit(SDL_INIT_GAMECONTROLLER)&SDL_INIT_GAMECONTROLLER)!=0;}
static bool actions(const MarvelProductInputCtor*p){
 const MarvelSourceInputRegistry*r=&p->globals->data->input;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 const MarvelProductProcessCtor*b=p->globals->binary_process;
 if(b){
  const MarvelSourceObjectCacheItem*list=NULL,*menu=NULL,*player=NULL;SDL_mutex*m=NULL;
  if(!marvel_product_process_content_monitor_read(b,&m)||SDL_LockMutex(m))return false;
  bool ok=!(!r->source_phased||r->source_serializing||r->source_set_count!=2||b->action_scope||b->action_completed!=3||b->action_manifest_bits!=7||
    !marvel_source_object_cache_lookup(&b->typed_global,"global/inputactionsets",&list)||list!=b->action_cache_item[0]||
    !marvel_source_object_cache_lookup(&b->typed_global,"inputactions/menu",&menu)||menu!=b->action_cache_item[1]||
    !marvel_source_object_cache_lookup(&b->typed_global,"inputactions/player",&player)||player!=b->action_cache_item[2]||
    !list||!menu||!player||list->object!=&r->source_list||menu->object!=&r->menu||player->object!=&r->player||
    list->object_identity!=r->source_list.identity||menu->object_identity!=r->set_identity[0]||player->object_identity!=r->set_identity[1]||
    menu->parent!=list||player->parent!=menu||r->source_sets[0]!=&r->menu||r->source_sets[1]!=&r->player);
  if(SDL_UnlockMutex(m)||!ok)return false;
 }
#endif
 return r->source_product_ctor&&r->id==p->action_manager&&r->generation==p->globals->generation&&r->ready&&!r->failed&&!r->visual_readonly&&r->record_count==32&&r->menu.action_count==17&&r->player.action_count==15&&r->menu.direction_count==2&&r->player.direction_count==2;
}
static bool directions(MarvelProductInputCtor*p,bool construct){
 if(!actions(p))return false;const MarvelSourceInputRegistry*r=&p->globals->data->input;
 for(unsigned i=0;i<4;++i){
  const MarvelCookedPlayerInputDirection*d=i<2?r->menu.directions+i:r->player.directions+i-2;
  if(!d->name.size||!r->direction_identity[i])return false;
  for(unsigned j=0;j<4;++j){
   /* Exact original serialized reference; no invented direction values. */
   size_t index=d->action[j];size_t base=i<2?0:17,limit=i<2?17:15;
   if(index>=limit||!r->record[base+index].identity)return false;
   if(construct){if(p->direction_wrapper[i][j]||!next(p,&p->direction_wrapper[i][j]))return false;p->direction_target[i][j]=r->record[base+index].identity;}
   else if(!p->direction_wrapper[i][j]||p->direction_target[i][j]!=r->record[base+index].identity)return false;
  }
 }return true;
}
bool marvel_product_input_ctor_visit(void*u,MarvelProductCtorStep v,MarvelCookedBytes b,uint64_t*out){
 MarvelProductInputCtor*p=u;if(!live(p)||SDL_ThreadID()!=p->main_thread||!out||!marvel_product_input_ctor_supports(v)||!marvel_product_global_services_ctor_current(p->globals,v)||!p->ops->owns_actual_ctor(p->ops->ctx,v))return fail(p);
 MarvelSourceInputRegistry*r=&p->globals->data->input;
 switch(v){
 case MARVEL_CTOR_INPUT_MANAGER:{
   /* Original InputManagerBase ctor reads actual new/old keyboard, mouse,
    * six gamepad slots. This native platform has four physical XID slots
    * only and no keyboard/mouse provider; remaining source slots absent.
    * Snapshot the real latest source scan, no event synthesis. */
   unsigned slots=0;bool xid=false;
   if(p->input_constructed||b.data||b.size||!source(p)||!tmnxOriginalPadTopology(&slots,&xid)||slots!=4||!xid)return fail(p);
   #ifdef TMNX_MARVEL_PRODUCT_BOOT_INPUT_CTOR
   if(!tmnxOriginalPreRendererInputScan())return fail(p);
#endif
   for(unsigned i=0;i<4;++i){if(!tmnxOriginalPadRead(i,p->initial_pad+i)||!p->initial_pad[i].scan_epoch||
       (i&&p->initial_pad[i].scan_epoch!=p->source_scan))return fail(p);p->source_scan=p->initial_pad[i].scan_epoch;}
   if(!next(p,&p->input_manager))return fail(p);p->game_active=true;p->japanese=false;p->input_constructed=true;*out=p->input_manager;break;}
 case MARVEL_CTOR_ACTION_MANAGER:
   if(!p->input_constructed||p->action_constructed||b.data||b.size||!marvel_product_global_services_identity_begin(p->globals))return fail(p);
   {bool ok=marvel_source_input_registry_product_ctor(r,p->globals->generation,p->globals->serial);
    if(!marvel_product_global_services_identity_end(p->globals)||!ok)return fail(p);}
   p->action_manager=r->id;p->action_constructed=true;*out=p->action_manager;break;
 case MARVEL_CTOR_ACTION_LOAD:
   if(!p->action_constructed||p->loaded||!b.data||b.data!=r->root.data||b.size!=r->root.size||!p->globals->data->input_loaded||!actions(p))return fail(p);
   p->loaded=true;*out=p->action_manager;break;
 case MARVEL_CTOR_ACTION_INIT:
   if(!p->loaded||p->initialized||b.data||b.size||!directions(p,true))return fail(p);p->initialized=true;*out=p->action_manager;break;
 case MARVEL_CTOR_ACTION_RESET:
   if(!p->initialized||p->reset||b.data||b.size||!directions(p,false))return fail(p);
   for(size_t i=0;i<32;++i)if(!r->record[i].was_just_reset)return fail(p);p->reset=true;*out=p->action_manager;break;
 case MARVEL_CTOR_INPUT_INIT:{
   /* Original InputManager.Init calls base literal return, then checks
    * actual SteamHelper.Initialized; false exits without Steam Input
    * initialization, callbacks, or invented logical controllers. */
   bool steam=true;if(!p->reset||p->input_initialized||b.data||b.size||!p->ops->read_actual_steam_initialized(p->ops->ctx,&steam)||steam||!source(p))return fail(p);
   p->input_initialized=true;*out=p->input_manager;break;}
 default:return fail(p);}
 return marvel_product_input_ctor_owns(p,v,*out)||fail(p);
}
bool marvel_product_input_ctor_owns(void*u,MarvelProductCtorStep v,uint64_t id){
 MarvelProductInputCtor*p=u;if(!live(p)||!id)return false;
 switch(v){
 case MARVEL_CTOR_INPUT_MANAGER:return p->input_constructed&&id==p->input_manager&&p->source_scan&&source(p);
 case MARVEL_CTOR_ACTION_MANAGER:return p->action_constructed&&id==p->action_manager&&p->globals->data->input.source_product_ctor&&p->globals->data->input.id==id;
 case MARVEL_CTOR_ACTION_LOAD:return p->loaded&&id==p->action_manager&&actions(p);
 case MARVEL_CTOR_ACTION_INIT:return p->initialized&&id==p->action_manager&&directions(p,false);
 case MARVEL_CTOR_ACTION_RESET:return p->reset&&id==p->action_manager&&p->initialized&&directions(p,false);
 case MARVEL_CTOR_INPUT_INIT:return p->input_initialized&&id==p->input_manager&&source(p);
 default:return false;}
}
