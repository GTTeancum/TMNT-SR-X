#include "marvel_product_initial_save_owner.h"
#include "tmnx-original-save-slot.h"
#include <windows.h>
#include <math.h>
#include <limits.h>
#include <string.h>
static bool live(const MarvelProductInitialSaveOwner*p){return p&&p->prepared&&!p->failed&&p->globals&&p->globals->prepared&&!p->globals->failed&&p->ops&&p->ops->owns_actual_native_storage(p->ops->ctx,p->globals->storage,p->globals->generation);}
static bool fail(MarvelProductInitialSaveOwner*p){if(p)p->failed=true;return false;}
static bool next(MarvelProductInitialSaveOwner*p,uint64_t*out){if(!marvel_product_global_services_identity_begin(p->globals))return false;bool ok=*p->globals->serial<UINT64_MAX;if(ok)*out=++*p->globals->serial;return marvel_product_global_services_identity_end(p->globals)&&ok;}
bool marvel_product_initial_save_prepare(MarvelProductInitialSaveOwner*p,const MarvelProductInitialSaveOps*o,MarvelProductGlobalServices*g){
 if(!p||p->prepared||!g||!g->prepared||g->constructed||!g->serial||!o||!o->owns_actual_ctor||!o->owns_actual_native_storage||!o->read_actual_steam_initialized||!o->read_actual_threaded_save_system||!o->enter_actual_save_thread_type4||!o->owns_actual_save_thread_type4||!o->send_initial_done_loading9||!o->import_empty_original_ugc||!o->owns_ugc_import||!o->read_actual_startup_display||!o->apply_actual_initial_display_filter||!o->set_actual_initial_language||!o->login_actual_initial_network||!o->owns_initial_settings_tail)return false;
 *p=(MarvelProductInitialSaveOwner){.ops=o,.globals=g,.main_thread=SDL_ThreadID(),.current=-1,.prepared=true};return live(p)&&p->main_thread;
}
bool marvel_product_initial_save_supports(MarvelProductCtorStep v){return v==MARVEL_CTOR_SAVE_SYSTEM_INIT||v==MARVEL_CTOR_UGC_SAVE_REQUEST||v==MARVEL_CTOR_SETTINGS_SAVE_REQUEST||v==MARVEL_CTOR_BLOCK_SAVE_LOAD;}
static bool source_missing(MarvelInitialSaveKind k){
 unsigned long err=0;int r=k==MARVEL_INITIAL_SAVE_UGC?tmnxOriginalUGCSaveProbe("UGCSave.dat",&err):tmnxOriginalSettingsProbe("Settings.cfg",&err);
 return r==0&&err==ERROR_FILE_NOT_FOUND;
}
static bool row_owns(const MarvelProductInitialSaveOwner*p,unsigned i){
 if(!live(p)||!p->initialized||!p->lock||i>=p->count||i>=2)return false;
 const MarvelProductInitialSaveRow*r=p->rows+i;
 return r->identity&&r->player_index==INT_MAX&&r->local&&r->used&&!r->loaded&&!r->network_save&&!r->cloud_save&&
 r->version==(i==0?1:5)&&r->filename&&!strcmp(r->filename,i==0?"UGCSave.dat":"Settings.cfg")&&
 (r->done_loading?!r->request_load||p->current==(int)i:r->request_load);
}
bool marvel_product_initial_save_owns_done9(const MarvelProductInitialSaveOwner*p,uint64_t id){
 return live(p)&&p->loading&&p->load_thread_id==SDL_ThreadID()&&p->current>=0&&p->current<2&&id&&
 row_owns(p,(unsigned)p->current)&&p->rows[p->current].identity==id&&p->rows[p->current].request_load&&!p->rows[p->current].done_loading&&
 p->ops->owns_actual_save_thread_type4(p->ops->ctx,p,p->load_thread_id);
}
static bool load_one(MarvelProductInitialSaveOwner*p,unsigned i){
 MarvelProductInitialSaveRow*r=p->rows+i;p->current=(int)i;
 if(!row_owns(p,i)||!r->request_load||r->done_loading||!source_missing((MarvelInitialSaveKind)i))return false;
 /* Actual SaveSystem.Load missing path assigns Loaded=false, then
  * virtual DoneLoading; base SendMessage(null,9,null,0,0);
  * derived tail then original RequestLoad clears. */
 r->loaded=false;
 if(!marvel_product_initial_save_owns_done9(p,r->identity)||!p->ops->send_initial_done_loading9(p->ops->ctx,p,r->identity))return false;
 if(i==MARVEL_INITIAL_SAVE_UGC){
   if(!p->ops->import_empty_original_ugc(p->ops->ctx,p,r->identity,&p->ugc_import)||!p->ugc_import||!p->ops->owns_ugc_import(p->ops->ctx,r->identity,p->ugc_import))return false;
   r->version=1;
 }else{
   bool forced=false,vsync=false;int mode=0;float scale=0;
   if(!p->ops->read_actual_startup_display(p->ops->ctx,&forced,&mode,&scale,&vsync)||!isfinite(scale)||scale<0||!vsync||(forced&&(mode<0||mode>2)))return false;
   /* Actual fresh SettingsSaveGame defaults and source DoneLoading
    * display mode assignment, forced-mode optional consumed by source. */
   p->force_mode=forced;p->settings_display_mode=forced?mode:1;
   p->settings_renderer_scale=scale==0.f?5.f:scale;p->settings_vsync=vsync;
   if(!p->ops->apply_actual_initial_display_filter(p->ops->ctx,p,0)||
      !p->ops->set_actual_initial_language(p->ops->ctx,p,"")||
      !p->ops->login_actual_initial_network(p->ops->ctx,p,false))return false;
   p->settings_tail=true;
   if(!p->ops->owns_initial_settings_tail(p->ops->ctx,p))return false;
 }
 r->done_loading=true;r->request_load=false;++p->completed;p->current=-1;return true;
}
static int load_worker(void*u){
 MarvelProductInitialSaveOwner*p=u;if(!live(p)||!p->loading||p->count!=2||p->completed||p->current!=-1)return -1;
 p->load_thread_id=SDL_ThreadID();
 if(!p->load_thread_id||p->load_thread_id==p->main_thread||!p->ops->enter_actual_save_thread_type4(p->ops->ctx,p,p->load_thread_id)||!p->ops->owns_actual_save_thread_type4(p->ops->ctx,p,p->load_thread_id)||SDL_LockMutex(p->lock))return -1;
 /* BlockUntilPendingLoadComplete visits reverse, first Settings; DoLoad
  * starts actual thread whose Load visits all pending rows forward. */
 bool ok=load_one(p,0)&&load_one(p,1);
 if(SDL_UnlockMutex(p->lock))ok=false;return ok?0:-1;
}
bool marvel_product_initial_save_visit(void*u,MarvelProductCtorStep v,MarvelCookedBytes src,uint64_t*out){
 MarvelProductInitialSaveOwner*p=u;if(!live(p)||!out||src.data||src.size||SDL_ThreadID()!=p->main_thread||!marvel_product_initial_save_supports(v)||!marvel_product_global_services_ctor_current(p->globals,v)||!p->ops->owns_actual_ctor(p->ops->ctx,p,v))return fail(p);
 switch(v){
 case MARVEL_CTOR_SAVE_SYSTEM_INIT:
  if(p->initialized||p->identity||p->lock||!(p->lock=SDL_CreateMutex())||!next(p,&p->identity))return fail(p);
  /* Actual source SaveSystemBase..ctor publishes lock/list singleton,
   * original SaveSystem.Init stores company Tribute Games / project
   * MARVELCosmicInvasion. Private native mount is independently held. */
  p->company_name="Tribute Games";p->game_name="MARVELCosmicInvasion";
  p->initialized=true;*out=p->identity;break;
 case MARVEL_CTOR_UGC_SAVE_REQUEST:case MARVEL_CTOR_SETTINGS_SAVE_REQUEST:{
  unsigned i=v==MARVEL_CTOR_UGC_SAVE_REQUEST?0:1;bool steam=true;
  if(!p->initialized||p->count!=i||!p->ops->read_actual_steam_initialized(p->ops->ctx,&steam)||steam||
     (i==1&&p->globals->data->engine.save_slots!=1))return fail(p);
  MarvelProductInitialSaveRow*r=p->rows+i;
  *r=(MarvelProductInitialSaveRow){.version=i?5:1,.player_index=INT_MAX,.local=true,.used=true,.request_load=true,.filename=i?"Settings.cfg":"UGCSave.dat"};
  if(!next(p,&r->identity))return fail(p);++p->count;*out=r->identity;break;}
 case MARVEL_CTOR_BLOCK_SAVE_LOAD:{
  bool threaded=false;if(!p->initialized||p->count!=2||p->loading||p->joined||p->completed||!p->ops->read_actual_threaded_save_system(p->ops->ctx,&threaded)||!threaded||!p->rows[1].request_load)return fail(p);
  p->loading=true;++p->block_checks;
  p->load_thread=SDL_CreateThread(load_worker,"Load",p);if(!p->load_thread)return fail(p);
  int result=-1;SDL_WaitThread(p->load_thread,&result);p->load_thread=NULL;p->joined=true;p->loading=false;
  if(result||p->completed!=2||p->current!=-1||p->rows[0].request_load||p->rows[1].request_load||!p->settings_tail||!next(p,&p->load_receipt))return fail(p);
  ++p->block_checks;/* remaining reverse visit UGC now no request */
  p->loaded=true;*out=p->load_receipt;break;}
 default:return fail(p);
 }return marvel_product_initial_save_owns(p,v,*out)||fail(p);
}
bool marvel_product_initial_save_owns(void*u,MarvelProductCtorStep v,uint64_t id){
 MarvelProductInitialSaveOwner*p=u;if(!live(p)||!id||!p->initialized||!p->lock||!p->identity||!p->company_name||strcmp(p->company_name,"Tribute Games")||!p->game_name||strcmp(p->game_name,"MARVELCosmicInvasion"))return false;
 switch(v){
 case MARVEL_CTOR_SAVE_SYSTEM_INIT:return id==p->identity;
 case MARVEL_CTOR_UGC_SAVE_REQUEST:return row_owns(p,0)&&id==p->rows[0].identity;
 case MARVEL_CTOR_SETTINGS_SAVE_REQUEST:return row_owns(p,1)&&id==p->rows[1].identity;
 case MARVEL_CTOR_BLOCK_SAVE_LOAD:return id==p->load_receipt&&p->loaded&&p->joined&&!p->loading&&p->completed==2&&p->block_checks==2&&row_owns(p,0)&&row_owns(p,1)&&p->rows[0].done_loading&&p->rows[1].done_loading&&p->settings_tail&&p->ops->owns_ugc_import(p->ops->ctx,p->rows[0].identity,p->ugc_import)&&p->ops->owns_initial_settings_tail(p->ops->ctx,p);
 default:return false;}
}
bool marvel_product_initial_save_read_settings(void*u,uint64_t*out){MarvelProductInitialSaveOwner*p=u;if(!out||!live(p)||!marvel_product_initial_save_owns(p,MARVEL_CTOR_BLOCK_SAVE_LOAD,p->load_receipt))return false;*out=p->rows[1].identity;return true;}
bool marvel_product_initial_save_owns_fresh_settings(void*u,uint64_t id,uint64_t g){MarvelProductInitialSaveOwner*p=u;uint64_t actual=0;return live(p)&&g==p->globals->generation&&marvel_product_initial_save_read_settings(p,&actual)&&id==actual;}
bool marvel_product_initial_save_register_player(void*u,unsigned i,MarvelSourceSaveGame*s,uint64_t*out){
 MarvelProductInitialSaveOwner*p=u;if(!live(p)||!p->loaded||!s||!s->id||!out||i>=4||p->player_count!=i||s->player_index!=i||s->generation!=p->globals->generation||s->storage!=p->globals->storage||SDL_LockMutex(p->lock))return false;
 bool ok=true;for(unsigned j=0;j<i;++j)if(p->player_rows[j]==s||p->player_rows[j]->id==s->id)ok=false;
 if(ok)ok=next(p,p->player_receipts+i);if(ok){p->player_rows[i]=s;*out=p->player_receipts[i];++p->player_count;}
 if(SDL_UnlockMutex(p->lock))ok=false;return ok;
}
bool marvel_product_initial_save_owns_player(void*u,unsigned i,const MarvelSourceSaveGame*s,uint64_t id){
 MarvelProductInitialSaveOwner*p=u;return live(p)&&p->loaded&&i<4&&i<p->player_count&&s&&s==p->player_rows[i]&&id&&id==p->player_receipts[i]&&s->player_index==i&&s->storage==p->globals->storage&&s->generation==p->globals->generation;
}
