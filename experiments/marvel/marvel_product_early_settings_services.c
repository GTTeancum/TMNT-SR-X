#include "marvel_product_early_settings_services.h"
#include <string.h>
static bool live(const MarvelProductEarlySettingsServices*p){return p&&p->prepared&&!p->failed&&p->save&&p->save->prepared&&!p->save->failed&&p->network&&p->network_ops&&p->ops;}
static bool fail(MarvelProductEarlySettingsServices*p){if(p)p->failed=true;return false;}
static bool next(MarvelProductEarlySettingsServices*p,uint64_t*out){MarvelProductGlobalServices*g=p->save->globals;if(!marvel_product_global_services_identity_begin(g))return false;bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;return marvel_product_global_services_identity_end(g)&&ok;}
static bool current(MarvelProductEarlySettingsServices*p,const MarvelProductInitialSaveOwner*s,MarvelInitialSaveKind k){
 return live(p)&&s==p->save&&s->loading&&s->load_thread_id==SDL_ThreadID()&&s->current==(int)k&&s->rows[k].request_load&&!s->rows[k].loaded&&
 p->ops->owns_current_original_settings_visit(p->ops->ctx,s,k);
}
bool marvel_product_early_settings_prepare(MarvelProductEarlySettingsServices*p,const MarvelProductEarlySettingsOps*o,MarvelProductInitialSaveOwner*s,MarvelProductLocalNetwork*n,const MarvelProductLocalNetworkOps*no){
 if(!p||p->prepared||!o||!s||!s->prepared||s->initialized||!n||n->prepared||!no||!o->owns_current_original_settings_visit||!o->read_actual_steam_initialized||!o->read_actual_editor_mode||!o->actual_local_datetime_now||!o->apply_actual_context_filter_zero||!o->owns_actual_context_filter_zero||!s->globals->frontend||!s->globals->frontend->prepared)return false;
 *p=(MarvelProductEarlySettingsServices){.ops=o,.save=s,.network=n,.network_ops=no,.loc=&s->globals->frontend->loc,.prepared=true};return live(p);
}
bool marvel_product_early_settings_import_ugc(void*u,const MarvelProductInitialSaveOwner*s,uint64_t save,uint64_t*out){
 MarvelProductEarlySettingsServices*p=u;if(!current(p,s,MARVEL_INITIAL_SAVE_UGC)||p->ugc_imported||!save||save!=s->rows[0].identity||!out)return fail(p);
 /* Original UGCSave..cctor initialized empty AllUGCBlobs (missing source
  * file guarantees no deserialization), UGCManager lazy ctor creates
  * actual mutex and empty item/queued-query lists, Import enumerates zero. */
 if(p->ugc_manager||p->ugc_lock||!next(p,&p->ugc_manager)||!(p->ugc_lock=SDL_CreateMutex())||!next(p,&p->ugc_import))return fail(p);
 p->ugc_imported=true;*out=p->ugc_import;return true;
}
bool marvel_product_early_settings_owns_ugc(void*u,uint64_t save,uint64_t receipt){
 MarvelProductEarlySettingsServices*p=u;return live(p)&&p->ugc_imported&&p->ugc_manager&&p->ugc_lock&&receipt&&receipt==p->ugc_import&&save==p->save->rows[0].identity&&!p->save->rows[0].loaded;
}
bool marvel_product_early_settings_filter(void*u,const MarvelProductInitialSaveOwner*s,unsigned f){
 MarvelProductEarlySettingsServices*p=u;if(!current(p,s,MARVEL_INITIAL_SAVE_SETTINGS)||p->filter_applied||f!=0||!p->ops->apply_actual_context_filter_zero(p->ops->ctx,&p->filter_context)||!p->filter_context||!p->ops->owns_actual_context_filter_zero(p->ops->ctx,p->filter_context))return fail(p);
 p->filter_applied=true;return true;
}
bool marvel_product_early_settings_language(void*u,const MarvelProductInitialSaveOwner*s,const char*lang){
 MarvelProductEarlySettingsServices*p=u;bool editor=true,steam=true;
 if(!current(p,s,MARVEL_INITIAL_SAVE_SETTINGS)||!p->filter_applied||!lang||*lang||p->loc_ctor||!p->ugc_imported||!p->loc||p->loc->loaded||p->loc->initialized||!p->ops->read_actual_editor_mode(p->ops->ctx,&editor)||editor||!p->ops->read_actual_steam_initialized(p->ops->ctx,&steam)||steam||!p->ops->actual_local_datetime_now(p->ops->ctx,&p->loc_last_load)||!next(p,&p->loc_manager)||!next(p,&p->locale_subscription))return fail(p);
 /* Exact original LocManager..ctor creates empty lists, language -1,
  * _languageToSet empty, current real DateTime.Now. Registers source UGC
  * ItemAdded subscriber; FetchUGC(Localization,1,"") hits real disabled
  * Steam UGC branch. SetLanguage(empty) does nothing before Loc.Init.
  * The SAME actual LocOwner is later populated by original Loc.Init. */
 p->loc->selected=-1;p->loc_ctor=true;p->loc_subscribed=true;p->ugc_fetch_reached=true;return true;
}
bool marvel_product_early_settings_login(void*u,const MarvelProductInitialSaveOwner*s,bool requested){
 MarvelProductEarlySettingsServices*p=u;
 if(!current(p,s,MARVEL_INITIAL_SAVE_SETTINGS)||requested||!p->loc_ctor||!p->ugc_fetch_reached||p->login_reached||p->network->prepared||!next(p,&p->network_manager))return fail(p);
 MarvelProductGlobalServices*g=s->globals;
 /* Original NetworkManagerBase.GetSingleton constructs/publishes actual
  * manager then source Init (authored HasOnlineMultiplayer=true creates
  * genuine PacketManager and 20 ordered base packet writer instances).
  * Actual native EOS transport unavailable, no remote request or login
  * result invented. Game packets/channels append later original visits. */
 if(!marvel_product_local_network_prepare(p->network,p->network_ops,g->engine,g->game,g->generation,p->network_manager,g->serial)||
    !marvel_product_local_network_login(p->network,false))return fail(p);
 p->login_reached=true;return true;
}
bool marvel_product_early_settings_owns_tail(void*u,const MarvelProductInitialSaveOwner*s){
 MarvelProductEarlySettingsServices*p=u;return live(p)&&s==p->save&&p->ugc_imported&&p->filter_applied&&p->filter_context&&
 p->ops->owns_actual_context_filter_zero(p->ops->ctx,p->filter_context)&&p->loc==&s->globals->frontend->loc&&p->loc_ctor&&p->loc_manager&&
 p->loc_subscribed&&p->locale_subscription&&p->ugc_fetch_reached&&p->login_reached&&p->network_manager&&p->network->prepared&&
 !p->network->failed&&p->network->manager==p->network_manager&&p->network->initialized;
}
