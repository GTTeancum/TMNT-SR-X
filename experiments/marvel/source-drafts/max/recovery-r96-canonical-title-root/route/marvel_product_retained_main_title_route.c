#include "marvel_product_retained_main_title_route.h"
#include "marvel_stage01_native_title_join.h"
#include "marvel_original_product_message_system.h"
#include "marvel_retained_main_network_loading_guard.h"
#include <string.h>
static bool save_first_visit(void*u,const MarvelProductPortSaveOwner*s,const MarvelSourceSaveGame*row,
 const MarvelSourcePlayer*p,uint64_t*out)
{return marvel_product_retained_main_title_route_owns_save_visit(u,s,row,p,out);}
static bool save_loading_visit(void*u,const MarvelProductPortSaveOwner*s,const MarvelProductLateSaveWorker*w,bool*out){
 const MarvelProductRetainedMainTitleRoute*r=u;
 return r&&s==r->save&&marvel_product_retained_main_save_loading(r,w,out);
}
static bool same_root(const MarvelProductRetainedMainTitleRoute*r){
 if(!r||!r->prepared||!r->binding||!r->binding->bound||r->binding->failed||
    !r->binding->main_only||!r->binding->app||!r->binding->source||
    !r->binding->source->owns_actual_application||!r->binding->source->owns_actual_application(r->binding->source->ctx,r->binding->app)||
    !r->title||!r->title->prepared||r->title->failed||!r->title->source||
    r->title->postboot!=r->binding||!r->title->main||!r->title->main->router||
    r->title->main->main!=r->binding->main||r->title->main->router->app!=r->binding->app||
    !r->title->starter||!r->runtime||!r->runtime->prepared||
    r->runtime->app!=r->binding->app||r->runtime->outer!=r->title->main->router->outer||
    !r->runtime->outer||r->runtime->paris!=r->runtime->outer->paris||
    !r->messages||r->messages->failed||!r->messages->constructed||
    r->title->main->router->messages!=r->messages||
    !r->save||!r->save->prepared||r->save->failed||!r->save->source||
    !r->progress||!r->progress->prepared||r->progress->failed||r->progress->bound!=4||
    r->progress->globals!=r->binding->app->globals||r->progress->late!=r->runtime->save||
    !r->save->source->owns_actual_root||r->save->worker!=r->runtime->save||
    !r->save->core||r->save->core!=r->runtime->core||r->save->core!=r->title->starter->core||
    !r->save->worker||r->save->worker->write_ops!=&r->save->ops||
    !r->save->worker->system||r->save->worker->system!=r->save->core->saves||
    !r->save->core->globals||r->save->core->globals!=r->binding->app->globals||
    r->messages->globals!=r->save->core->globals||r->messages->boot!=r->binding->app->boot||
    r->save->worker->players!=r->title->starter->saves||
    r->runtime->paris!=r->save->worker->paris)return false;
 const MarvelStage01ProductGlobalData*d=r->binding->app->globals->data;
 return d&&r->save->source->owns_actual_root(r->save->source->ctx,r->binding->app->globals)&&
    r->save->worker->players==d->player_saves&&r->messages->players==&d->players&&
    r->messages->players_identity==d->player_manager&&
    r->title->source->owns_actual_first_title_route;
}
bool marvel_product_retained_main_title_route_prepare(MarvelProductRetainedMainTitleRoute*r,
 const MarvelProductPostbootRootBinding*b,MarvelProductNativeTitleInput*t,
 MarvelProductParisRuntimeOwner*p,MarvelOriginalProductMessageSystem*m,MarvelProductPortSaveOwner*s,
 const MarvelProductStageSaveReadOwner*progress){
 if(!r||r->prepared||!b||!b->app||b->app->handed_off||!p||!p->outer||
    p->outer->outer_live||p->outer->fixed_live||!t||t->joined||t->preparing_join||
    t->joining||t->join_prepared||!s||s->first_title)return false;
 MarvelProductRetainedMainTitleRoute q={.binding=b,.title=t,.runtime=p,.messages=m,.save=s,.progress=progress,.prepared=true};
 if(!same_root(&q))return false;
 *r=q;
 r->save_first_ops=(MarvelProductPortSaveFirstTitleOps){.ctx=r,.initial=t->starter,.progress=progress,
    .registry=&b->registry,.owns_actual_first_title=save_first_visit,
    .read_actual_postboot_save_loading=save_loading_visit};
 if(!marvel_product_port_save_bind_first_title(s,&r->save_first_ops)){*r=(MarvelProductRetainedMainTitleRoute){0};return false;}
 return true;
}
static bool same_press(const MarvelFrontendTitlePress*a,const MarvelFrontendTitlePress*b){
 return a&&b&&a->pressed&&b->pressed&&a->visit==b->visit&&a->native_seat==b->native_seat&&
    a->input_type==b->input_type&&a->attachment_generation==b->attachment_generation;
}
static bool raw_title(const MarvelProductRetainedMainTitleRoute*r,const MarvelFrontendTitlePress*p){
 if(!same_root(r)||!p||!p->pressed||p->native_seat>=4||p->input_type!=(int32_t)p->native_seat||
    !p->attachment_generation||r->title->preparing_join||r->title->joining)return false;
 const MarvelProductMainBootOwner*m=r->binding->main;const MarvelProductNativeOuterFrame*f=r->runtime->outer;
 MarvelProductPostbootRegistrySnapshot x={0};
 if(!marvel_product_retained_main_input_read_current(r->binding,f,m,&x)||x.source.exiting||
    !marvel_product_retained_main_input_owns_context_tick(r->binding,f,m,p->visit,f->fixed_dt)||
    m->flow->main_state!=MARVEL_MAIN_TITLE||m->menu.state!=MARVEL_MAIN_TITLE||m->menu.disable_input||
    m->flow->visit!=p->visit||r->title->main->last_tick!=p->visit||
    !r->runtime->source_scan||r->runtime->source_scan!=r->title->main->raw_scan||
    r->runtime->last_input_fixed!=p->visit)return false;
 TmnxOriginalPadSample pad[4];MarvelFrontendTitlePress actual={0};
 for(unsigned i=0;i<4;i++){
    if(!tmnxOriginalPadRead(i,pad+i)||pad[i].scan_epoch!=r->runtime->source_scan||
       pad[i].scan_epoch!=r->runtime->pads[i].scan_epoch)return false;
 }
 return marvel_source_title_press_from_scan(pad,p->visit,&actual)&&same_press(p,&actual);
}
bool marvel_product_retained_main_title_route_owns_first(MarvelProductRetainedMainTitleRoute*r,
 const MarvelProductNativeTitleInput*n,const MarvelFrontendTitlePress*p,const MarvelSourcePlayer*old)
{
 if(!raw_title(r,p)||r->save->first_title!=&r->save_first_ops||r->preflight_live||r->preflight_old||n!=r->title||n->joined||n->join_prepared||!old||old!=n->starter->player)return false;
 MarvelStage01ProductGlobalData*d=r->binding->app->globals->data;
 MarvelSourcePlayerManager*m=&d->players;
 const MarvelSourceSaveGame*s=&d->save.save;
 if(m->count!=1||old!=m->rows||!old->initial_platform_player||old->started||
    !marvel_native_initial_player_owns_player(n->starter,m,old)||
    old->save!=s->id||r->save->worker->system->player_rows[0]!=s||
    !marvel_original_product_messages_can_remove_title_player(r->messages,old))return false;
 /* The exact root's real native Save owner must attest its supported
  * first routed write while no previous source mutation has occurred.
  * No storage write is made by this preflight. */
 r->preflight_press=*p;r->preflight_old=old;r->preflight_live=true;
 bool ok=marvel_product_port_save_owns_first_title(r->save,s,old);
 r->preflight_live=false;r->preflight_old=NULL;r->preflight_press=(MarvelFrontendTitlePress){0};
 return ok;
}
bool marvel_product_retained_main_title_route_owns_canonical(const MarvelProductRetainedMainTitleRoute*r,
 const MarvelProductNativeTitleInput*n,const MarvelSourceInputRegistry*i,MarvelCanonicalTitleJoinPhase phase)
{
 if(!same_root(r)||n!=r->title||!n->preparing_join||n->joined||n->joining||n->canonical_bound||
    n->canonical_globals!=r->binding->app->globals||n->canonical_visit!=n->visit||!n->canonical_visit||
    !n->canonical_old_id||!n->canonical_old_join||!n->canonical_save||r->save->first_title!=&r->save_first_ops)return false;
 const MarvelStage01ProductGlobalData*d=r->binding->app->globals->data;
 const MarvelProductNativeOuterFrame*f=r->runtime->outer;
 const MarvelProductMainBootOwner*m=r->binding->main;
 const MarvelSourceSaveGame*row=&d->save.save;
 if(i!=&d->input||i->shared_reset_bound||n->canonical_manager!=d->player_manager||n->canonical_save!=row->id||
    r->save->worker->system->player_rows[0]!=row||!r->save->worker->system->lock||
    !marvel_product_retained_main_input_owns_context_tick(r->binding,f,m,n->visit,f->fixed_dt)||
    m->flow->main_state!=MARVEL_MAIN_TITLE||m->menu.state!=MARVEL_MAIN_TITLE||m->menu.disable_input||
    m->flow->visit!=n->visit||n->main->last_tick!=n->visit||n->main->raw_scan!=n->scan||
    r->runtime->source_scan!=n->scan||r->runtime->last_input_fixed!=n->visit)return false;
 TmnxOriginalPadSample pad[4];MarvelFrontendTitlePress actual={0};
 for(unsigned k=0;k<4;k++)if(!tmnxOriginalPadRead(k,pad+k)||pad[k].scan_epoch!=n->scan||
     r->runtime->pads[k].scan_epoch!=n->scan)return false;
 if(!marvel_source_title_press_from_scan(pad,n->visit,&actual)||!same_press(&actual,&n->press)||
    r->messages->player_added3!=1||r->messages->title_player_added3||
    r->messages->last_added_visit!=n->canonical_old_join||!r->messages->last_added_initial)return false;
 bool before=phase==MARVEL_CANONICAL_TITLE_PRE_REMOVE;
 if(before){
    const MarvelSourcePlayer*old=n->starter->player;
    if(n->player_getter_visits||n->canonical_netinfo_pending||n->canonical_network||!old||
       d->players.count!=1||old!=d->players.rows||old->id!=n->canonical_old_id||
       old->join_visit!=n->canonical_old_join||!old->initial_platform_player||
       r->messages->player_removed5||!marvel_original_product_messages_can_remove_title_player(r->messages,old))return false;
 }else if(phase==MARVEL_CANONICAL_TITLE_BIND_ACTIONS){
    if(n->player_getter_visits!=2||n->player_getter_phase||!n->canonical_netinfo_pending||
       n->canonical_network!=n->main->router->network->manager||!n->starter->retired||n->starter->player||
       n->starter->retired_player_identity!=n->canonical_old_id||n->starter->remove_visit!=n->visit||
       d->players.count||i->controller||i->gameplay||r->messages->player_removed5!=1||
       r->messages->last_removed_visit!=n->canonical_old_join)return false;
 }else return false;
 if(SDL_LockMutex(r->save->worker->system->lock))return false;
 const bool ok=!row->accepted_eula&&!row->loaded&&!row->request_load&&!row->request_merge&&!row->request_delete&&
    (before?(row->used&&row->owner==n->canonical_old_id&&!row->save_disabled&&!row->request_save):
        (!row->used&&!row->owner&&row->save_disabled&&row->request_save));
 return SDL_UnlockMutex(r->save->worker->system->lock)==0&&ok;
}
bool marvel_product_retained_main_title_route_owns_save_visit(const MarvelProductRetainedMainTitleRoute*r,
 const MarvelProductPortSaveOwner*s,const MarvelSourceSaveGame*row,const MarvelSourcePlayer*old,uint64_t*out)
{
 if(!out||!r||!r->preflight_live||!old||old!=r->preflight_old||s!=r->save||
    !raw_title(r,&r->preflight_press)||old!=r->title->starter->player)return false;
 const MarvelStage01ProductGlobalData*d=r->binding->app->globals->data;
 if(row!=&d->save.save||old!=d->players.rows||d->players.count!=1||old->save!=row->id)return false;
 *out=r->preflight_press.visit;return true;
}
bool marvel_product_retained_main_title_route_join(MarvelProductRetainedMainTitleRoute*r,
 const MarvelFrontendTitlePress*p,unsigned*i,uint64_t*c,uint64_t*s)
{
 if(!i||!c||!s||!r||!r->title||r->title->joined||!r->title->starter||
    !marvel_product_retained_main_title_route_owns_first(r,r->title,p,r->title->starter->player))return false;
 /* Only genuine first physical title replacement in this source root
  * route. NativeTitleInput independently authenticates its registered
  * first capability before either original GetSingleton/RemoveAllPlayers
  * and then owns exactly ordered source mutation/message visits. An
  * actual later repeat title uses the separate existing repeat proof. */
 return marvel_product_native_title_input_prepare_join(r->title,p,i,c,s);
}
bool marvel_product_retained_main_save_loading(const MarvelProductRetainedMainTitleRoute*r,
 const MarvelProductLateSaveWorker*w,bool*out)
{
 if(!same_root(r)||!out||r->save->first_title!=&r->save_first_ops||w!=r->save->worker||w!=r->runtime->save||
    w->write_ops!=&r->save->ops||SDL_ThreadID()!=w->system->main_thread||
    !r->runtime->outer->outer_live||r->runtime->outer->fixed_live||
    r->binding->app->in_context_visit||r->binding->loader.source_inflight||
    !marvel_product_paris_tick_owns_source_visit(w->paris,MARVEL_PARIS_SAVE_TICK,
       r->runtime->outer->outer,0,w->paris->source_dt)||
    w->last_outer!=r->runtime->outer->outer)return false;
 MarvelProductPostbootRegistrySnapshot x={0};
 if(!marvel_product_retained_main_input_read_current(r->binding,r->runtime->outer,r->binding->main,&x))return false;
 /* Original #13442 actual per-row ContextManager.Loading source getter.
  * Same source formula #20019; never infer from Save readiness or network
  * status, never require the later Network.Tick occurrence. */
 return marvel_retained_main_network_loading_guard(x.source.handed_off,x.source.postboot_bound,x.loaded,
    x.source.worker!=0,x.source.worker_alive,x.source.just_done,x.source.loading_state,x.source.loading,out);
}
