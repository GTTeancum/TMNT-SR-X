#include "marvel_product_native_title_input.h"
#include "marvel_stage01_native_title_join.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelProductNativeTitleInput*n){if(n)n->failed=true;return false;}
static MarvelProductGlobalServices *globals(const MarvelProductNativeTitleInput*n){return n->main->overlays->globals;}
static MarvelStage01ProductGlobalData *data(const MarvelProductNativeTitleInput*n){return globals(n)->data;}
static MarvelFrontendFlow *flow(const MarvelProductNativeTitleInput*n){return n->main->main->flow;}
static bool live(const MarvelProductNativeTitleInput*n){
 return n&&n->prepared&&!n->failed&&n->source&&n->main&&n->main->prepared&&!n->main->failed&&n->starter&&n->starter->prepared&&n->types&&n->types->prepared&&n->main->overlays&&n->main->overlays->prepared&&!n->main->overlays->failed&&
 n->main->router&&n->main->router->prepared&&n->main->router->main==n->main->main&&globals(n)&&globals(n)->constructed&&!globals(n)->failed&&n->starter->core->globals==globals(n)&&n->types->globals==globals(n)&&data(n)&&flow(n)&&!flow(n)->failed&&flow(n)->players==&data(n)->players;
}
static bool current(const MarvelProductNativeTitleInput*n,uint64_t id){
 if(!live(n)||!id||n->main->main->context!=id||!n->main->main->entered||flow(n)->current.actual_context!=id||
 !n->main->main->registry||!n->main->main->registry->current||n->main->main->registry->current->actual_source_object!=n->main->main)return false;
 return marvel_stage01_native_boot_registry_owns_registered(n->main->main->registry,MARVEL_BOOT_MAIN,id,n->main->main->ticket);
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
 return marvel_source_title_press_from_scan(p,r->visit,&actual)&&press_same(r,&actual);
}
static bool reserve(MarvelProductNativeTitleInput*n,unsigned count,uint64_t*out){
 MarvelProductGlobalServices*g=globals(n);if(!out||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<=UINT64_MAX-count;if(ok){*out=*g->serial;*g->serial+=count;}
 return marvel_product_global_services_identity_end(g)&&ok;
}
static bool next(void*u,uint64_t*out){MarvelProductNativeTitleInput*n=u;uint64_t base=0;if(!live(n)||!out||*out||!reserve(n,1,&base))return false;*out=base+1;return true;}
static bool menu(void*u,const MarvelSourceMenuCatalog*c){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_owns_menu(&data(n)->input,c);}
static bool custom(void*u,uint64_t id,const MarvelSourceMenuAction*a,size_t*out){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_menu_custom_count(&data(n)->input,id,a,out);}
static bool over(void*u,uint64_t id,const MarvelSourceMenuAction*a,bool*out){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_menu_override_present(&data(n)->input,id,a,out);}
static bool priority(void*u,uint64_t id,const MarvelSourceMenuAction*a,bool*out){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_menu_priority_absent(&data(n)->input,id,a,out);}
static bool frame(void*u,uint64_t id,uint64_t v){
 MarvelProductNativeTitleInput*n=u;
 return live(n)&&n->joined&&n->frame_live&&id==n->context&&v==n->source_frame&&current(n,id)&&
 (n->ticking?n->source->owns_actual_player_manager_tick(n->source->ctx,v,n->tick_dt):fixed(n,v,n->main->router->outer->fixed_dt));
}
static bool sets(void*u,uint64_t id,const MarvelSourceMenuCatalog*m,const MarvelCookedPlayerInputCatalog*p){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_owns_sets(&data(n)->input,id,m,p);}
static bool game_frame(void*u,uint64_t id,uint64_t c,uint64_t v){MarvelProductNativeTitleInput*n=u;return id==n->controller.id&&frame(n,c,v);}
static bool game_priority(void*u,uint64_t id,const MarvelCookedPlayerInputAction*a,bool j,bool*out){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_player_priority(&data(n)->input,id,a,j,out);}
static bool game_custom(void*u,uint64_t id,const MarvelCookedPlayerInputAction*a,size_t*out){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_player_custom_count(&data(n)->input,id,a,out);}
static bool game_over(void*u,uint64_t id,const MarvelCookedPlayerInputAction*a,bool*out){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_player_override_present(&data(n)->input,id,a,out);}
static bool game_pause(void*u,uint64_t id){MarvelProductNativeTitleInput*n=u;return live(n)&&marvel_source_input_game_pause_absent(&data(n)->input,id);}
static bool game_tick(void*u,uint64_t id,uint64_t v){MarvelProductNativeTitleInput*n=u;return n->ticking&&id==n->controller.id&&frame(n,n->context,v);}
static bool remove_owns(void*u,uint64_t v,const MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;return n&&n->preparing_join&&v==n->visit&&proof_press(n,&n->press)&&marvel_native_initial_player_owns_player(n->starter,&data(n)->players,p);
}
static bool remove_message(void*u,const MarvelSourcePlayer*p){MarvelProductNativeTitleInput*n=u;return marvel_product_native_title_input_owns_removed5(n,p)&&n->source->send_actual_removed5(n->source->ctx,p);}
bool marvel_product_native_title_input_owns_removed5(void*u,const MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;return live(n)&&n->preparing_join&&proof_press(n,&n->press)&&marvel_native_initial_player_owns_removed5(n->starter,p);
}
bool marvel_product_native_title_input_prepare(MarvelProductNativeTitleInput*n,const MarvelProductNativeTitleInputOps*o,MarvelProductNativeMainServices*m,MarvelNativeInitialPlayer*i,MarvelProductOriginalTypeRegistry*t){
 if(!n||n->prepared||!o||!o->owns_actual_player_manager_tick||!o->send_actual_removed5||!o->read_actual_context_ready||!m||!m->prepared||!i||!i->prepared||!t||!t->prepared)return false;
 *n=(MarvelProductNativeTitleInput){.source=o,.main=m,.starter=i,.types=t,.prepared=true};
 return true;
}
bool marvel_product_native_title_input_prepare_join(void*u,const MarvelFrontendTitlePress*r,unsigned*out_player,uint64_t*out_controller,uint64_t*out_save){
 MarvelProductNativeTitleInput*n=u;
 if(!live(n)||!out_player||!out_controller||!out_save||n->preparing_join||n->join_prepared||n->joining||n->joined||!proof_press(n,r))return false;
 MarvelStage01ProductGlobalData*d=data(n);MarvelProductGlobalServices*g=globals(n);
 bool connected=true;const MarvelProductOriginalType*controller_type=NULL,*player_type=NULL;
 if(!marvel_product_local_network_connected(n->main->router->network,&connected)||connected||!d->players_ready||
 !d->engine.share_save_per_account||d->engine.max_players!=4||d->engine.save_slots!=1||
 !marvel_product_original_types_lookup(n->types,MARVEL_TYPE_LOCAL_CONTROLLER,&controller_type)||!controller_type||
 !marvel_product_original_types_lookup(n->types,MARVEL_TYPE_PLAYER_INFO,&player_type)||!player_type||
 !marvel_product_player_saves_owns(n->starter->saves))return fail(n);
 n->press=*r;n->visit=r->visit;n->scan=n->main->raw_scan;n->context=n->main->main->context;n->preparing_join=true;
 if(d->players.count&&(!marvel_native_initial_player_remove_for_title(n->starter,r->visit,n,remove_owns,remove_message)||d->players.count))return fail(n);
 if(d->players.count||d->input.controller||d->input.gameplay||d->save.save.used||d->save.save.accepted_eula||
 marvel_product_player_saves_find(n->starter->saves,d->save.save.id)!=&d->save)return fail(n);
 /* Original disconnected local FindAvailableID sees an actual empty
  * roster and native no network user. First available source PlayerID0. */
 uint64_t local=0;unsigned count=(unsigned)d->input.menu.action_count+1+18;
 if(!reserve(n,count,&local))return fail(n);uint64_t end=local+count;
 n->menu_ops=(MarvelSourceControllerOwnerOps){n,menu,custom,over,priority,frame,marvel_stage01_xbox_fna_virtual_buttons,marvel_stage01_xbox_fna_axis_just,marvel_stage01_xbox_menu_held_value,NULL};
 n->game_ops=(MarvelSourceGameplayControllerOps){n,sets,game_frame,game_priority,game_custom,game_over,game_pause,game_tick};
 if(!marvel_source_controller_create(&n->controller,&local,r->native_seat,r->attachment_generation,&d->input.menu,&n->menu_ops)||
 !marvel_source_input_registry_bind_controller(&d->input,&n->controller)||
 !marvel_source_gameplay_controller_bind(&n->gameplay,&n->controller,&d->input.player,&n->game_ops,&local)||local!=end||
 !marvel_source_input_registry_bind_gameplay(&d->input,&n->gameplay)||g->failed)return fail(n);
 n->preparing_join=false;n->join_prepared=true;*out_player=0;*out_controller=n->controller.id;*out_save=d->save.save.id;return true;
}
bool marvel_product_native_title_input_owns_join(void*u,uint64_t v,unsigned i,uint64_t c,uint64_t s){
 MarvelProductNativeTitleInput*n=u;return live(n)&&n->join_prepared&&n->joining&&!n->joined&&!n->constructing&&v==n->visit&&!i&&c==n->controller.id&&s==data(n)->save.save.id&&
 proof_press(n,&n->press)&&!data(n)->players.count&&data(n)->input.controller==&n->controller&&data(n)->input.gameplay==&n->gameplay&&!data(n)->save.save.used;
}
static bool mark(void*u,const MarvelSourceSaveGame*s,uint64_t id){MarvelProductNativeTitleInput*n=u;return live(n)&&n->joining&&n->constructing&&n->constructing->id==id&&n->constructing->save==s->id&&s==&data(n)->save.save&&proof_press(n,&n->press);}
static bool before_reset(void*u,MarvelSourcePlayer*p){
 MarvelProductNativeTitleInput*n=u;MarvelStage01ProductGlobalData*d=data(n);
 if(!n->joining||n->constructing||p!=d->players.rows||p->controller!=n->controller.id||p->save!=d->save.save.id)return false;
 n->constructing=p;MarvelProductContextSnapshot s={0};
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
 MarvelProductNativeTitleInput*n=u;return live(n)&&n->joining&&n->constructing==p&&p&&p==data(n)->players.rows&&data(n)->players.count==1&&p->live&&p->local&&!p->started&&!p->initial_platform_player&&p->controller==n->controller.id&&p->save==data(n)->save.save.id&&p->hero_limit==2&&p->heroes[0].character_index==-1&&p->heroes[1].character_index==-1&&data(n)->save.save.used&&data(n)->save.save.owner==p->id&&proof_press(n,&n->press);
}
bool marvel_product_native_title_input_add(void*u,uint64_t v,unsigned i,uint64_t c,uint64_t s,MarvelSourcePlayer**out){
 MarvelProductNativeTitleInput*n=u;if(!live(n)||!out||!n->join_prepared||n->joining||n->joined)return false;
 n->joining=true;
 if(!marvel_source_players_add_local_title(&data(n)->players,v,i,c,s,n,before_reset,next,&n->player)||n->player!=n->constructing)return fail(n);
 n->joining=false;n->constructing=NULL;n->joined=true;*out=n->player;return true;
}
bool marvel_product_native_title_input_owns_player(const MarvelProductNativeTitleInput*n,const MarvelSourcePlayerManager*m,const MarvelSourcePlayer*p){
 return live(n)&&n->joined&&p&&p==n->player&&m==&data(n)->players&&m->count==1&&p==m->rows&&p->live&&p->local&&!p->initial_platform_player&&p->controller==n->controller.id&&p->save==data(n)->save.save.id&&n->controller.live&&!n->controller.failed&&n->gameplay.live&&!n->gameplay.failed&&n->gameplay.controller==p->controller&&data(n)->input.controller==&n->controller&&data(n)->input.gameplay==&n->gameplay&&data(n)->save.save.used&&data(n)->save.save.owner==p->id;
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
bool marvel_product_native_title_input_ready(void*u,uint64_t c,uint64_t s,bool*ready,bool*eula){
 MarvelProductNativeTitleInput*n=u;bool context_ready=false;
 if(!ready||!eula||!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||c!=n->controller.id||s!=data(n)->save.save.id||
 !marvel_source_save_read_ready(&data(n)->save,s,ready,eula))return false;
 if(!*ready)return true; /* Original WAIT_SAVE tests Save.Ready first. */
 return n->source->read_actual_context_ready(n->source->ctx,n->context,&context_ready)&&(*ready=context_ready,true);
}
bool marvel_product_native_title_input_begin_context(MarvelProductNativeTitleInput*n,uint64_t v,float dt){
 if(!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||!fixed(n,v,dt)||n->frame_live||v<=n->source_frame)return false;
 n->source_frame=v;n->frame_live=true;if(!marvel_source_controller_begin(&n->controller,n->context,v))return fail(n);return true;
}
bool marvel_product_native_title_input_player_tick(MarvelProductNativeTitleInput*n,uint64_t v,float dt){
 if(!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||!isfinite(dt)||dt<0||n->ticking||v<=n->source_tick||
 !n->source->owns_actual_player_manager_tick(n->source->ctx,v,dt))return false;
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
bool marvel_product_native_title_input_button_family(void*u,uint64_t id,int32_t*t,int32_t*f,bool*d){
 MarvelProductNativeTitleInput*n=u;TmnxOriginalPadSample p={0};
 if(!t||!f||!d||!marvel_product_native_title_input_owns_player(n,&data(n)->players,n->player)||id!=n->controller.id||!tmnxOriginalPadRead(n->controller.native_seat,&p)||!p.attached||p.attachment_generation!=n->controller.attachment_generation)return false;
 *t=(int32_t)n->controller.native_seat;*f=0;*d=false;return true;
}
bool marvel_product_native_title_input_menu_direction(void*u,uint64_t c,uint64_t v,float*x,float*y){
 MarvelProductNativeTitleInput*n=u;return live(n)&&n->joined&&c==n->controller.id&&n->frame_live&&n->source_frame==v&&marvel_source_controller_menu_move(&n->controller,v,x,y);
}
