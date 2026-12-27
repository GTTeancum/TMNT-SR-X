#include "marvel_product_native_title_input.h"
#include "marvel_stage01_native_title_join.h"
#include "marvel_product_eula_popup_owner.h"
#include "marvel_product_postboot_root_binding.h"
#include "marvel_product_process_player_rows_scope.h"
#include "marvel_product_mission_controller_scope.h"
#include "marvel_product_character_worker_rows_scope.h"
#include "marvel_product_character_controller_scope.h"
#include <string.h>
#include <math.h>
#include <stdlib.h>
static bool fail(MarvelProductNativeTitleInput*n){if(n)n->failed=true;return false;}
static MarvelProductGlobalServices *globals(const MarvelProductNativeTitleInput*n){return n->main->overlays->globals;}
static MarvelStage01ProductGlobalData *data(const MarvelProductNativeTitleInput*n){return globals(n)->data;}
static MarvelFrontendFlow *flow(const MarvelProductNativeTitleInput*n){return n->main->main->flow;}
static bool live(const MarvelProductNativeTitleInput*n){
 return n&&n->prepared&&!n->failed&&n->source&&n->main&&n->main->prepared&&!n->main->failed&&n->starter&&n->starter->prepared&&n->types&&n->types->prepared&&n->main->overlays&&n->main->overlays->prepared&&!n->main->overlays->failed&&
 n->main->router&&n->main->router->prepared&&n->main->router->main==n->main->main&&globals(n)&&globals(n)->constructed&&!globals(n)->failed&&n->starter->core->globals==globals(n)&&n->types->globals==globals(n)&&data(n)&&flow(n)&&!flow(n)->failed&&flow(n)->players==&data(n)->players;
}
static bool postboot_current(const MarvelProductNativeTitleInput*n,uint64_t id){
 const MarvelProductPostbootRootBinding*b=n->postboot;
 const MarvelStage01ProductApplicationOwner*a=n->main->router->app;
 MarvelProductPostbootRegistrySnapshot x={0};
 return b&&b->prepared&&b->bound&&!b->failed&&b->app==a&&b->main==n->main->main&&
    a->postboot_bound&&a->handed_off&&a->boot->handed_off&&a->source->postboot_ctx==b&&
    b->registry.app==a&&b->registry.loader==&b->loader&&b->loader.app==a&&
    b->loader.main_thread==SDL_ThreadID()&&a->contexts&&!a->contexts->pending&&!a->contexts->loader_worker&&
    marvel_product_postboot_registry_read(&b->registry,&x)&&x.loaded&&x.kind==MARVEL_NY_NATIVE_MAIN_MENU&&
    x.source.handed_off&&x.source.postboot_bound&&x.source.kind==MARVEL_BOOT_MAIN&&
    x.source.loading_state==5&&!x.source.loading&&!x.source.worker&&!x.source.worker_alive&&!x.source.just_done&&
    x.source.context==id&&x.source.ticket==n->main->main->ticket&&x.source.actual_source_object==n->main->main;
}
static bool retained_phase(const MarvelProductNativeTitleInput*n,MarvelRetainedTitleInputPhase phase,uint64_t v,float dt,uint64_t scan){
 if(!n->main->router->app->handed_off)return true;
 return scan&&postboot_current(n,n->main->main->context)&&n->source->owns_retained_source_input&&
    n->source->owns_retained_source_input(n->source->ctx,n,n->postboot,phase,v,dt,scan);
}
static bool current(const MarvelProductNativeTitleInput*n,uint64_t id){
 if(!live(n)||!id||n->main->main->context!=id||!n->main->main->entered||flow(n)->current.actual_context!=id||
 !n->main->main->registry||!n->main->main->registry->current||n->main->main->registry->current->actual_source_object!=n->main->main)return false;
 return marvel_stage01_native_boot_registry_owns_registered(n->main->main->registry,MARVEL_BOOT_MAIN,id,n->main->main->ticket)&&
    (!n->main->router->app->handed_off||postboot_current(n,id));
}
static bool fixed(const MarvelProductNativeTitleInput*n,uint64_t v,float dt){
 return current(n,n->main->main->context)&&v&&marvel_product_native_outer_owns_fixed(n->main->router->outer,v,dt);
}
static bool press_same(const MarvelFrontendTitlePress*a,const MarvelFrontendTitlePress*b){
 return a&&b&&a->pressed&&b->pressed&&a->visit==b->visit&&a->native_seat==b->native_seat&&a->input_type==b->input_type&&a->attachment_generation==b->attachment_generation;
}
static bool proof_press(const MarvelProductNativeTitleInput*n,const MarvelFrontendTitlePress*r){
 if(!live(n)||!r||!current(n,n->main->main->context)||!fixed(n,r->visit,n->main->router->outer->fixed_dt)||
 flow(n)->main_state!=MARVEL_MAIN_TITLE||flow(n)->visit!=r->visit||n->main->last_tick!=r->visit||n->main->main->menu.disable_input||!r->pressed||!r->attachment_generation||r->native_seat>=4||r->input_type!=(int32_t)r->native_seat)return false;
 TmnxOriginalPadSample p[4];MarvelFrontendTitlePress actual={0};
 for(unsigned i=0;i<4;i++)if(!tmnxOriginalPadRead(i,p+i)||p[i].scan_epoch!=n->main->raw_scan)return false;
 return marvel_source_title_press_from_scan(p,r->visit,&actual)&&press_same(r,&actual)&&
    retained_phase(n,MARVEL_RETAINED_TITLE_MAIN_TICK,r->visit,n->main->router->outer->fixed_dt,n->main->raw_scan);
}
static bool reserve(MarvelProductNativeTitleInput*n,unsigned count,uint64_t*out){
 MarvelProductGlobalServices*g=globals(n);if(!out||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<=UINT64_MAX-count;if(ok){*out=*g->serial;*g->serial+=count;}
 return marvel_product_global_services_identity_end(g)&&ok;
}
static bool next(void*u,uint64_t*out){MarvelProductNativeTitleInput*n=u;uint64_t base=0;if(!live(n)||!out||*out||!reserve(n,1,&base))return false;*out=base+1;return true;}
static bool process_frame(void*u,uint64_t manager,uint64_t controller,uint64_t visit){
 MarvelProductNativeTitleInput*n=u;
 if(n&&n->character_worker_ticking)return !n->failed&&n->ticking&&n->frame_live&&n->character_worker_rows&&
    n->source_frame==visit&&n->controller.id==controller&&n->character_worker_rows->title==n&&
    marvel_product_character_worker_rows_owns(n->character_worker_rows,manager,controller,visit);
 return n&&!n->failed&&n->process_worker_ticking&&n->ticking&&n->frame_live&&n->process_rows&&
    n->source_frame==visit&&n->controller.id==controller&&n->process_rows->title==n&&
    marvel_product_process_player_rows_owns(n->process_rows,manager,controller,visit);
}
static bool process_game_frame(void*u,uint64_t controller,uint64_t manager,uint64_t visit)
{return process_frame(u,manager,controller,visit);}
static MarvelSourceInputRegistry *controller_input(MarvelProductNativeTitleInput*n){
 if(n&&n->character_scope&&n->character_scope->frame_live)
    return n->canonical_globals&&n->canonical_globals->data&&
       marvel_product_character_controller_owns_frame(n->character_scope,n->character_scope->context,n->source_frame)?&n->canonical_globals->data->input:NULL;
 if(n&&n->mission_scope&&n->mission_scope->frame_live)
    return n->canonical_globals&&n->canonical_globals->data&&
       marvel_product_mission_controller_owns_frame(n->mission_scope,n->mission_scope->context,n->source_frame)?&n->canonical_globals->data->input:NULL;
 if(n&&(n->process_worker_ticking||n->character_worker_ticking)){
    return n->canonical_globals&&n->canonical_globals->data&&
       process_frame(n,n->canonical_manager,n->controller.id,n->source_frame)?&n->canonical_globals->data->input:NULL;
 }
 return live(n)?&data(n)->input:NULL;
}
static bool menu(void*u,const MarvelSourceMenuCatalog*c){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_owns_menu(i,c);}
static bool custom(void*u,uint64_t id,const MarvelSourceMenuAction*a,size_t*out){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_menu_custom_count(i,id,a,out);}
static bool over(void*u,uint64_t id,const MarvelSourceMenuAction*a,bool*out){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_menu_override_present(i,id,a,out);}
static bool priority(void*u,uint64_t id,const MarvelSourceMenuAction*a,bool*out){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_menu_priority_absent(i,id,a,out);}
static bool actual_frame_scan(const MarvelProductNativeTitleInput*,uint64_t*);
static bool retained_context_frame(const MarvelProductNativeTitleInput*,uint64_t,float);
static bool retained_player_frame(const MarvelProductNativeTitleInput*n,uint64_t v,float dt){
 if(!n->main->router->app->handed_off)return true;
 uint64_t scan=0;return actual_frame_scan(n,&scan)&&retained_phase(n,MARVEL_RETAINED_TITLE_PLAYER_TICK,v,dt,scan);
}
static bool frame(void*u,uint64_t id,uint64_t v){
 MarvelProductNativeTitleInput*n=u;
 if(n&&n->character_scope&&n->character_scope->frame_live)
    return !n->failed&&n->frame_live&&n->source_frame==v&&marvel_product_character_controller_owns_frame(n->character_scope,id,v);
 if(n&&n->mission_scope&&n->mission_scope->frame_live)
    return !n->failed&&n->frame_live&&n->source_frame==v&&marvel_product_mission_controller_owns_frame(n->mission_scope,id,v);
 /* Only original accepting fixed's subsequent process source Tick may
    still own the already-open context token after the pending write. */
 if(n&&n->process_worker_ticking&&n->process_rows&&n->process_rows->observation.accepted_fixed){
    const MarvelProductProcessPlayerRowsScope*s=n->process_rows;
    const MarvelSourceControllerOwner*c=&n->controller;
    return id==s->old_context&&id==n->context&&v==s->accepted_visit&&c->frame_active&&!c->player_tick_manager&&
       c->context==id&&c->visit==v&&c->input.live&&c->input.active.source_context==id&&!c->input.active.source_player_manager&&
       c->input.active.visit==v&&c->input.raw.scan_epoch==s->scan&&process_frame(n,n->canonical_manager,c->id,v);
 }
 return live(n)&&n->joined&&n->frame_live&&id==n->context&&v==n->source_frame&&current(n,id)&&
 (n->ticking?n->source->owns_actual_player_manager_tick(n->source->ctx,v,n->tick_dt):fixed(n,v,n->main->router->outer->fixed_dt))&&
 (!n->main->router->app->handed_off||
  (n->ticking?retained_player_frame(n,v,n->tick_dt):
    retained_context_frame(n,v,n->main->router->outer->fixed_dt)));
}
static bool sets(void*u,uint64_t id,const MarvelSourceMenuCatalog*m,const MarvelCookedPlayerInputCatalog*p){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_owns_sets(i,id,m,p);}
static bool game_frame(void*u,uint64_t id,uint64_t c,uint64_t v){MarvelProductNativeTitleInput*n=u;return id==n->controller.id&&frame(n,c,v);}
static bool game_priority(void*u,uint64_t id,const MarvelCookedPlayerInputAction*a,bool j,bool*out){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_player_priority(i,id,a,j,out);}
static bool game_custom(void*u,uint64_t id,const MarvelCookedPlayerInputAction*a,size_t*out){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_player_custom_count(i,id,a,out);}
static bool game_over(void*u,uint64_t id,const MarvelCookedPlayerInputAction*a,bool*out){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_player_override_present(i,id,a,out);}
static bool game_pause(void*u,uint64_t id){MarvelSourceInputRegistry*i=controller_input(u);return i&&marvel_source_input_game_pause_absent(i,id);}
static bool game_tick(void*u,uint64_t id,uint64_t v){MarvelProductNativeTitleInput*n=u;
 if(n&&n->character_scope&&n->character_scope->frame_live)
    return n->ticking&&n->character_scope->rows_live&&id==n->controller.id&&frame(n,n->character_scope->context,v);
 if(n&&n->mission_scope&&n->mission_scope->frame_live)
    return n->ticking&&n->mission_scope->rows_live&&id==n->controller.id&&frame(n,n->mission_scope->context,v);
 if(n&&(n->process_worker_ticking||n->character_worker_ticking))return process_frame(n,n->canonical_manager,id,v);
 return n->ticking&&id==n->controller.id&&frame(n,n->context,v);
}
static bool canonical_bind(void*u,const MarvelSourceInputRegistry*i){
 MarvelProductNativeTitleInput*n=u;
 return live(n)&&n->preparing_join&&!n->joined&&!n->joining&&n->canonical_netinfo_pending&&n->canonical_visit==n->visit&&
   n->canonical_globals==globals(n)&&i==&data(n)->input&&n->player_getter_visits==2&&!n->player_getter_phase&&
   proof_press(n,&n->press)&&n->source->owns_actual_canonical_title_join&&
   n->source->owns_actual_canonical_title_join(n->source->ctx,n,i,MARVEL_CANONICAL_TITLE_BIND_ACTIONS);
}
static MarvelSourceInputRegistry*canonical_actions(MarvelProductNativeTitleInput*n,uint64_t c){
 MarvelSourceInputRegistry*i=controller_input(n);
 return i&&n->canonical_bound&&n->joined&&n->canonical_complete&&c==n->controller.id&&n->frame_live&&i->shared_reset_bound?i:NULL;
}
static bool shared_menu_read(void*u,uint64_t c,const MarvelSourceMenuAction*a,bool*out){
 MarvelSourceInputRegistry*i=canonical_actions(u,c);return i&&marvel_source_input_shared_menu_reset_read(i,c,a,out);
}
static bool shared_menu_tick(void*u,uint64_t c,const MarvelSourceMenuAction*a){
 MarvelSourceInputRegistry*i=canonical_actions(u,c);return i&&marvel_source_input_shared_menu_reset_tick(i,c,a);
}
static bool shared_player_read(void*u,uint64_t c,const MarvelCookedPlayerInputAction*a,bool*out){
 MarvelSourceInputRegistry*i=canonical_actions(u,c);return i&&marvel_source_input_shared_player_reset_read(i,c,a,out);
}
static bool shared_player_tick(void*u,uint64_t c,const MarvelCookedPlayerInputAction*a){
 MarvelSourceInputRegistry*i=canonical_actions(u,c);return i&&marvel_source_input_shared_player_reset_tick(i,c,a);
}
static bool remove_owns(void*u,uint64_t v,const MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;return n&&n->preparing_join&&v==n->visit&&proof_press(n,&n->press)&&marvel_native_initial_player_owns_player(n->starter,&data(n)->players,p);
}
static bool remove_message(void*u,const MarvelSourcePlayer*p){MarvelProductNativeTitleInput*n=u;return marvel_product_native_title_input_owns_removed5(n,p)&&n->source->send_actual_removed5(n->source->ctx,p);}
bool marvel_product_native_title_input_owns_removed5(void*u,const MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;return live(n)&&n->preparing_join&&proof_press(n,&n->press)&&
   (n->removing_physical?(n->joined&&p==n->player&&p->hero_limit==2&&p->heroes[0].character_index==-1&&p->heroes[1].character_index==-1&&
      marvel_product_native_title_input_owns_player(n,&data(n)->players,p)):
     marvel_native_initial_player_owns_removed5(n->starter,p));
}
bool marvel_product_native_title_input_prepare(MarvelProductNativeTitleInput*n,const MarvelProductNativeTitleInputOps*o,MarvelProductNativeMainServices*m,MarvelNativeInitialPlayer*i,MarvelProductOriginalTypeRegistry*t){
 if(!n||n->prepared||!o||!o->owns_actual_player_manager_tick||!o->send_actual_removed5||!o->read_actual_context_ready||!m||!m->prepared||!i||!i->prepared||!t||!t->prepared)return false;
 *n=(MarvelProductNativeTitleInput){.source=o,.main=m,.starter=i,.types=t,.prepared=true};
 return true;
}
bool marvel_product_native_title_input_bind_postboot(MarvelProductNativeTitleInput*n,const MarvelProductPostbootRootBinding*b){
 if(!live(n)||!b||n->postboot||!n->source->owns_retained_source_input||!b->prepared||!b->bound||b->failed||
    b->app!=n->main->router->app||b->main!=n->main->main||b->app->handed_off||b->app->boot->handed_off||
    !b->app->postboot_bound||b->app->source->postboot_ctx!=b||b->registry.app!=b->app||b->loader.app!=b->app||
    b->loader.main_thread!=SDL_ThreadID()||n->main->router->outer->outer_live||n->main->router->outer->fixed_live||
    !current(n,n->main->main->context)||n->joining||n->preparing_join||n->frame_live)return false;
 n->postboot=b;return true;
}
static bool actual_frame_scan(const MarvelProductNativeTitleInput*n,uint64_t*out){
 TmnxOriginalPadSample p={0};
 if(!out||!n->joined||!tmnxOriginalPadRead(n->controller.native_seat,&p)||!p.attached||
    p.attachment_generation!=n->controller.attachment_generation||!p.scan_epoch)return false;
 *out=p.scan_epoch;return true;
}
static bool retained_context_frame(const MarvelProductNativeTitleInput*n,uint64_t v,float dt){
 if(!n->main->router->app->handed_off)return true;
 uint64_t scan=0;
 return actual_frame_scan(n,&scan)&&
    (retained_phase(n,MARVEL_RETAINED_TITLE_MAIN_TICK,v,dt,scan)||
     retained_phase(n,MARVEL_RETAINED_TITLE_POPUP_TICK,v,dt,scan));
}
static bool remove_physical(MarvelProductNativeTitleInput*n){
 MarvelStage01ProductGlobalData*d=data(n);MarvelSourcePlayerManager*m=&d->players;MarvelSourcePlayer*p=n->player;MarvelSourceSaveGame*s=&d->save.save;
 if(!n->joined||!n->preparing_join||n->removing_physical||n->ticking||!n->source->owns_actual_repeat_title_route||
    !n->source->owns_actual_repeat_title_route(n->source->ctx,n)||!marvel_product_native_title_input_owns_player(n,m,p)||
    p->started||p->hero_limit!=2||p->heroes[0].character_index!=-1||p->heroes[1].character_index!=-1||s->accepted_eula)return false;
 /* Existing live source UI objects retain the old Controller ID after
  * PlayerInfo.Dispose. Preserve its genuine stable association, never
  * provide retired physical input from this record. */
 MarvelProductRetiredTitleController*old=calloc(1,sizeof*old);
 if(!old)return false;
 *old=(MarvelProductRetiredTitleController){.id=n->controller.id,.player=p->id,.join_visit=p->join_visit,.attachment_generation=n->controller.attachment_generation,.context=n->context,.source_generation=globals(n)->generation,.native_seat=n->controller.native_seat};
 if(!m->source_player_lock||!n->starter->core->saves->lock||SDL_LockMutex(m->source_player_lock)){free(old);return false;}
 n->removing_physical=true;bool ok=false;
 /* Source actual Message5 before list removal/Save mutation. */
 if(!marvel_product_native_title_input_owns_removed5(n,p)||!n->source->send_actual_removed5(n->source->ctx,p))goto end;
 if(SDL_LockMutex(n->starter->core->saves->lock))goto end;
 if(!s->used||s->owner!=p->id||s->save_disabled||s->accepted_eula||m->count!=1||p!=m->rows||
    d->input.controller!=&n->controller||d->input.gameplay!=&n->gameplay){SDL_UnlockMutex(n->starter->core->saves->lock);goto end;}
 s->request_save=true;s->ready=false;s->save_disabled=true;s->used=false;s->owner=0;
 if(SDL_UnlockMutex(n->starter->core->saves->lock))goto end;
 /* Prior Popup.Tick can have opened the old controller's observation
  * THIS fixed visit. End only that native frame before registry detach;
  * source global Action owner persists, no invented Reset/Tick. */
 if(n->frame_live){if(!n->controller.frame_active||n->source_frame!=n->visit)goto end;marvel_source_controller_end(&n->controller);n->frame_live=false;}
 else if(n->controller.frame_active)goto end;
 p->save=0;p->live=false;d->input.controller=NULL;d->input.gameplay=NULL;--m->count;*p=(MarvelSourcePlayer){0};
 old->next=n->retired;n->retired=old;old=NULL;
 n->player=NULL;n->active_set=NULL;n->joined=false;n->join_prepared=false;n->join_token=0;
 n->wait_ready=false;n->wait_ready_visit=0;n->wait_ready_save=0;n->wait_ready_eula=false;
 n->controller=(MarvelSourceControllerOwner){0};n->gameplay=(MarvelSourceGameplayController){0};ok=true;
end:
 n->removing_physical=false;if(SDL_UnlockMutex(m->source_player_lock))ok=false;free(old);return ok;
}
static bool first_route(MarvelProductNativeTitleInput*n,const MarvelFrontendTitlePress*r){
 MarvelStage01ProductGlobalData*d=data(n);MarvelSourcePlayerManager*m=&d->players;
 MarvelSourceSaveOwner*o=&d->save;const MarvelSourcePlayer*p=n->starter->player;
 if(!n->source->owns_actual_first_title_route||m->count!=1||p!=m->rows||
    !marvel_native_initial_player_owns_player(n->starter,m,p)||!p->initial_platform_player||p->started||
    p->hero_limit!=2||p->heroes[0].character_index!=-1||p->heroes[1].character_index!=-1||
    p->save!=o->save.id||marvel_product_player_saves_find(n->starter->saves,p->save)!=o||
    !n->starter->core->saves->lock||SDL_LockMutex(n->starter->core->saves->lock))return false;
 /* Capability of implemented fresh port-native route, not a substitute
    for the later original #1875 SaveBase.Ready and ContextManager.Ready. */
 const MarvelSourceSaveGame*s=&o->save;
 bool ok=o->source_product_ctor&&o->source_ctor_complete&&o->source_load_complete&&!o->pending_source_load&&
   s->used&&s->owner==p->id&&!s->save_disabled&&!s->accepted_eula&&!s->loaded&&
   !s->request_load&&!s->request_save&&!s->request_merge&&!s->request_delete;
 if(SDL_UnlockMutex(n->starter->core->saves->lock)||!ok)return false;
 return n->source->owns_actual_first_title_route(n->source->ctx,n,r,p)&&proof_press(n,r);
}
/* Original Game.exe #1869 IL0278 then IL0282 are two actual GetSingleton
   visits around RemoveAllPlayers; no early new manager or getter replay. */
static bool owns_wait_player_getter(const MarvelProductNativeTitleInput*n){
 const uint64_t v=n->wait_getter_visit;
 const MarvelProductMainBootOwner*m=n->main->main;
 const float dt=n->main->router->outer->fixed_dt;
 if(!n->wait_getter_phase||n->wait_getter_phase>3||n->wait_getter_phase!=n->wait_getter_visits+1||
    n->preparing_join||n->joining||n->player_getter_phase||!v||flow(n)->visit!=v||
    flow(n)->main_state!=MARVEL_MAIN_WAIT_SAVE||m->menu.state!=MARVEL_MAIN_WAIT_SAVE||
    n->main->last_tick!=v||!fixed(n,v,dt)||!marvel_stage01_native_boot_registry_owns_tick(m->registry,m->context,v,dt)||
    !n->frame_live||n->source_frame!=v||!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player))return false;
 if(n->main->router->app->handed_off){
    uint64_t scan=0;if(!actual_frame_scan(n,&scan)||!retained_phase(n,MARVEL_RETAINED_TITLE_MAIN_TICK,v,dt,scan))return false;
 }
 return true;
}
bool marvel_product_native_title_input_owns_player_getter(const MarvelProductNativeTitleInput*n){
 if(!live(n))return false;
 if(n->wait_getter_phase)return owns_wait_player_getter(n);
 if(!n->preparing_join||n->joining||!proof_press(n,&n->press)||
    !n->context||n->context!=n->main->main->context||n->visit!=n->press.visit)return false;
 const MarvelStage01ProductGlobalData*d=data(n);const MarvelSourcePlayerManager*m=&d->players;
 if(!d->players_ready||!d->players_constructed||!m->id||m->id!=d->player_manager||
    !marvel_source_players_owns_constructor(m,d->player_manager,false))return false;
 if(n->player_getter_phase==1&&n->player_getter_visits==0)
    return m->count==1&&(n->joined?marvel_product_native_title_input_owns_player(n,m,n->player):
       marvel_native_initial_player_owns_player(n->starter,m,n->starter->player));
 if(n->player_getter_phase==2&&n->player_getter_visits==1)
    return !m->count&&!n->joined&&!d->input.controller&&!d->input.gameplay;
 return false;
}
static bool player_getter(MarvelProductNativeTitleInput*n,unsigned phase){
 if(n->player_getter_phase||phase!=n->player_getter_visits+1||phase>2)return false;
 n->player_getter_phase=phase;
 bool ok=marvel_product_native_title_input_owns_player_getter(n)&&marvel_product_global_services_player_singleton(globals(n));
 n->player_getter_phase=0;if(ok)++n->player_getter_visits;return ok;
}
bool marvel_product_native_title_input_prepare_join(void*u,const MarvelFrontendTitlePress*r,unsigned*out_player,uint64_t*out_controller,uint64_t*out_save){
 MarvelProductNativeTitleInput*n=u;
 if(!live(n)||!out_player||!out_controller||!out_save||n->preparing_join||n->joining||(!n->joined&&n->join_prepared)||!proof_press(n,r))return false;
 const bool canonical=n->source->owns_actual_canonical_title_join!=NULL;
 /* The current optional source root is genuine FIRST physical title only. */
 if(canonical&&(n->joined||n->canonical_bound||data(n)->input.shared_reset_bound))return false;
 if(n->joined?(!n->source->owns_actual_repeat_title_route||!n->source->owns_actual_repeat_title_route(n->source->ctx,n)):
    !first_route(n,r))return false;
 MarvelStage01ProductGlobalData*d=data(n);MarvelProductGlobalServices*g=globals(n);
 bool connected=true;const MarvelProductOriginalType*controller_type=NULL,*player_type=NULL;
 if(!marvel_product_local_network_connected(n->main->router->network,&connected)||connected||!d->players_ready||
 !d->engine.share_save_per_account||d->engine.max_players!=4||d->engine.save_slots!=1||
 !marvel_product_original_types_lookup(n->types,MARVEL_TYPE_LOCAL_CONTROLLER,&controller_type)||!controller_type||
 !marvel_product_original_types_lookup(n->types,MARVEL_TYPE_PLAYER_INFO,&player_type)||!player_type||
 !marvel_product_player_saves_owns(n->starter->saves))return fail(n);
 n->press=*r;n->visit=r->visit;n->scan=n->main->raw_scan;n->context=n->main->main->context;n->preparing_join=true;n->player_getter_visits=0;
 if(canonical){
    const MarvelSourcePlayer*old=n->starter->player;
    if(!old||old!=d->players.rows||d->players.count!=1||!old->id||!old->join_visit||old->save!=d->save.save.id)return fail(n);
    n->canonical_globals=g;n->canonical_visit=n->visit;n->canonical_old_id=old->id;n->canonical_old_join=old->join_visit;
    n->canonical_save=old->save;n->canonical_manager=d->player_manager;
    if(!n->source->owns_actual_canonical_title_join(n->source->ctx,n,&d->input,MARVEL_CANONICAL_TITLE_PRE_REMOVE))return fail(n);
 }
 if(!player_getter(n,1))return fail(n);
 if(n->joined){if(!remove_physical(n)||d->players.count)return fail(n);}
 else if(d->players.count&&(!marvel_native_initial_player_remove_for_title(n->starter,r->visit,n,remove_owns,remove_message)||d->players.count))return fail(n);
 if(d->players.count||d->input.controller||d->input.gameplay||d->save.save.used||d->save.save.accepted_eula||
 marvel_product_player_saves_find(n->starter->saves,d->save.save.id)!=&d->save)return fail(n);
 if(!player_getter(n,2))return fail(n);
 if(canonical){
    const MarvelProductLocalNetwork*network=n->main->router->network;
    size_t members=0;bool host=false,connected=true;
    /* Original AddPlayer #10310 calls GetAvailableNetworkUser #10307:
       actual empty member list then its null result. Original IsHost
       #10926 returns true disconnected; independent IsConnected false
       skips AddLocalGuest. This occurs before the Controller ctor. */
    if(!network||!marvel_product_local_network_read_member_count(network,&members)||members||
       !marvel_product_local_network_read_is_host(network,&host)||!host||
       !marvel_product_local_network_connected(network,&connected)||connected)return fail(n);
    n->canonical_network=network->manager;n->canonical_netinfo_pending=true;
    if(!marvel_source_input_registry_bind_shared_resets(&d->input,n,canonical_bind))return fail(n);
    n->canonical_bound=true;
 }
 /* Original disconnected local FindAvailableID sees an actual empty
  * roster and native no network user. First available source PlayerID0. */
 uint64_t local=0;unsigned count=(unsigned)d->input.menu.action_count+1+18;
 if(!reserve(n,count,&local))return fail(n);uint64_t end=local+count;
 n->menu_ops=(MarvelSourceControllerOwnerOps){n,menu,custom,over,priority,frame,marvel_stage01_xbox_fna_virtual_buttons,marvel_stage01_xbox_fna_axis_just,marvel_stage01_xbox_menu_held_value,NULL};
 n->game_ops=(MarvelSourceGameplayControllerOps){n,sets,game_frame,game_priority,game_custom,game_over,game_pause,game_tick};
 if(canonical){
    n->menu_ops.read_actual_shared_reset=shared_menu_read;n->menu_ops.tick_actual_shared_action=shared_menu_tick;
    n->game_ops.read_actual_shared_reset=shared_player_read;n->game_ops.tick_actual_shared_action=shared_player_tick;
 }
 if(!marvel_source_controller_create(&n->controller,&local,r->native_seat,r->attachment_generation,&d->input.menu,&n->menu_ops)||
 !marvel_source_input_registry_bind_controller(&d->input,&n->controller)||
 !marvel_source_gameplay_controller_bind(&n->gameplay,&n->controller,&d->input.player,&n->game_ops,&local)||local!=end||
 !marvel_source_input_registry_bind_gameplay(&d->input,&n->gameplay)||g->failed)return fail(n);
 if(canonical){
    /* Actual MenuController ctor initializes this flag true and real
       FNA SomeonePressedSomething returned source input handle zero. */
    n->source_test_controller_disconnection=true;n->source_input_handle=0;
 }
 /* Actual source local title AddPlayer uses a separate globally
  * allocated occurrence token, never compares its raw Paris fixed visit
  * ordinal to the earlier platform AddPlayer token in the global domain. */
 if(!next(n,&n->join_token)||n->join_token<=d->players.last_join)return fail(n);
 n->preparing_join=false;n->join_prepared=true;*out_player=0;*out_controller=n->controller.id;*out_save=d->save.save.id;return true;
}
bool marvel_product_native_title_input_owns_join(void*u,uint64_t v,unsigned i,uint64_t c,uint64_t s){
 MarvelProductNativeTitleInput*n=u;return live(n)&&n->join_prepared&&n->joining&&!n->joined&&!n->constructing&&v==n->join_token&&n->player_getter_visits==2&&!n->player_getter_phase&&!i&&c==n->controller.id&&s==data(n)->save.save.id&&
 proof_press(n,&n->press)&&!data(n)->players.count&&data(n)->input.controller==&n->controller&&data(n)->input.gameplay==&n->gameplay&&!data(n)->save.save.used;
}
static bool mark(void*u,const MarvelSourceSaveGame*s,uint64_t id){MarvelProductNativeTitleInput*n=u;return live(n)&&n->joining&&n->constructing&&n->constructing->id==id&&n->constructing->save==s->id&&s==&data(n)->save.save&&proof_press(n,&n->press);}
static bool before_reset(void*u,MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;MarvelStage01ProductGlobalData*d=data(n);
 if(!n->joining||n->constructing||p!=d->players.rows||p->controller!=n->controller.id||p->save!=d->save.save.id)return false;
 n->constructing=p;
 if(n->canonical_bound){
    if(!n->canonical_netinfo_pending||n->canonical_visit!=n->visit||n->canonical_globals!=globals(n)||
       n->canonical_manager!=d->player_manager||n->canonical_save!=p->save||
       n->canonical_network!=n->main->router->network->manager||p->source_net_info_assigned)return false;
    /* Original #10310 IL1e1 virtual PlayerInfo.set_NetInfo #10255.
       Assign genuine null from the preceding actual member-count branch,
       before source SetReady and MarkSaveUsed (not CLR null inference). */
    p->source_net_info=NULL;p->source_net_info_assigned=true;n->canonical_netinfo_pending=false;
 }
 MarvelProductContextSnapshot s={0};
 if(!marvel_product_context_state_read(&n->starter->core->process->source_context_state,&s)||s.context!=n->context||s.kind!=MARVEL_BOOT_MAIN||s.ticket!=n->main->main->ticket||s.actual_source_object!=n->main->main)return false;
 const MarvelStage01NativeBootContextInfo*c=n->main->main->registry->current;
 if(!c||c->id!=s.context||c->ticket!=s.ticket||c->actual_source_object!=s.actual_source_object||!c->type.data||!c->type.size)return false;
 p->source_ready_context=c->type;const uint8_t*comma=memchr(c->type.data,',',c->type.size);if(comma)p->source_ready_context.size=(size_t)(comma-c->type.data);
 if(!n->starter->core->saves->lock||SDL_LockMutex(n->starter->core->saves->lock))return false;
 /* Exact source MarkSaveUsed(true) before actual virtual PlayerInfo.Reset.
  * Same genuine product Save ctor may be reached before disk-load Ready;
  * do not require or fabricate readiness or clear pending RequestSave. */
 bool ok=marvel_source_save_mark_initial_used(&d->save,p->save,p->id,n,mark);
 return !SDL_UnlockMutex(n->starter->core->saves->lock)&&ok;
}
bool marvel_product_native_title_input_owns_added3(void*u,const MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;return live(n)&&n->joining&&n->constructing==p&&p&&p==data(n)->players.rows&&data(n)->players.count==1&&p->live&&p->local&&!p->started&&!p->initial_platform_player&&p->controller==n->controller.id&&p->save==data(n)->save.save.id&&p->join_visit==n->join_token&&p->hero_limit==2&&p->heroes[0].character_index==-1&&p->heroes[1].character_index==-1&&data(n)->save.save.used&&data(n)->save.save.owner==p->id&&proof_press(n,&n->press);
}
bool marvel_product_native_title_input_add(void*u,uint64_t v,unsigned i,uint64_t c,uint64_t s,MarvelSourcePlayer**out){
 MarvelProductNativeTitleInput*n=u;if(!live(n)||!out||!n->join_prepared||n->joining||n->joined||v!=n->visit||!n->join_token)return false;
 n->joining=true;
 if(!marvel_source_players_add_local_title(&data(n)->players,n->join_token,i,c,s,n,before_reset,next,&n->player)||n->player!=n->constructing)return fail(n);
 if(n->canonical_bound){
    if(n->canonical_netinfo_pending||!n->player->source_net_info_assigned||n->player->source_net_info)return fail(n);
    n->canonical_complete=true;
 }
 n->joining=false;n->constructing=NULL;n->joined=true;*out=n->player;return true;
}
bool marvel_product_native_title_input_owns_process_row(const MarvelProductNativeTitleInput*n,const MarvelSourcePlayerManager*m,const MarvelSourcePlayer*p){
 if(!n||!n->canonical_complete||!n->canonical_bound||!n->joined||n->canonical_netinfo_pending||
    !n->canonical_globals||!n->canonical_globals->data||!n->canonical_globals->generation||!m||!p)return false;
 const MarvelStage01ProductGlobalData*d=n->canonical_globals->data;
 return m==&d->players&&m->id==n->canonical_manager&&m->count==1&&p==n->player&&p==m->rows&&p->live&&p->local&&
    !p->initial_platform_player&&!p->started&&p->id&&p->save==n->canonical_save&&p->join_visit==n->join_token&&
    p->controller==n->controller.id&&p->hero_limit==2&&p->heroes[0].character_index==-1&&p->heroes[1].character_index==-1&&
    p->source_net_info_assigned&&!p->source_net_info&&n->source_test_controller_disconnection&&!n->source_input_handle&&
    d->input.shared_reset_bound&&d->input.controller==&n->controller&&d->input.gameplay==&n->gameplay&&
    n->gameplay.controller==p->controller&&n->gameplay.menu==&n->controller;
}
bool marvel_product_native_title_input_owns_player(const MarvelProductNativeTitleInput*n,const MarvelSourcePlayerManager*m,const MarvelSourcePlayer*p){
 return live(n)&&n->joined&&p&&p==n->player&&m==&data(n)->players&&m->count==1&&p==m->rows&&p->live&&p->local&&!p->initial_platform_player&&p->controller==n->controller.id&&p->save==data(n)->save.save.id&&n->controller.live&&!n->controller.failed&&n->gameplay.live&&!n->gameplay.failed&&n->gameplay.controller==p->controller&&data(n)->input.controller==&n->controller&&data(n)->input.gameplay==&n->gameplay&&data(n)->save.save.used&&data(n)->save.save.owner==p->id&&(!n->canonical_bound||marvel_product_native_title_input_owns_process_row(n,m,p));
}
bool marvel_product_native_title_input_set_controller(void*u,uint64_t id,const MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;if(!marvel_product_native_title_input_owns_player(n,&data(n)->players,p)||!current(n,id)||!proof_press(n,&n->press))return false;
 /* Exact source MenuContext.set_Controller only backing-field write.
  * Original title state visual and FSM.ChangeState follow this source
  * operation in the actual Main source flow. */
 if(!marvel_product_menu_context_set_controller(&n->main->main->menu,p->controller))return fail(n);
 flow(n)->menu=&data(n)->input.menu;flow(n)->input=&n->controller.input.menu;return true;
}
bool marvel_product_native_title_input_commit_wait(void*u,uint64_t id,const MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;
 if(!marvel_product_native_title_input_owns_player(n,&data(n)->players,p)||!current(n,id)||
 !fixed(n,n->visit,n->main->router->outer->fixed_dt)||flow(n)->visit!=n->visit||flow(n)->main_state!=MARVEL_MAIN_WAIT_SAVE||
 flow(n)->participant!=p->id||flow(n)->controller!=p->controller||flow(n)->save!=p->save||
 n->main->main->menu.state!=1||n->main->main->menu.controller!=p->controller)return false;
 /* Original StateTitleScreen #1869 reaches FSM.ChangeState(2) after
  * label alpha/Visible writes, before PlaySound. Native source FSM
  * reaches same new state/HasChanged for this fixed MenuContext tail. */
 n->main->main->menu.state=2;n->main->main->menu.fsm_has_changed=true;return true;
}
/* Exact original SaveBase.Ready #13374 (RequestLoad/Save/Merge/Delete)
 * and separate PlayerSave.AcceptedEULA #13359 backing getter. Original
 * Game.exe #1875 MemberRef 0x798 SaveBase.Ready, 0x799 ContextManager.Ready
 * and ONLY THEN 0x79a PlayerSave.AcceptedEULA. */
