#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,out=map(Path,sys.argv[1:3]);assert p.resolve()!=out.resolve();out.mkdir(parents=True,exist_ok=False)
def load(x):return(p/x).read_text()
def rep(s,a,z):
    assert s.count(a)==1,(a,s.count(a));return s.replace(a,z)
ph=load('marvel_stage01_source_players.h')
ph=rep(ph,'} MarvelSourcePlayer;','    const void *source_net_info;\n    bool source_net_info_assigned;\n} MarvelSourcePlayer;')
nh=load('marvel_product_local_network.h')
nh=rep(nh,'bool marvel_product_local_network_connected','/* Original #11378 member count under the actual source member lock;\n * #10926 disconnected source IsHost returns true. */\nbool marvel_product_local_network_read_member_count(const MarvelProductLocalNetwork*,size_t*);\nbool marvel_product_local_network_read_is_host(const MarvelProductLocalNetwork*,bool*);\nbool marvel_product_local_network_connected')
nc=load('marvel_product_local_network.c')
nc=rep(nc,'bool marvel_product_local_network_write(MarvelProductLocalNetwork*n,','''bool marvel_product_local_network_read_member_count(const MarvelProductLocalNetwork*n,size_t*out){
 if(!live(n)||!out||!n->member_lock||SDL_LockMutex(n->member_lock))return false;
 *out=n->members;return SDL_UnlockMutex(n->member_lock)==0;
}
bool marvel_product_local_network_read_is_host(const MarvelProductLocalNetwork*n,bool*out){
 bool connected=true;
 if(!out||!marvel_product_local_network_connected(n,&connected)||connected)return false;
 /* Original concrete NetworkManager.get_IsHost #10926 calls IsConnected
    and returns true on the actual disconnected branch. */
 *out=true;return true;
}
bool marvel_product_local_network_write(MarvelProductLocalNetwork*n,''')
th=load('marvel_product_native_title_input.h')
th=rep(th,'typedef struct MarvelProductNativeTitleInputOps {','''typedef enum MarvelCanonicalTitleJoinPhase {
 MARVEL_CANONICAL_TITLE_PRE_REMOVE=1,MARVEL_CANONICAL_TITLE_BIND_ACTIONS
} MarvelCanonicalTitleJoinPhase;
typedef struct MarvelProductNativeTitleInputOps {''')
th=rep(th,'} MarvelProductNativeTitleInputOps;','    bool (*owns_actual_canonical_title_join)(void*,const struct MarvelProductNativeTitleInput*,const MarvelSourceInputRegistry*,MarvelCanonicalTitleJoinPhase);\n} MarvelProductNativeTitleInputOps;')
th=rep(th,' const char *active_set;',' _Atomic(const char*) active_set;')
th=rep(th,'} MarvelProductNativeTitleInput;',''' MarvelProductGlobalServices *canonical_globals;
 uint64_t canonical_visit,canonical_old_id,canonical_old_join,canonical_save,canonical_manager,canonical_network;
 bool canonical_netinfo_pending,canonical_bound,canonical_complete;
 uint64_t source_input_handle;
 bool source_test_controller_disconnection;
} MarvelProductNativeTitleInput;''')
th=rep(th,'bool marvel_product_native_title_input_owns_player(const','/* Independent retained row identity; caller must authenticate actual process\n * context/worker phase and same persisted Save separately. No UI reads. */\nbool marvel_product_native_title_input_owns_process_row(const MarvelProductNativeTitleInput*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);\nbool marvel_product_native_title_input_owns_player(const')
tc=load('marvel_product_native_title_input.c')
tc=rep(tc,'static bool remove_owns(void*u,uint64_t v,const MarvelSourcePlayer*p){','''static bool canonical_bind(void*u,const MarvelSourceInputRegistry*i){
 MarvelProductNativeTitleInput*n=u;
 return live(n)&&n->preparing_join&&!n->joined&&!n->joining&&n->canonical_netinfo_pending&&n->canonical_visit==n->visit&&
   n->canonical_globals==globals(n)&&i==&data(n)->input&&n->player_getter_visits==2&&!n->player_getter_phase&&
   proof_press(n,&n->press)&&n->source->owns_actual_canonical_title_join&&
   n->source->owns_actual_canonical_title_join(n->source->ctx,n,i,MARVEL_CANONICAL_TITLE_BIND_ACTIONS);
}
static MarvelSourceInputRegistry*canonical_actions(MarvelProductNativeTitleInput*n,uint64_t c){
 return live(n)&&n->canonical_bound&&n->canonical_globals==globals(n)&&n->joined&&n->canonical_complete&&
   c==n->controller.id&&n->frame_live&&data(n)->input.shared_reset_bound?&data(n)->input:NULL;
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
static bool remove_owns(void*u,uint64_t v,const MarvelSourcePlayer*p){''')
tc=rep(tc,' if(!live(n)||!out_player||!out_controller||!out_save||n->preparing_join||n->joining||(!n->joined&&n->join_prepared)||!proof_press(n,r))return false;',''' if(!live(n)||!out_player||!out_controller||!out_save||n->preparing_join||n->joining||(!n->joined&&n->join_prepared)||!proof_press(n,r))return false;
 const bool canonical=n->source->owns_actual_canonical_title_join!=NULL;
 /* The current optional source root is genuine FIRST physical title only. */
 if(canonical&&(n->joined||n->canonical_bound||data(n)->input.shared_reset_bound))return false;''')
