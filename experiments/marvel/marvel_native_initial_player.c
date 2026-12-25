#include "marvel_native_initial_player.h"
#include <string.h>
#include <math.h>
static bool live(const MarvelNativeInitialPlayer*n){return n&&n->prepared&&!n->failed&&n->core&&n->core->prepared&&n->platform&&n->saves&&n->saves->globals==n->core->globals&&n->core->globals->constructed&&!n->core->globals->failed;}
static MarvelStage01ProductGlobalData*data(const MarvelNativeInitialPlayer*n){return n->core->globals->data;}
static bool fail(MarvelNativeInitialPlayer*n){if(n)n->failed=true;return false;}
static bool hardware(void*u){MarvelNativeInitialPlayer*n=u;unsigned count=0;bool xid=false;return live(n)&&tmnxOriginalPadTopology(&count,&xid)&&count==4&&xid;}
static bool next(void*u,uint64_t*out){MarvelNativeInitialPlayer*n=u;MarvelProductGlobalServices*g=n->core->globals;if(!out||*out||!marvel_product_global_services_identity_begin(g))return false;bool ok=*g->serial!=UINT64_MAX;if(ok)*out=++*g->serial;return marvel_product_global_services_identity_end(g)&&ok;}
static bool reserve(MarvelNativeInitialPlayer*n,unsigned count,uint64_t*out){MarvelProductGlobalServices*g=n->core->globals;if(!marvel_product_global_services_identity_begin(g))return false;bool ok=*g->serial<=UINT64_MAX-count;if(ok){*out=*g->serial;*g->serial+=count;}return marvel_product_global_services_identity_end(g)&&ok;}
static bool menu(void*u,const MarvelSourceMenuCatalog*c){MarvelNativeInitialPlayer*n=u;return live(n)&&marvel_source_input_owns_menu(&data(n)->input,c);}
static bool count(void*u,uint64_t id,const MarvelSourceMenuAction*a,size_t*out){MarvelNativeInitialPlayer*n=u;return live(n)&&marvel_source_input_menu_custom_count(&data(n)->input,id,a,out);}
static bool over(void*u,uint64_t id,const MarvelSourceMenuAction*a,bool*out){MarvelNativeInitialPlayer*n=u;return live(n)&&marvel_source_input_menu_override_present(&data(n)->input,id,a,out);}
static bool priority(void*u,uint64_t id,const MarvelSourceMenuAction*a,bool*out){MarvelNativeInitialPlayer*n=u;return live(n)&&marvel_source_input_menu_priority_absent(&data(n)->input,id,a,out);}
static bool visit(void*u,uint64_t c,uint64_t v){MarvelNativeInitialPlayer*n=u;return live(n)&&n->ticking&&c==n->context&&v==n->source_tick&&n->source->owns_actual_update_players(n->source->ctx,v,n->tick_dt);}
static bool held(void*u,const MarvelXboxMenuInputOwner*x,const MarvelSourceMenuAction*a,bool just,float*out){
 (void)x;(void)just;MarvelNativeInitialPlayer*n=u;if(!out||!a||!hardware(n)||!n->ticking)return false;
 for(size_t i=0;i<data(n)->input.menu.action_count;i++)if(a==data(n)->input.menu.actions+i){*out=0;return true;}return false;
}
static bool sets(void*u,uint64_t id,const MarvelSourceMenuCatalog*m,const MarvelCookedPlayerInputCatalog*p){MarvelNativeInitialPlayer*n=u;return live(n)&&marvel_source_input_owns_sets(&data(n)->input,id,m,p);}
static bool game_visit(void*u,uint64_t id,uint64_t c,uint64_t v){MarvelNativeInitialPlayer*n=u;return id==n->controller.id&&visit(n,c,v);}
static bool game_priority(void*u,uint64_t id,const MarvelCookedPlayerInputAction*a,bool just,bool*out){MarvelNativeInitialPlayer*n=u;return live(n)&&marvel_source_input_player_priority(&data(n)->input,id,a,just,out);}
static bool game_count(void*u,uint64_t id,const MarvelCookedPlayerInputAction*a,size_t*out){MarvelNativeInitialPlayer*n=u;return live(n)&&marvel_source_input_player_custom_count(&data(n)->input,id,a,out);}
static bool game_over(void*u,uint64_t id,const MarvelCookedPlayerInputAction*a,bool*out){MarvelNativeInitialPlayer*n=u;return live(n)&&marvel_source_input_player_override_present(&data(n)->input,id,a,out);}
static bool pause(void*u,uint64_t id){MarvelNativeInitialPlayer*n=u;return live(n)&&marvel_source_input_game_pause_absent(&data(n)->input,id);}
static bool controller_tick(void*u,uint64_t id,uint64_t v){MarvelNativeInitialPlayer*n=u;return id==n->controller.id&&visit(n,n->context,v);}
static MarvelCookedBytes ready_name(MarvelNativeInitialPlayer*n,bool*ok){
 *ok=false;MarvelProductContextSnapshot s={0};
 if(!marvel_product_context_state_read(&n->core->process->source_context_state,&s)||s.handed_off)return (MarvelCookedBytes){0};
 if(!s.context){*ok=true;return (MarvelCookedBytes){0};}
 if(s.kind>MARVEL_BOOT_MAIN)return (MarvelCookedBytes){0};
 /* Registry register enforces source target ordinal==record index;
  * exact immutable type/id/ticket/object are published before the
  * synchronized ContextState snapshot. Helpers.SimplifyContextName
  * strips only comma/assembly qualification. */
 const MarvelStage01NativeBootContextInfo*c=&n->core->process->boot->registry.records[s.kind];
 if(c->id!=s.context||c->ticket!=s.ticket||c->kind!=s.kind||c->actual_source_object!=s.actual_source_object)return (MarvelCookedBytes){0};
 MarvelCookedBytes b=c->type;
 if(!b.data||!b.size)return (MarvelCookedBytes){0};
 const uint8_t*comma=memchr(b.data,',',b.size);if(comma)b.size=(size_t)(comma-b.data);
 *ok=b.size!=0;return b;
}
static bool owns_join(void*u,uint64_t v,unsigned i,uint64_t c,uint64_t s){
 MarvelNativeInitialPlayer*n=u;MarvelStage01ProductGlobalData*d=data(n);
 return live(n)&&n->adding&&!n->ready&&!n->constructing&&!i&&v==n->visit&&d->players.count==0&&c==n->controller.id&&n->gameplay.controller==c&&d->input.controller==&n->controller&&d->input.gameplay==&n->gameplay&&s==d->save.save.id&&marvel_product_player_saves_find(n->saves,s)==&d->save;
}
static bool owns_mark(void*u,const MarvelSourceSaveGame*s,uint64_t id){MarvelNativeInitialPlayer*n=u;return n&&n->adding&&n->constructing&&n->constructing->id==id&&n->constructing->save==s->id&&s==&data(n)->save.save&&marvel_product_player_saves_find(n->saves,s->id)==&data(n)->save;}
static bool before_reset(void*u,MarvelSourcePlayer*p){
 MarvelNativeInitialPlayer*n=u;MarvelStage01ProductGlobalData*d=data(n);
 if(!live(n)||!n->adding||p!=d->players.rows||!p->initial_platform_player||p->controller!=n->controller.id||p->save!=d->save.save.id||n->constructing)return false;
 n->constructing=p;bool ok=false;p->source_ready_context=ready_name(n,&ok);
 /* Actual source SetReady current context: no NetInfo in disconnected
  * local source, so no Packet2. Same actual SaveSystem lock protects the
  * native owner ID sidecar from simultaneous original missing-load thread. */
 if(!ok||!n->core->saves->lock||SDL_LockMutex(n->core->saves->lock))return false;
 ok=marvel_source_save_mark_initial_used(&d->save,p->save,p->id,n,owns_mark);
 return SDL_UnlockMutex(n->core->saves->lock)==0&&ok;
}
bool marvel_native_initial_player_owns_added3(void*u,const MarvelSourcePlayer*p){
 MarvelNativeInitialPlayer*n=u;return live(n)&&n->adding&&p&&p==n->constructing&&p==data(n)->players.rows&&data(n)->players.count==1&&p->id&&p->controller==n->controller.id&&p->save==data(n)->save.save.id&&p->initial_platform_player&&p->local&&!p->started&&p->hero_limit==2&&p->heroes[0].character_index==-1&&p->heroes[1].character_index==-1&&data(n)->save.save.used&&data(n)->save.save.owner==p->id;
}
bool marvel_native_initial_player_add(void*u,int32_t t,uint64_t uid,bool initial,uint64_t*out){
 MarvelNativeInitialPlayer*n=u;MarvelStage01ProductGlobalData*d=data(n);MarvelProductPlatformController*p=n->platform->controller;
 if(!live(n)||n->adding||n->ready||!out||*out||t!=6||uid||!initial||p->input_retry||p->initialized||!p->last_visit||n->platform->type!=-1||!hardware(n)||!marvel_product_player_saves_owns(n->saves)||!marvel_product_player_type_authority_owns_manager(n->types)||d->players.count||d->input.controller||d->input.gameplay||!d->players_ready||!d->settings_ready)return false;
 const MarvelProductOriginalType*ctor=NULL,*info=NULL;if(!marvel_product_original_types_lookup(n->types->types,MARVEL_TYPE_LOCAL_CONTROLLER,&ctor)||!marvel_product_original_types_lookup(n->types->types,MARVEL_TYPE_PLAYER_INFO,&info)||!ctor||!info)return false;
 n->visit=p->last_visit;n->adding=true;n->active_menu=true;unsigned ids=(unsigned)d->input.menu.action_count+1+18;uint64_t local=0;
 if(!reserve(n,ids,&local))return fail(n);uint64_t end=local+ids;
 n->menu_ops=(MarvelSourceControllerOwnerOps){n,menu,count,over,priority,visit,marvel_stage01_xbox_fna_virtual_buttons,marvel_stage01_xbox_fna_axis_just,held,hardware};
 n->game_ops=(MarvelSourceGameplayControllerOps){n,sets,game_visit,game_priority,game_count,game_over,pause,controller_tick};
 if(!marvel_source_controller_create_keyboard(&n->controller,&local,&d->input.menu,&n->menu_ops)||!marvel_source_input_registry_bind_controller(&d->input,&n->controller)||
 !marvel_source_gameplay_controller_bind(&n->gameplay,&n->controller,&d->input.player,&n->game_ops,&local)||local!=end||!marvel_source_input_registry_bind_gameplay(&d->input,&n->gameplay)||
 !marvel_source_players_add_local_initial(&d->players,n->visit,n->controller.id,d->save.save.id,n,owns_join,before_reset,next,&n->player)||n->player!=n->constructing)return fail(n);
 n->adding=false;n->ready=true;n->constructing=NULL;*out=n->player->id;return true;
}
bool marvel_native_initial_player_owns_player(void*u,const MarvelSourcePlayerManager*m,const MarvelSourcePlayer*p){
 MarvelNativeInitialPlayer*n=u;return live(n)&&n->ready&&!n->adding&&p&&p==n->player&&m==&data(n)->players&&m->count==1&&p==m->rows&&marvel_source_players_owns_unselected(m,m->id)&&p->controller==n->controller.id&&p->save==data(n)->save.save.id&&n->controller.logical_keyboard&&n->gameplay.controller==p->controller&&data(n)->save.save.used&&data(n)->save.save.owner==p->id;
}
bool marvel_native_initial_player_owns(void*u,uint64_t id,int32_t t,uint64_t uid){MarvelNativeInitialPlayer*n=u;return n&&t==6&&!uid&&n->player&&n->player->id==id&&marvel_native_initial_player_owns_player(n,&data(n)->players,n->player);}
bool marvel_native_initial_player_prepare(MarvelNativeInitialPlayer*n,const MarvelNativeInitialPlayerOps*o,MarvelNativePlatformInput*p,MarvelProductNativeCoreServices*c,MarvelProductPlayerSaveRegistry*s,MarvelProductPlayerTypeAuthority*t){
 if(!n||n->prepared||!o||!o->owns_actual_update_players||!o->owns_actual_reset_ready||!o->owns_actual_ready_up||!p||!c||!s||!t||!c->prepared)return false;
 *n=(MarvelNativeInitialPlayer){.source=o,.platform=p,.core=c,.saves=s,.types=t,.prepared=true};return live(n);
}
bool marvel_native_initial_player_tick(MarvelNativeInitialPlayer*n,uint64_t v,float dt){
 if(!live(n)||!n->ready||n->ticking||!v||v<=n->source_tick||!isfinite(dt)||dt<0||!n->source->owns_actual_update_players(n->source->ctx,v,dt)||!marvel_native_initial_player_owns_player(n,&data(n)->players,n->player))return false;
 MarvelProductContextSnapshot s={0};if(!marvel_product_context_state_read(&n->core->process->source_context_state,&s)||s.handed_off)return false;
 n->source_tick=v;n->tick_dt=dt;n->context=s.context;n->ticking=true;
 /* Actual PlayerInfo.Tick NetInfo null; BaseController.Tick source
  * ActivateSet base literal ret on backend without Steam. InputType6
  * IsDisconnected original >5 branch returns false. */
 if(!data(n)->players.source_player_lock||SDL_LockMutex(data(n)->players.source_player_lock)){n->ticking=false;return fail(n);}
 bool ok=hardware(n)&&marvel_source_controller_begin(&n->controller,s.context,v)&&marvel_source_controller_source_tick(&n->controller,v,dt)&&marvel_source_gameplay_controller_tick(&n->gameplay,v,dt);
 marvel_source_controller_end(&n->controller);if(SDL_UnlockMutex(data(n)->players.source_player_lock))ok=false;n->ticking=false;return ok||fail(n);
}
bool marvel_native_initial_player_reset_ready(MarvelNativeInitialPlayer*n){if(!marvel_native_initial_player_owns_player(n,&data(n)->players,n->player)||!n->source->owns_actual_reset_ready(n->source->ctx))return false;n->player->source_ready_context=(MarvelCookedBytes){0};return true;}
bool marvel_native_initial_player_ready_up(MarvelNativeInitialPlayer*n,uint64_t v){if(!marvel_native_initial_player_owns_player(n,&data(n)->players,n->player)||!n->source->owns_actual_ready_up(n->source->ctx,v))return false;bool ok=false;n->player->source_ready_context=ready_name(n,&ok);return ok;}
bool marvel_native_initial_player_button_family(void*u,uint64_t id,int32_t*t,int32_t*f,bool*d){
 MarvelNativeInitialPlayer*n=u;if(!t||!f||!d||!marvel_native_initial_player_owns_player(n,&data(n)->players,n->player)||id!=n->controller.id||!hardware(n))return false;
 *t=6;*f=9;*d=false;/* source InputManagerBase.GetButtonType keyboard9; fresh DualStickMode CLR false */return true;
}
bool marvel_native_initial_player_set_menu(void*u,const MarvelSourcePlayer*p){MarvelNativeInitialPlayer*n=u;if(!marvel_native_initial_player_owns_player(n,&data(n)->players,p)||!n->controller.logical_keyboard)return false;n->active_menu=true;return true;}

bool marvel_native_initial_player_no_menu_input(void*u,uint64_t id){MarvelNativeInitialPlayer*n=u;if(!hardware(n)||!n->active_menu||id!=n->controller.id||!marvel_native_initial_player_owns_player(n,&data(n)->players,n->player))return false;TmnxOriginalPadSample q[4];for(unsigned i=0;i<4;i++)if(!tmnxOriginalPadRead(i,q+i)||q[i].attached||!q[i].scan_epoch||q[i].scan_epoch!=q[0].scan_epoch)return false;return true;}