static bool same_local_save(const MarvelProductNativeTitleInput*n,uint64_t s){
 const MarvelSourceSaveOwner*o=&data(n)->save;const MarvelSourcePlayer*p=n->player;
 return o->live&&!o->failed&&o->source_product_ctor&&o->source_ctor_complete&&!o->visual_readonly&&o->save.id==s&&
    p&&p->save==s&&o->save.used&&o->save.owner==p->id&&marvel_product_player_saves_find(n->starter->saves,s)==o;
}
bool marvel_product_native_title_input_owns_unaccepted_ready_save(const MarvelProductNativeTitleInput*n,uint64_t s){
 if(!n||!current(n,n->context)||flow(n)->main_state!=MARVEL_MAIN_WAIT_SAVE||
    !marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||
    !n->starter->core->saves->lock||SDL_LockMutex(n->starter->core->saves->lock))return false;
 const MarvelSourceSaveGame*x=&data(n)->save.save;
 bool ok=same_local_save(n,s)&&!x->accepted_eula&&!x->request_load&&!x->request_save&&!x->request_merge&&!x->request_delete;
 return SDL_UnlockMutex(n->starter->core->saves->lock)==0&&ok;
}
static bool wait_player_getter(MarvelProductNativeTitleInput*n,unsigned phase){
 if(n->wait_getter_phase||phase!=n->wait_getter_visits+1||phase>3)return false;
 n->wait_getter_phase=phase;
 bool ok=marvel_product_native_title_input_owns_player_getter(n)&&marvel_product_global_services_player_singleton(globals(n));
 n->wait_getter_phase=0;if(ok)++n->wait_getter_visits;return ok;
}
bool marvel_product_native_title_input_ready(void*u,uint64_t c,uint64_t s,bool*ready,bool*eula){
 MarvelProductNativeTitleInput*n=u;bool context_ready=false;
 if(!ready||!eula||!current(n,n->context)||flow(n)->main_state!=MARVEL_MAIN_WAIT_SAVE||!fixed(n,flow(n)->visit,n->main->router->outer->fixed_dt)||!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||c!=n->controller.id||s!=data(n)->save.save.id||
 !n->starter->core->saves->lock||n->wait_getter_phase||flow(n)->visit<=n->wait_getter_visit)return false;
 n->wait_getter_visit=flow(n)->visit;n->wait_getter_visits=0;
 /* Original #1875 IL0027 first PlayerManager/LocalHost presence branch;
    supported one-local route has genuine actual source player. Do not
    infer a null player or implement disconnected source branch here. */
 if(!wait_player_getter(n,1)||!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||
    !wait_player_getter(n,2)||SDL_LockMutex(n->starter->core->saves->lock))return false;
 /* Original IL0040 second PlayerManager/LocalHost before SaveBase.Ready. */
 bool ok=same_local_save(n,s);
 const MarvelSourceSaveGame*x=&data(n)->save.save;
 if(ok)*ready=!x->request_load&&!x->request_save&&!x->request_merge&&!x->request_delete;
 if(SDL_UnlockMutex(n->starter->core->saves->lock)||!ok)return false;
 n->wait_ready=false;n->wait_ready_visit=0;n->wait_ready_save=0;n->wait_ready_eula=false;*eula=false;
 if(!*ready)return true; /* Original LocalHost SaveBase.Ready first */
 if(!n->source->read_actual_context_ready(n->source->ctx,n->context,&context_ready))return false;
 *ready=context_ready;if(!*ready)return true; /* Exact actual Fader Ready */
 /* Original third LocalHost/Save getter then AcceptedEULA, after true
  * context Ready. Same real player's Save owner/read lock. Never write. */
 if(!wait_player_getter(n,3)||!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||SDL_LockMutex(n->starter->core->saves->lock))return false;
 ok=same_local_save(n,s);if(ok)*eula=x->accepted_eula;
 if(SDL_UnlockMutex(n->starter->core->saves->lock)||!ok)return false;
 n->wait_ready=true;n->wait_ready_visit=flow(n)->visit;n->wait_ready_save=s;n->wait_ready_eula=*eula;return true;
}
bool marvel_product_native_title_input_begin_context(MarvelProductNativeTitleInput*n,uint64_t v,float dt){
 if(!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||!fixed(n,v,dt)||n->frame_live||v<=n->source_frame||!retained_context_frame(n,v,dt))return false;
 n->source_frame=v;n->frame_live=true;if(!marvel_source_controller_begin(&n->controller,n->context,v))return fail(n);return true;
}
bool marvel_product_native_title_input_player_tick(MarvelProductNativeTitleInput*n,uint64_t v,float dt){
 const char*active=n?atomic_load_explicit(&n->active_set,memory_order_relaxed):NULL;
 if(!n||!active||strcmp(active,"Menu")||!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||!isfinite(dt)||dt<0||n->ticking||v<=n->source_tick||
 !n->source->owns_actual_player_manager_tick(n->source->ctx,v,dt))return false;
 if(!retained_player_frame(n,v,dt))return false;
 n->ticking=true;n->tick_dt=dt;n->source_tick=v;
 if(!n->frame_live){n->source_frame=v;n->frame_live=true;if(!marvel_source_controller_begin(&n->controller,n->context,v))return fail(n);}
 if(n->source_frame!=v||!data(n)->players.source_player_lock||SDL_LockMutex(data(n)->players.source_player_lock))return fail(n);
 /* Source PlayerInfo.Tick NetInfo null. Actual BaseController.Menu
  * ActivateSet backend has no Steam. Physical disconnect unsupported
  * until source Popup disconnect path is implemented. */
 TmnxOriginalPadSample p={0};bool ok=tmnxOriginalPadRead(n->controller.native_seat,&p)&&p.attached&&p.attachment_generation==n->controller.attachment_generation&&
 marvel_source_controller_source_tick(&n->controller,v,dt)&&marvel_source_gameplay_controller_tick(&n->gameplay,v,dt);
 if(SDL_UnlockMutex(data(n)->players.source_player_lock))ok=false;
 marvel_source_controller_end(&n->controller);n->frame_live=false;n->ticking=false;return ok||fail(n);
}
bool marvel_product_native_title_input_bind_mission_scope(MarvelProductNativeTitleInput*n,MarvelProductMissionControllerScope*s)
{
 if(!n||!s||n->mission_scope||n->failed||n->frame_live||n->ticking||n->process_worker_ticking||
    !s->prepared||s->failed||s->title!=n||s->binding!=n->postboot||s->opening||s->frame_live||
    !marvel_product_native_title_input_owns_process_row(n,s->manager,s->player))return false;
 n->mission_scope=s;return true;
}
bool marvel_product_native_title_input_begin_mission(MarvelProductNativeTitleInput*n,uint64_t v,float dt)
{
 if(!n||n->failed||!n->mission_scope||n->frame_live||n->controller.frame_active||n->ticking||n->process_worker_ticking||v<=n->source_frame||
    !marvel_product_mission_controller_begin(n->mission_scope,v,dt))return false;
 MarvelProductMissionControllerScope*s=n->mission_scope;
 n->source_frame=v;n->frame_live=true;
 bool ok=marvel_source_controller_begin(&n->controller,s->context,v);
 if(ok){s->sample=n->controller.input.sample;s->sample_bound=true;}
 s->opening=false;
 return (ok&&marvel_product_mission_controller_owns_frame(s,s->context,v))||fail(n);
}
bool marvel_product_native_title_input_tick_mission(MarvelProductNativeTitleInput*n,uint64_t outer,uint64_t v,float dt)
{
 if(!n||n->failed||!n->mission_scope||n->ticking||n->process_worker_ticking||!n->frame_live||!n->controller.frame_active||
    n->source_frame!=v||v<=n->source_tick||!marvel_product_mission_controller_begin_rows(n->mission_scope,outer,v,dt))return false;
 MarvelProductMissionControllerScope*s=n->mission_scope;MarvelSourcePlayerManager*m=s->manager;const MarvelSourcePlayer*p=s->player;
 if(!m->source_player_lock||SDL_LockMutex(m->source_player_lock))return fail(n);
 const char*active=atomic_load_explicit(&n->active_set,memory_order_relaxed);
 MarvelProductLocalNetwork*network=n->canonical_globals->local?n->canonical_globals->local->network:NULL;
 bool ok=false,connected=true;
 if(!marvel_product_native_title_input_owns_process_row(n,m,p)||!p->source_net_info_assigned||p->source_net_info||
    !network||network->manager!=n->canonical_network||!active||strcmp(active,"Menu")||!s->runtime->core||!s->runtime->core->input||
    !s->runtime->core->input->input_initialized||!n->source_test_controller_disconnection||n->source_input_handle||
    (s->runtime->core->input->game_active&&!s->raw.attached))goto mission_end;
 /* Exact #10337 existing physical source frame, no second begin, no
    new pad scan and no stale Main Context token. Actual PlayerInfo
    NetInfo null; BaseController and GameplayController source Tick. */
 n->ticking=true;n->tick_dt=dt;
 if(!frame(n,s->context,v)||!marvel_source_controller_source_tick(&n->controller,v,dt)||
    !marvel_source_gameplay_controller_tick(&n->gameplay,v,dt)||!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_local_network_connected(network,&connected)||connected)goto mission_end;
 ok=true;
mission_end:
 marvel_source_controller_end(&n->controller);n->frame_live=false;n->ticking=false;
 if(SDL_UnlockMutex(m->source_player_lock))ok=false;
 if(!ok||!marvel_product_local_network_connected(network,&connected)||connected)return fail(n);
 n->source_tick=v;return marvel_product_mission_controller_finish_rows(s)||fail(n);
}
bool marvel_product_native_title_input_bind_character_scope(MarvelProductNativeTitleInput*n,MarvelProductCharacterControllerScope*s)
{
 if(!n||!s||n->character_scope||n->failed||n->frame_live||n->ticking||n->process_worker_ticking||n->character_worker_ticking||
    !s->prepared||s->failed||s->title!=n||s->binding!=n->postboot||s->opening||s->frame_live||
    n->mission_scope||!n->character_worker_rows||!n->character_worker_rows->finished||
    !marvel_product_native_title_input_owns_process_row(n,s->manager,s->player))return false;
 n->character_scope=s;return true;
}
bool marvel_product_native_title_input_begin_character(MarvelProductNativeTitleInput*n,uint64_t v,float dt)
{
 if(!n||n->failed||!n->character_scope||n->frame_live||n->controller.frame_active||n->ticking||n->process_worker_ticking||n->character_worker_ticking||v<=n->source_frame||
    !marvel_product_character_controller_begin(n->character_scope,v,dt))return false;
 MarvelProductCharacterControllerScope*s=n->character_scope;
 n->source_frame=v;n->frame_live=true;
 bool ok=marvel_source_controller_begin(&n->controller,s->context,v);
 if(ok){s->sample=n->controller.input.sample;s->sample_bound=true;}
 s->opening=false;
 return (ok&&marvel_product_character_controller_owns_frame(s,s->context,v))||fail(n);
}
bool marvel_product_native_title_input_tick_character(MarvelProductNativeTitleInput*n,uint64_t outer,uint64_t v,float dt)
{
 if(!n||n->failed||!n->character_scope||n->ticking||n->process_worker_ticking||n->character_worker_ticking||!n->frame_live||!n->controller.frame_active||
    n->source_frame!=v||v<=n->source_tick||!marvel_product_character_controller_begin_rows(n->character_scope,outer,v,dt))return false;
 MarvelProductCharacterControllerScope*s=n->character_scope;MarvelSourcePlayerManager*m=s->manager;const MarvelSourcePlayer*p=s->player;
 if(!m->source_player_lock||SDL_LockMutex(m->source_player_lock))return fail(n);
 const char*active=atomic_load_explicit(&n->active_set,memory_order_relaxed);
 MarvelProductLocalNetwork*network=n->canonical_globals->local?n->canonical_globals->local->network:NULL;
 bool ok=false,connected=true;
 if(!marvel_product_native_title_input_owns_process_row(n,m,p)||!p->source_net_info_assigned||p->source_net_info||
    !network||network->manager!=n->canonical_network||!active||strcmp(active,"Menu")||!s->runtime->core||!s->runtime->core->input||
    !s->runtime->core->input->input_initialized||!n->source_test_controller_disconnection||n->source_input_handle||
    (s->runtime->core->input->game_active&&!s->raw.attached))goto character_end;
 /* Exact #10337 existing physical source frame, no second begin, no
    new pad scan and no stale Mission Context token. Actual PlayerInfo
    NetInfo null; BaseController and GameplayController source Tick. */
 n->ticking=true;n->tick_dt=dt;
 if(!frame(n,s->context,v)||!marvel_source_controller_source_tick(&n->controller,v,dt)||
    !marvel_source_gameplay_controller_tick(&n->gameplay,v,dt)||!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_local_network_connected(network,&connected)||connected)goto character_end;
 ok=true;
character_end:
 marvel_source_controller_end(&n->controller);n->frame_live=false;n->ticking=false;
 if(SDL_UnlockMutex(m->source_player_lock))ok=false;
 if(!ok||!marvel_product_local_network_connected(network,&connected)||connected)return fail(n);
 n->source_tick=v;return marvel_product_character_controller_finish_rows(s)||fail(n);
}
bool marvel_product_native_title_input_bind_process_rows(MarvelProductNativeTitleInput*n,MarvelProductProcessPlayerRowsScope*s){
 if(!n||!s||n->process_rows||n->process_worker_ticking||n->ticking||!s->prepared||s->failed||s->title!=n||
    !s->binding||s->binding->main_only||s->binding!=n->postboot||s->binding->loader.thread||s->binding->loader.worker||
    n->controller.ops!=&n->menu_ops||n->gameplay.ops!=&n->game_ops||n->menu_ops.owns_player_tick_visit||
    n->game_ops.owns_actual_player_tick_visit||!marvel_product_native_title_input_owns_process_row(n,s->manager,s->player))return false;
 n->process_rows=s;n->menu_ops.owns_player_tick_visit=process_frame;n->game_ops.owns_actual_player_tick_visit=process_game_frame;
 return true;
}
bool marvel_product_native_title_input_player_tick_worker(MarvelProductNativeTitleInput*n,uint64_t outer,uint64_t visit,float dt){
 if(!n||n->failed||!n->process_rows||n->process_worker_ticking||n->ticking||
    n->controller.player_tick_manager||visit<=n->source_tick)return false;
 MarvelProductProcessPlayerRowsScope*s=n->process_rows;
 bool same_fixed=visit==s->accepted_visit;
 if(same_fixed){
    if(!n->frame_live||!n->controller.frame_active||visit!=n->source_frame)return false;
 }else if(n->frame_live||n->controller.frame_active||visit<=n->source_frame)return false;
 if(!marvel_product_process_player_rows_begin(s,outer,visit,dt)||same_fixed!=s->observation.accepted_fixed)return fail(n);
 MarvelSourcePlayerManager*m=s->manager;const MarvelSourcePlayer*p=s->player;
 if(!m->source_player_lock||SDL_LockMutex(m->source_player_lock))return fail(n);
 bool ok=false,connected=true;
 MarvelProductLocalNetwork*network=n->canonical_globals->local?n->canonical_globals->local->network:NULL;
 if(!marvel_product_native_title_input_owns_process_row(n,m,p)||!p->source_net_info_assigned||p->source_net_info||
    !network||network->manager!=n->canonical_network)goto end;
 /* #10337 PlayerInfo.Tick #10279 reads actual NetInfo null.
    BaseController.Tick #19875 reads actual ActiveSet then genuine
    non-Steam FNA ActivateSet #12066 is literal ret. The physical
    MenuController.TestControllerDisconnection branch uses source
    InputManager.GameActive and the actual retained device sample. */
 const char*active=atomic_load_explicit(&n->active_set,memory_order_relaxed);
 if(!active||strcmp(active,"Menu")||!s->runtime->core||!s->runtime->core->input||
    !s->runtime->core->input->input_initialized||!n->source_test_controller_disconnection||n->source_input_handle||
    n->controller.native_seat>=4||(s->runtime->core->input->game_active&&!s->raw.attached))goto end;
 n->process_worker_ticking=true;n->ticking=true;n->tick_dt=dt;
 if(same_fixed){
    /* Keep the actual original context token/raw sample through the
       later source Controller.Tick; no second begin or native scan. */
    if(!frame(n,s->old_context,visit))goto end;
 }else{
    n->source_frame=visit;n->frame_live=true;
    if(!marvel_source_controller_begin_player_tick(&n->controller,m->id,visit))goto end;
 }
 if(!marvel_source_controller_source_tick(&n->controller,visit,dt)||
    !marvel_source_gameplay_controller_tick(&n->gameplay,visit,dt))goto end;
 /* Original independent NetInfo read then NetworkManager.IsConnected
    after Controller.Tick. No source remote assignment in this branch. */
 if(!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_local_network_connected(network,&connected)||connected)goto end;
 ok=true;
end:
 if(n->controller.frame_active)marvel_source_controller_end(&n->controller);
 n->frame_live=false;n->process_worker_ticking=false;n->ticking=false;
 if(SDL_UnlockMutex(m->source_player_lock))ok=false;
 /* Original independent post-monitor NetworkManager.IsConnected,
    after empty removal list. No actual remote players in this scope. */
 if(!ok||!marvel_product_local_network_connected(network,&connected)||connected)return fail(n);
 n->source_tick=visit;
 return marvel_product_process_player_rows_finish(s)||fail(n);
}
bool marvel_product_native_title_input_bind_character_worker(MarvelProductNativeTitleInput*n,MarvelProductCharacterWorkerRowsScope*s)
{
 if(!n||!s||n->character_worker_rows||n->character_worker_ticking||n->process_worker_ticking||n->ticking||n->frame_live||
    !s->prepared||s->failed||s->finished||s->title!=n||s->binding!=n->postboot||!n->process_rows||!n->mission_scope||
    n->source_tick!=s->accepted_visit||n->controller.ops!=&n->menu_ops||n->gameplay.ops!=&n->game_ops||
    n->menu_ops.owns_player_tick_visit!=process_frame||n->game_ops.owns_actual_player_tick_visit!=process_game_frame||
    !marvel_product_native_title_input_owns_process_row(n,s->manager,s->player))return false;
 /* After exact accepting fixed's rows/tail, detach prior Mission UI scope.
    Future pending/worker/postload ticks are process-only. */
 n->character_worker_rows=s;n->mission_scope=NULL;return true;
}
bool marvel_product_native_title_input_tick_character_worker(MarvelProductNativeTitleInput*n,uint64_t outer,uint64_t visit,float dt){
 if(!n||n->failed||!n->character_worker_rows||n->character_worker_ticking||n->ticking||
    n->controller.player_tick_manager||visit<=n->source_tick)return false;
 MarvelProductCharacterWorkerRowsScope*s=n->character_worker_rows;
 if(n->frame_live||n->controller.frame_active||n->process_worker_ticking||visit<=n->source_frame||
    !marvel_product_character_worker_rows_begin(s,outer,visit,dt))return fail(n);
 MarvelSourcePlayerManager*m=s->manager;const MarvelSourcePlayer*p=s->player;
 if(!m->source_player_lock||SDL_LockMutex(m->source_player_lock))return fail(n);
 bool ok=false,connected=true;
 MarvelProductLocalNetwork*network=n->canonical_globals->local?n->canonical_globals->local->network:NULL;
 if(!marvel_product_native_title_input_owns_process_row(n,m,p)||!p->source_net_info_assigned||p->source_net_info||
    !network||network->manager!=n->canonical_network)goto end;
 /* #10337 PlayerInfo.Tick #10279 reads actual NetInfo null.
    BaseController.Tick #19875 reads actual ActiveSet then genuine
    non-Steam FNA ActivateSet #12066 is literal ret. The physical
    MenuController.TestControllerDisconnection branch uses source
    InputManager.GameActive and the actual retained device sample. */
 const char*active=atomic_load_explicit(&n->active_set,memory_order_relaxed);
 if(!active||strcmp(active,"Menu")||!s->runtime->core||!s->runtime->core->input||
    !s->runtime->core->input->input_initialized||!n->source_test_controller_disconnection||n->source_input_handle||
    n->controller.native_seat>=4||(s->runtime->core->input->game_active&&!s->raw.attached))goto end;
 n->character_worker_ticking=true;n->ticking=true;n->tick_dt=dt;
 n->source_frame=visit;n->frame_live=true;
 if(!marvel_source_controller_begin_player_tick(&n->controller,m->id,visit))goto end;
 if(!marvel_source_controller_source_tick(&n->controller,visit,dt)||
    !marvel_source_gameplay_controller_tick(&n->gameplay,visit,dt))goto end;
 /* Original independent NetInfo read then NetworkManager.IsConnected
    after Controller.Tick. No source remote assignment in this branch. */
 if(!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_local_network_connected(network,&connected)||connected)goto end;
 ok=true;
end:
 if(n->controller.frame_active)marvel_source_controller_end(&n->controller);
 n->frame_live=false;n->character_worker_ticking=false;n->ticking=false;
 if(SDL_UnlockMutex(m->source_player_lock))ok=false;
 /* Original independent post-monitor NetworkManager.IsConnected,
    after empty removal list. No actual remote players in this scope. */
 if(!ok||!marvel_product_local_network_connected(network,&connected)||connected)return fail(n);
 n->source_tick=visit;
 return marvel_product_character_worker_rows_finish(s)||fail(n);
}
bool marvel_product_native_title_input_wait_menu_actions(MarvelProductNativeTitleInput*n,const MarvelProductMenuContext*m,uint64_t v,float dt){
 if(!live(n)||!m||m!=&n->main->main->menu||!fixed(n,v,dt)||!n->joined||!n->frame_live||n->source_frame!=v||
   (m->state!=MARVEL_MAIN_WAIT_SAVE&&m->state!=MARVEL_MAIN_TITLE)||m->state!=(unsigned)flow(n)->main_state||m->focus||m->button.active||
   m->disable_input||m->fsm_has_changed||m->controller!=n->controller.id||m->game_menu_controller!=m->controller||
   data(n)->engine.allows_controller_hotswap_on_pc||data(n)->engine.menu_allow_mouse)return false;
 /* Original WaitSave FSM creates Popup.Show before the same Main
  * MenuContext.Tick source tail. Only the exact synchronous first
  * source modal show is allowed here; subsequent ticks use actual
  * Popup.TickBaseContext and cannot continue Main.Tick while modal. */
 if(n->main->overlays->popup_queue_count){
  const MarvelProductEulaPopupOwner*q=n->eula_popup;
  if(m->state!=MARVEL_MAIN_WAIT_SAVE||!q||q->title!=n||q->show_visit!=v||q->main_context!=n->context||q->id!=flow(n)->popup||
     !flow(n)->eula_prompt||!marvel_product_eula_popup_owns(q))return false;
 }
 /* ParisEngine #13929 source Context tail reads direction, then exact
  * ActionID order below (including LB/RB twice). MainMenu WAIT_SAVE
  * has no focus. Base PressedUp/Down/Left/Right #13938..41 are literal
  * ret; base MenuAction #13942..51 literal ret, MainMenu #1851 X
  * only changes button config in state7. MainMenu.Accept #1849 state2
  * returns false; Cancel #1850 state2 invokes base #13953 false.
  * Thus real physical queries and their reached virtual branches have
  * no additional visible mutation here (no legal acceptance). */
 float x=0,y=0;if(!marvel_source_controller_menu_move(&n->controller,v,&x,&y))return false;
 n->wait_direction_visits+=(y!=0)+(x!=0);
 static const char*const names[]={"MenuActionX","MenuActionY","MenuActionLB","MenuActionRB",
   "MenuAccept","MenuCancel","MenuActionLB","MenuActionRB","MenuBack","MenuPause","MenuStart"};
 for(unsigned i=0;i<sizeof names/sizeof*names;i++){
   const MarvelSourceMenuAction*a=marvel_source_menu_action(n->controller.catalog,names[i]);
   MarvelSourceControllerAction*r=NULL;
   for(size_t j=0;j<n->controller.catalog->action_count;j++)if(n->controller.actions[j].source==a)r=&n->controller.actions[j];
   MarvelSourceMenuButtonSample s={0};bool just=false,triggered=false;
   if(!a||!r||!marvel_source_menu_just_triggered(n->controller.catalog,&n->controller.input.menu,n->controller.id,names[i],&s,&just)||
      s.visit!=v||!marvel_source_menu_repeat_trigger(a,&r->repeat,just,&triggered))return false;
   if(triggered)++n->wait_action_visits;
 }
 return true;
}
bool marvel_product_native_title_input_set_menu(void*u,const MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;
 /* Original BaseController.SetActiveSet(Menu) has no native Steam
  * action-set mutation on this actual disconnected local provider.
  * Actual menu registry already owns this physical controller. */
 if(!live(n)||!marvel_product_native_title_input_owns_player(n,&data(n)->players,p)||
    p->controller!=n->controller.id||n->controller.logical_keyboard)return false;
 /* BaseController.set_ActiveSet #19883 is a literal backing write. */
 n->active_set="Menu";return true;
}
bool marvel_product_native_title_input_owns_display_controller(const MarvelProductNativeTitleInput*n,uint64_t id){
 return live(n)&&id&&id==n->controller.id&&!n->controller.logical_keyboard&&
        marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player);
}
bool marvel_product_native_title_input_retained_family(const MarvelProductNativeTitleInput*n,uint64_t id,unsigned*out){
 if(!live(n)||!id||!out)return false;
 if(marvel_product_native_title_input_owns_display_controller(n,id)){*out=0;return true;}
 for(const MarvelProductRetiredTitleController*r=n->retired;r;r=r->next)
  if(r->id==id&&r->player&&r->join_visit&&r->attachment_generation&&r->native_seat<4&&r->context==n->context&&r->source_generation==globals(n)->generation){*out=0;return true;}
 return false;
}
bool marvel_product_native_title_input_button_family(void*u,uint64_t id,int32_t*t,int32_t*f,bool*d){
 MarvelProductNativeTitleInput*n=u;TmnxOriginalPadSample p={0};
 if(!t||!f||!d||!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||id!=n->controller.id||!tmnxOriginalPadRead(n->controller.native_seat,&p)||!p.attached||p.attachment_generation!=n->controller.attachment_generation)return false;
 *t=(int32_t)n->controller.native_seat;*f=0;*d=false;return true;
}
bool marvel_product_native_title_input_menu_direction(void*u,uint64_t c,uint64_t v,float*x,float*y){
 MarvelProductNativeTitleInput*n=u;
 if(n&&n->character_scope&&n->character_scope->frame_live)
    return c==n->controller.id&&frame(n,n->character_scope->context,v)&&marvel_source_controller_menu_move(&n->controller,v,x,y);
 if(n&&n->mission_scope&&n->mission_scope->frame_live)
    return c==n->controller.id&&frame(n,n->mission_scope->context,v)&&marvel_source_controller_menu_move(&n->controller,v,x,y);
 return live(n)&&n->joined&&c==n->controller.id&&n->frame_live&&n->source_frame==v&&marvel_source_controller_menu_move(&n->controller,v,x,y);
}