tc=rep(tc,' if(!player_getter(n,1))return fail(n);',''' if(canonical){
    const MarvelSourcePlayer*old=n->starter->player;
    if(!old||old!=d->players.rows||d->players.count!=1||!old->id||!old->join_visit||old->save!=d->save.save.id)return fail(n);
    n->canonical_globals=g;n->canonical_visit=n->visit;n->canonical_old_id=old->id;n->canonical_old_join=old->join_visit;
    n->canonical_save=old->save;n->canonical_manager=d->player_manager;
    if(!n->source->owns_actual_canonical_title_join(n->source->ctx,n,&d->input,MARVEL_CANONICAL_TITLE_PRE_REMOVE))return fail(n);
 }
 if(!player_getter(n,1))return fail(n);''')
tc=rep(tc,' if(!player_getter(n,2))return fail(n);',''' if(!player_getter(n,2))return fail(n);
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
 }''')
tc=rep(tc,' n->game_ops=(MarvelSourceGameplayControllerOps){n,sets,game_frame,game_priority,game_custom,game_over,game_pause,game_tick};',''' n->game_ops=(MarvelSourceGameplayControllerOps){n,sets,game_frame,game_priority,game_custom,game_over,game_pause,game_tick};
 if(canonical){
    n->menu_ops.read_actual_shared_reset=shared_menu_read;n->menu_ops.tick_actual_shared_action=shared_menu_tick;
    n->game_ops.read_actual_shared_reset=shared_player_read;n->game_ops.tick_actual_shared_action=shared_player_tick;
 }''')
tc=rep(tc,' !marvel_source_input_registry_bind_gameplay(&d->input,&n->gameplay)||g->failed)return fail(n);',''' !marvel_source_input_registry_bind_gameplay(&d->input,&n->gameplay)||g->failed)return fail(n);
 if(canonical){
    /* Actual MenuController ctor initializes this flag true and real
       FNA SomeonePressedSomething returned source input handle zero. */
    n->source_test_controller_disconnection=true;n->source_input_handle=0;
 }''')
tc=rep(tc,' n->constructing=p;MarvelProductContextSnapshot s={0};',''' n->constructing=p;
 if(n->canonical_bound){
    if(!n->canonical_netinfo_pending||n->canonical_visit!=n->visit||n->canonical_globals!=globals(n)||
       n->canonical_manager!=d->player_manager||n->canonical_save!=p->save||
       n->canonical_network!=n->main->router->network->manager||p->source_net_info_assigned)return false;
    /* Original #10310 IL1e1 virtual PlayerInfo.set_NetInfo #10255.
       Assign genuine null from the preceding actual member-count branch,
       before source SetReady and MarkSaveUsed (not CLR null inference). */
    p->source_net_info=NULL;p->source_net_info_assigned=true;n->canonical_netinfo_pending=false;
 }
 MarvelProductContextSnapshot s={0};''')
tc=rep(tc,' n->joining=false;n->constructing=NULL;n->joined=true;*out=n->player;return true;',''' if(n->canonical_bound){
    if(n->canonical_netinfo_pending||!n->player->source_net_info_assigned||n->player->source_net_info)return fail(n);
    n->canonical_complete=true;
 }
 n->joining=false;n->constructing=NULL;n->joined=true;*out=n->player;return true;''')
