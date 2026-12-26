#include "marvel_product_main_notification_source.h"
#include "marvel_source_save_progress_owner.h"
#include "marvel_product_debug_owner.h"
#include <limits.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static MarvelProductGlobalServices*globals(const MarvelProductMainNotificationSource*n){return n->binding->app->globals;}
static MarvelProductMainBootOwner*main_owner(const MarvelProductMainNotificationSource*n){return n->binding->main;}
static bool live(const MarvelProductMainNotificationSource*n){
 if(!n||!n->prepared||n->failed||!n->ops||!n->ops->owns_actual_update||
    !n->binding||!n->binding->bound||n->binding->failed||n->binding->main_only||!n->binding->app||
    !n->title||!n->title->prepared||n->title->failed||n->title->postboot!=n->binding||
    !n->title->main||n->title->main->main!=n->binding->main||!n->eula||n->eula->request.title!=n->title||
    !n->catalog.ready||!n->binding->main||!n->binding->main->entered||n->binding->main->failed)return false;
 MarvelProductGlobalServices*g=globals(n);
 return g&&g->constructed&&!g->failed&&g->data&&g->debug&&g->game.data==n->catalog.source.data&&g->game.size==n->catalog.source.size&&
   g->data->game_source.data==g->game.data&&g->data->game_source.size==g->game.size&&
   marvel_stage01_product_global_content_owns(g->content,B("Global/GameSettings"),g->game,g->generation);
}
static MarvelProductMainMenuItem*item(MarvelProductMainMenuInit*m,uint64_t c,unsigned ordinal,const char*loc){
 MarvelProductMainMenuItem*out=NULL;
 for(size_t i=0;i<m->count;++i){MarvelProductMainMenuItem*q=m->items+i;
  if(q->control==c&&q->source_index==ordinal){
   if(out||q->type!=MARVEL_MAIN_NOTIFICATION_ITEM||!q->id||!q->loc||strcmp(q->loc,loc)||!q->notification_receipt||
      !m->ops->owns_notification||!m->ops->owns_notification(m->ops->ctx,m,q,q->notification_receipt))return NULL;
   out=q;
  }
 }
 return out;
}
static bool items_live(const MarvelProductMainNotificationSource*n){
 MarvelProductMainMenuInit*m=&main_owner(n)->main;
 return m->main_selection&&m->extras_selection&&n->matrix&&n->corps&&n->vault&&n->matrix!=n->corps&&n->matrix!=n->vault&&n->corps!=n->vault&&
   n->matrix==item(m,m->extras_selection->id,1,"mnuCosmicVault")&&n->corps==item(m,m->extras_selection->id,2,"mnuCorpsFiles")&&
   n->vault==item(m,m->main_selection->id,2,"mnuExtras");
}
bool marvel_product_main_notification_source_prepare(MarvelProductMainNotificationSource*n,const MarvelProductMainNotificationSourceOps*o,MarvelProductNativeTitleInput*t,MarvelProductPostbootRootBinding*b,MarvelProductEulaPopupRuntime*e){
 if(!n||n->prepared||!o||!o->owns_actual_update||!o->authority.owns_actual_source_occurrence||!o->authority.owns_actual_persisted_accepted_save||
    !t||!t->prepared||!b||!b->bound||b->failed||b->main_only||!b->app||!b->main||!b->app->globals||
    t->postboot!=b||!e||e->request.title!=t)return false;
 MarvelProductMainMenuInit*m=&b->main->main;MarvelProductGlobalServices*g=b->app->globals;
 if(!m->main_selection||!m->extras_selection||!marvel_product_main_menu_init_owns(m))return false;
 *n=(MarvelProductMainNotificationSource){.ops=o,.title=t,.binding=b,.eula=e};
 if(!marvel_original_main_notification_catalog_read(g->game,&n->catalog))return false;
 n->matrix=item(m,m->extras_selection->id,1,"mnuCosmicVault");
 n->corps=item(m,m->extras_selection->id,2,"mnuCorpsFiles");
 n->vault=item(m,m->main_selection->id,2,"mnuExtras");
 n->prepared=true;return live(n)&&n->matrix&&n->corps&&n->vault&&items_live(n);
}
bool marvel_product_main_notification_source_owns_player_getter(const MarvelProductMainNotificationSource*n){
 if(!live(n)||!n->updating||!n->player_getter_live||!n->visit)return false;
 const MarvelProductMainBootOwner*m=main_owner(n);
 const MarvelStage01ProductApplicationOwner*a=n->binding->app;
 return a->handed_off&&a->in_context_visit&&a->last_context==n->visit&&a->last_dispatch==n->visit&&
   m->flow->visit==n->visit&&n->binding->loader.source_inflight&&
   n->ops->owns_actual_update(n->ops->authority.ctx,n,(MarvelMainSectionSourceReadPhase)n->phase,n->visit);
}
static bool snapshot_owns(void*u,const MarvelSourceSaveGame*s,const MarvelSourceSaveProgressOwner*p){
 const MarvelProductMainNotificationSource*n=u;MarvelStage01ProductGlobalData*d=globals(n)->data;
 return n->updating&&!n->player_getter_live&&s==&d->save.save&&s->source_progress==p&&p->save_owner==&d->save&&
    p->source_save_lock==n->title->starter->core->saves->lock&&n->title->player==d->players.rows&&
    d->players.count==1&&s->owner==n->title->player->id&&s->id==n->title->player->save&&
    s->accepted_eula&&s->loaded&&s->used&&!s->request_load&&!s->request_save&&!s->request_merge&&!s->request_delete;
}
static bool actual_empty_contains(const MarvelSourceSaveGame*s,const SaveGuid*id,bool vault,bool*out){
 if(!s||!id||!out||!s->source_collections_constructed||!s->source_collections_reset||
    (vault?s->source_vault_count:s->source_corps_count))return false;
 /* Actual original List<Guid>.Contains against this retained empty
    source collection; nonempty list is not implemented by this owner. */
 *out=false;return true;
}
static bool snapshot(void*u,const MarvelSourceSaveGame*s,const MarvelSourceStageCompletion*const*rows,size_t nrows,const MarvelCookedBytes*cubes,size_t ncubes){
 MarvelProductMainNotificationSource*n=u;MarvelProductGlobalServices*g=globals(n);
 if(!rows||!cubes||nrows>64||ncubes>64||!snapshot_owns(n,s,s->source_progress)||
    !s->source_collections_constructed||!s->source_collections_reset||
    s->source_fresh_cube_count||s->source_vault_count||s->source_corps_count||!s->catalog||
    s->hero_count!=s->catalog->count||!s->hero_count||!n->matrix||!n->corps||!n->vault)return false;
 /* Current supported source collection owner retains actual empty
    _cosmicVaultUnlocks and _seenCorpsFiles. No invented membership for
    nonempty existing saves; that source owner must be supplied later. */
 int64_t xp=0;
 for(size_t i=0;i<s->hero_count;++i){
   if(!s->heroes[i].id||s->heroes[i].character!=s->catalog->rows[i]->character_info||s->heroes[i].total_xp<0)return false;
   xp+=s->heroes[i].total_xp;if(xp>INT32_MAX)return false;
 }
 bool cheat60=false;if(!marvel_product_debug_active(g->debug,60,&cheat60))return false;
 size_t unspent=0;if(!marvel_original_main_notification_unspent(&n->catalog,(int32_t)xp,ncubes,s->source_vault_count,cheat60,&unspent))return false;
 /* #2263 HasNotification setter literal backing write; exact source
    order matrix first, each Corps source row, then Corps and Vault. */
 n->matrix->has_notification=unspent>0;
 bool unseen=false;n->last_corp_visits=0;
 for(size_t i=0;i<n->catalog.corps_count;++i){
   bool unlocked=false,seen=false;
   if(!marvel_product_debug_active(g->debug,54,&unlocked))return false;
   if(!unlocked&&!actual_empty_contains(s,n->catalog.unlocking_vault+i,true,&unlocked))return false;
   if(unlocked){
     if(!actual_empty_contains(s,n->catalog.corps+i,false,&seen))return false;
     if(!seen)unseen=true;
   }
   ++n->last_corp_visits;
 }
 n->corps->has_notification=unseen;
 n->vault->has_notification=n->matrix->has_notification||n->corps->has_notification;
 return true;
}
bool marvel_product_main_notification_source_update(MarvelProductMainNotificationSource*n,MarvelMainSectionSourceReadPhase phase,uint64_t visit){
 if(!live(n)||n->updating||!visit||visit<n->last_visit||(visit==n->last_visit&&phase==n->last_phase)||
    !items_live(n)||!marvel_product_debug_owns(globals(n)->debug)||
    !marvel_product_main_section_source_read_authorize(n->title,n->binding,n->eula,&n->ops->authority,phase,visit)||
    !n->ops->owns_actual_update(n->ops->authority.ctx,n,phase,visit))return false;
 n->updating=true;n->phase=phase;n->visit=visit;n->player_getter_live=true;
 bool ok=marvel_product_main_notification_source_owns_player_getter(n)&&marvel_product_global_services_player_singleton(globals(n));
 n->player_getter_live=false;
 MarvelSourceSaveGame*s=&globals(n)->data->save.save;
 if(ok){
   MarvelSourceSaveProgressOwner*p=s->source_progress;
   ok=p&&marvel_source_save_progress_visit_snapshot(p,s,n,snapshot_owns,snapshot);
 }
 if(ok)ok=n->last_corp_visits==n->catalog.corps_count&&items_live(n)&&n->ops->owns_actual_update(n->ops->authority.ctx,n,phase,visit);
 n->updating=false;n->phase=0;n->visit=0;if(!ok){n->failed=true;return false;}
 n->last_visit=visit;n->last_phase=phase;return true;
}