tc=rep(tc,'bool marvel_product_native_title_input_owns_player(const MarvelProductNativeTitleInput*n,const MarvelSourcePlayerManager*m,const MarvelSourcePlayer*p){','''bool marvel_product_native_title_input_owns_process_row(const MarvelProductNativeTitleInput*n,const MarvelSourcePlayerManager*m,const MarvelSourcePlayer*p){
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
bool marvel_product_native_title_input_owns_player(const MarvelProductNativeTitleInput*n,const MarvelSourcePlayerManager*m,const MarvelSourcePlayer*p){''')
tc=rep(tc,'data(n)->save.save.owner==p->id;\n}\nbool marvel_product_native_title_input_set_controller','data(n)->save.save.owner==p->id&&(!n->canonical_bound||marvel_product_native_title_input_owns_process_row(n,m,p));\n}\nbool marvel_product_native_title_input_set_controller')
tc=rep(tc,' if(!n||!n->active_set||strcmp(n->active_set,"Menu")||!marvel_product_native_title_input_owns_player',' const char*active=n?atomic_load_explicit(&n->active_set,memory_order_relaxed):NULL;\n if(!n||!active||strcmp(active,"Menu")||!marvel_product_native_title_input_owns_player')
rh=load('marvel_product_paris_runtime_owner.h')
rh=rep(rh,'} MarvelProductParisRuntimeOwner;',''' MarvelSourcePlayerManager *player_rows_owner;
 uint64_t player_rows_outer,player_rows_fixed,last_player_rows,last_platform_fixed;
 float player_rows_dt;
 bool player_rows_inflight;
} MarvelProductParisRuntimeOwner;''')
rh=rep(rh,'bool marvel_product_paris_runtime_owns_player_getter','bool marvel_product_paris_runtime_owns_player_rows(const MarvelProductParisRuntimeOwner*,const MarvelSourcePlayerManager*,uint64_t outer,uint64_t fixed,float dt);\nbool marvel_product_paris_runtime_owns_player_getter')
rc=load('marvel_product_paris_runtime_owner.c')
rc=rep(rc,'r->platform_inflight=false;r->platform_token=0;r->platform_fixed=0;return ok;','r->platform_inflight=false;r->platform_token=0;r->platform_fixed=0;if(ok)r->last_platform_fixed=fixed;return ok;')
rc=rep(rc,'static bool player_tick(MarvelProductParisRuntimeOwner*r,uint64_t outer,uint64_t fixed,float dt)','''bool marvel_product_paris_runtime_owns_player_rows(const MarvelProductParisRuntimeOwner*r,const MarvelSourcePlayerManager*m,uint64_t outer,uint64_t fixed,float dt)
{
 return live(r)&&r->player_rows_inflight&&!r->player_update_inflight&&m==r->player_rows_owner&&
    m==&r->app->globals->data->players&&outer==r->player_rows_outer&&fixed==r->player_rows_fixed&&dt==r->player_rows_dt&&
    r->last_input_fixed==fixed&&r->source_scan&&r->last_platform_fixed==fixed&&
    marvel_product_paris_tick_owns_source_visit(r->paris,MARVEL_PARIS_PLAYER_TICK,outer,fixed,dt);
}
static bool player_tick(MarvelProductParisRuntimeOwner*r,uint64_t outer,uint64_t fixed,float dt)''')
rc=rep(rc,'MarvelSourcePlayerManager*p=NULL;if(!players(r,&p)||r->player_update_inflight)return false;\n if(!r->source->update_actual_players(r->source->ctx,p,outer,fixed,dt))return false;','''MarvelSourcePlayerManager*p=NULL;if(!players(r,&p)||r->player_update_inflight||r->player_rows_inflight)return false;
 r->player_rows_inflight=true;r->player_rows_owner=p;r->player_rows_outer=outer;r->player_rows_fixed=fixed;r->player_rows_dt=dt;
 bool updated=r->source->update_actual_players(r->source->ctx,p,outer,fixed,dt);
 r->player_rows_inflight=false;r->player_rows_owner=NULL;r->player_rows_outer=0;r->player_rows_fixed=0;r->player_rows_dt=0;
 if(!updated)return false;r->last_player_rows=fixed;''')
for name,s,sha in [('marvel_stage01_source_players.h',ph,'fc449e03994da6deeb14ce9c9ee9ab9e6d67a538dd03a12cbd25d6f3f841814b'),('marvel_product_local_network.c',nc,'fcf399655cf82e688c6accaa7e184b02edba216cb51970c49fe4b25e4eb00c7f'),('marvel_product_local_network.h',nh,'deda9b13a6c6ff3dff4f0d12a50efc739159e098e560243db4b950d2f09e40ce'),('marvel_product_native_title_input.c',tc,'6e89207da186d16d7ef54acae726db6e14ec8278afed366ac63913ef184d8b65'),('marvel_product_native_title_input.h',th,'8c031a2c7f58ade4d2bdaf95b42435bb1e2ad6c0f3c5170619363a4e30f50b68'),('marvel_product_paris_runtime_owner.c',rc,'60abaf3b5596018e1c29b08554014dbbae09dc70f02b112b88ff7ce993058593'),('marvel_product_paris_runtime_owner.h',rh,'93904efa6916303cf42afa3f3fc114eaeb52de9b11c8576634d13d6037cd873c')]:
    raw=s.encode();assert hashlib.sha256(raw).hexdigest()==sha;(out/name).write_bytes(raw)
