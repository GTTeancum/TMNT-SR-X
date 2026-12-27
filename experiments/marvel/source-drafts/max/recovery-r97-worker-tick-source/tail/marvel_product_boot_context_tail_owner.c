#include "marvel_product_boot_context_tail_owner.h"
#include "marvel_product_context_state.h"
#include "render.h"
#include <math.h>
#include <string.h>
static bool root(const MarvelProductBootContextTailOwner*t)
{return t&&t->prepared&&!t->failed&&t->source&&t->app&&t->app->constructor_complete&&!t->app->failed&&
 t->source->owns_actual_root(t->source->ctx,t->app)&&t->app->globals&&t->app->globals->constructed&&!t->app->globals->failed&&
 t->app->source&&t->app->source->actual_global_provider&&t->app->source->actual_global_provider->render==t->render&&
 t->app->source->actual_global_provider->local==t->local&&t->render->globals==t->app->globals&&t->render->boot==t->app->boot;}
static bool live(const MarvelProductBootContextTailOwner*t)
{return root(t)&&t->app->boot_prepared&&t->app->boot->prepared&&!t->app->handed_off&&
 t->outer->prepared&&t->outer->app==t->app&&t->outer->render==t->render&&
 t->overlays->prepared&&!t->overlays->failed&&t->overlays->overlays==t->app->globals->overlays&&
 t->overlays->manager==&t->app->boot->manager&&t->overlays->network==t->local->network&&
 t->app->globals->local==t->local;}
/* The original process PlayerManager outlives each ContextInfo. Only
 * the actual main outer PlayerManager.Tick may retain this source tail
 * after boot handoff. Boot-only loader/overlay/network scopes still use
 * live(), never this authority. */
static bool player_live(const MarvelProductBootContextTailOwner*t)
{
 if(!root(t)||!t->outer||t->outer->thread!=SDL_ThreadID())return false;
 if(!t->app->handed_off)return live(t);
 MarvelProductContextSnapshot snap={0};
 return t->app->boot_prepared&&t->app->boot->prepared&&t->app->boot->handed_off&&
    t->app->postboot_bound&&t->app->contexts&&t->app->contexts->live&&t->app->contexts->async_selected&&
    t->outer->prepared&&t->outer->app==t->app&&t->outer->render==t->render&&
    t->app->globals->local==t->local&&t->app->boot->source_context_state&&
    marvel_product_context_state_read(t->app->boot->source_context_state,&snap)&&snap.handed_off&&snap.postboot_bound;
}
static bool fixed(const MarvelProductBootContextTailOwner*t,float dt)
{return live(t)&&t->app->boot->manager.ticking&&marvel_product_native_outer_owns_fixed(t->outer,t->outer->fixed,dt);}
static bool loader(const MarvelProductBootContextTailOwner*t,const MarvelBootContextRequest*q)
{
 if(!live(t)||!q||!t->outer->worker_render)return false;
 const MarvelStage01NativeBootLoadWorker*w=&t->app->boot->worker;
 return marvel_stage01_native_boot_load_on_worker((void*)w,w->worker,q);
}
static bool owner(void*u,const MarvelStage01ProductApplicationOwner*a){MarvelProductBootContextTailOwner*t=u;return root(t)&&a==t->app;}
static bool debug(void*u,float dt)
{
 MarvelProductBootContextTailOwner*t=u;MarvelProductDebugOwner*d=t&&t->app?t->app->globals->debug:NULL;
 if(!fixed(t,dt)||!d||!marvel_product_debug_owns(d)||
    !t->source->tick_actual_debug_menus(t->source->ctx,d,dt)||!isfinite(t->display_shader_timer+dt))return false;
 /* Original ContextManager.Tick #20065 offsets38..41 after four debug
    virtual Tick visits; Renderer consumes this actual source timer. */
 t->display_shader_timer+=dt;++t->debug_ticks;return true;
}
static bool loading(void*u,float dt){MarvelProductBootContextTailOwner*t=u;return fixed(t,dt)&&marvel_product_boot_overlay_tick_loading(t->overlays,dt);}
static bool popup(void*u,float dt,MarvelBootContextTickGates*out){MarvelProductBootContextTailOwner*t=u;return fixed(t,dt)&&marvel_product_boot_overlay_tick_popup_gates(t->overlays,dt,out);}
static bool dlc(void*u,float dt){MarvelProductBootContextTailOwner*t=u;return fixed(t,dt)&&marvel_product_boot_overlay_tick_dlc(t->overlays,dt);}
static bool pause_(void*u)
{
 MarvelProductBootContextTailOwner*t=u;
 if(!fixed(t,t->outer->fixed_dt))return false;
 const MarvelStage01NativeBootContextInfo*c=t->app->boot->registry.current;
 if(!c||!c->loaded||c->retired||c->id!=t->app->boot->manager.current||c->kind>MARVEL_BOOT_MAIN||
    !marvel_stage01_native_boot_registry_owns_loaded(&t->app->boot->registry,c->kind,c->id,c->ticket))return false;
 /* Exact source Context.Pause #19985 literal ret; actual Logo/Video/
    MainMenu inheritance inventory has no Pause override. */
 ++t->pause_visits;return true;
}
static bool visible(void*u,bool v){MarvelProductBootContextTailOwner*t=u;return fixed(t,t->outer->fixed_dt)&&marvel_product_boot_overlay_loading_visible(t->overlays,v);}
static bool cutscene_finished(void*u,uint64_t id,bool*out)
{
 MarvelProductBootContextTailOwner*t=u;
 if(!out||!fixed(t,t->outer->fixed_dt))return false;
 const MarvelStage01NativeBootContextInfo*c=t->app->boot->registry.current;
 const MarvelProductBootOverlayRuntime*r=t->overlays;
 if(!c||c->id!=id||!c->loaded||c->retired||!r->ops->owns_empty_loading_animator(r->ops->ctx,r->overlays))return false;
 /* TickCutsceneFinished #20064 returns true iff !Visible OR Finished.
    Actual original empty loading Animator has no authored clip and
    original constructor Finished=false; no fake EOF. */
 *out=!r->overlays->loading_visible;return true;
}
static bool pack_reload(void*u){MarvelProductBootContextTailOwner*t=u;const MarvelBootContextRequest*q=&t->app->boot->worker.request;return loader(t,q)&&t->local->pack_should_reload&&t->source->complete_actual_pack_reload(t->source->ctx)&&!t->local->pack_should_reload;}
static bool sync_(void*u,bool v)
{
 MarvelProductBootContextTailOwner*t=u;const MarvelBootContextRequest*q=t&&t->app?&t->app->boot->worker.request:NULL;
 return !v&&loader(t,q)&&!t->app->boot->registry.current&&marvel_product_local_network_set_received_sync(t->local->network,false);
}
static bool actual_player_rows(MarvelProductBootContextTailOwner*t)
{
 MarvelStage01ProductGlobalData*g=t->app->globals->data;
 if(!g->players_constructed||!g->player_manager||
    !marvel_source_players_owns_constructor(&g->players,g->player_manager,false)||g->players.class_empty_only||g->players.count>MARVEL_SOURCE_MAX_PLAYERS)return false;
 for(size_t i=0;i<g->players.count;++i){const MarvelSourcePlayer*p=g->players.rows+i;
    if(!p->local||!p->live||!t->source->owns_actual_local_player||
       !t->source->owns_actual_local_player(t->source->ctx,&g->players,p))return false;}
 if(t->players&&t->players!=&g->players)return false;
 t->players=&g->players;return true;
}
static bool actual_players(MarvelProductBootContextTailOwner*t)
{
 MarvelStage01ProductGlobalData*g=t->app->globals->data;
 if(t->player_getter_live||!g->players_constructed||!g->player_manager)return false;
 t->player_getter_live=true;
 bool ok=marvel_product_global_services_player_singleton(t->app->globals);
 t->player_getter_live=false;
 return ok&&actual_player_rows(t);
}
bool marvel_product_boot_context_tail_before_load(void*u,const MarvelBootContextRequest*q)
{
 MarvelProductBootContextTailOwner*t=u;
 if(!q||!fixed(t,t->outer->fixed_dt)||t->app->boot->manager.worker||q!=&t->app->boot->manager.next||
    !t->app->boot->manager.request_pending||!q->ticket||t->last_reset_ticket==q->ticket||
    !actual_players(t)||!marvel_product_local_network_boot_ready(t->local->network))return false;
 /* Object overload SwitchToContext #20091 reaches ResetReady #10327
    after derived source asset branch. Empty actual player list has no
    per-player mutations; authored online true still sends Packet2
    reliable/null, native genuine disconnected Write returns no send. */
 if(t->packet_reset_live)return false;
 for(size_t i=0;i<t->players->count;++i){MarvelSourcePlayer*p=t->players->rows+i;
    if(!t->source->reset_actual_player_ready||!t->source->reset_actual_player_ready(t->source->ctx,p,q->ticket))return false;
 }
 t->packet_reset_live=true;t->packet_visit=t->outer->fixed;
 bool sent=marvel_product_local_network_write(t->local->network,t->packet_visit,2,NULL,true,NULL);
 t->packet_reset_live=false;t->packet_visit=0;
 if(!sent)return false;
 t->last_reset_ticket=q->ticket;++t->ready_resets;return true;
}
static const char*type_name(MarvelSourceBootKind k)
{return k==MARVEL_BOOT_LOGO?"LogoScreen":k==MARVEL_BOOT_VIDEO?"VideoContext":k==MARVEL_BOOT_MAIN?"MainMenu":NULL;}
static bool logo_content(void*u,MarvelStage01NativeLogoContent*c,uint64_t id)
{
 MarvelProductBootContextTailOwner*t=u;
 if(!live(t)||!loader(t,&t->app->boot->worker.request)||!c||c!=&t->app->boot->logo_content||c->prepared)return false;
 const MarvelStage01NativeBootContextInfo*v=t->app->boot->registry.current;
 return v&&v->kind==MARVEL_BOOT_LOGO&&v->id==id&&!v->loaded&&!v->base_init&&
    t->source->prepare_actual_logo_content(t->source->ctx,c,id);
}
static bool video_source_prepare(void*u,MarvelStage01OpeningVideoProofOwner*c,uint64_t id)
{
 MarvelProductBootContextTailOwner*t=u;const MarvelStage01NativeBootContextInfo*v=t&&t->app?t->app->boot->registry.current:NULL;
 return live(t)&&loader(t,&t->app->boot->worker.request)&&c==&t->app->boot->video_proof&&v&&v->kind==MARVEL_BOOT_VIDEO&&
    v->id==id&&!v->loaded&&v->base_init==1&&!v->base_reset&&t->source->prepare_actual_video_source(t->source->ctx,c,id);
}
static bool video_source_owns(void*u,const MarvelStage01OriginalVideoSourceLease*c,uint64_t id)
{
 MarvelProductBootContextTailOwner*t=u;
 return live(t)&&c==&t->app->boot->video_proof.source&&t->source->owns_actual_video_source(t->source->ctx,c,id);
}
static bool video_source_retire(void*u,MarvelStage01OpeningVideoProofOwner*c,uint64_t id,uint64_t frame)
{
 MarvelProductBootContextTailOwner*t=u;const MarvelStage01NativeBootContextInfo*v=t&&t->app?t->app->boot->registry.current:NULL;
 return live(t)&&loader(t,&t->app->boot->worker.request)&&c==&t->app->boot->video_proof&&v&&v->kind==MARVEL_BOOT_VIDEO&&
    v->id==id&&v->base_uninit==1&&frame&&t->source->retire_actual_video_source(t->source->ctx,c,id,frame);
}
SDL_atomic_t marvel_tail_finish_diagnostic;
static bool finish(void*u,uint64_t id,const MarvelBootContextRequest*q)
{
 MarvelProductBootContextTailOwner*t=u;bool connected=true;unsigned channel=0;
 SDL_AtomicSet(&marvel_tail_finish_diagnostic,1);
 if(!loader(t,q)||!id||t->last_load_context==id||t->last_reset_ticket!=q->ticket||
    !t->source->owns_actual_load_tail(t->source->ctx,q,id))return false;
 SDL_AtomicSet(&marvel_tail_finish_diagnostic,2);
 if(!actual_players(t))return false;
 SDL_AtomicSet(&marvel_tail_finish_diagnostic,3);
 const MarvelStage01NativeBootContextInfo*c=t->app->boot->registry.current;
 const char*name=c?type_name(c->kind):NULL;
 if(!c||!name||c->id!=id||c->ticket!=q->ticket||c->kind!=q->target||!c->loaded||c->source_load!=1||c->regain_focus!=1||
    !marvel_product_local_network_connected(t->local->network,&connected)||connected||
    !marvel_product_local_network_source_channel(t->local->network,name,&channel))return false;
 /* LoadContext #20079 0x26b..2d4: waitForGameSync=false on genuine
    disconnect, DelayContextValidation, exact Context.NetworkChannel
    getter, then actual PlayerManager.ReadyUp backing field. */
 SDL_AtomicSet(&marvel_tail_finish_diagnostic,4);
 if(!marvel_product_local_network_delay_context_validation(t->local->network)||t->channel_write_live)return false;
 SDL_AtomicSet(&marvel_tail_finish_diagnostic,5);
 t->channel_write_live=true;t->channel_value=channel;
 bool stored=marvel_product_local_network_set_channel(t->local->network,channel);
 t->channel_write_live=false;t->channel_value=0;
 if(!stored)return false;
 SDL_AtomicSet(&t->players->source_do_ready_up,1);++t->ready_up_visits;
 t->last_load_context=id;++t->load_tails;SDL_AtomicSet(&marvel_tail_finish_diagnostic,100);return true;
}
static bool source_ready_up(MarvelProductBootContextTailOwner*t,uint64_t fixed_visit,bool process)
{
 /* Exact source PlayerManager.Tick #10335 after real UpdatePlayers:
    requestedSave=false; if _doReadyUp, read current actual path and
    SetReady for local PlayerInfo, then clear. Source SimplifyContextName
    #12239 strips only comma suffix; not a fabricated context name.
    The source NetInfo-null local branch sends no per-player Packet2 and
    ReadyForOnline is false. Empty list retains earlier no-party branch. */

 if(SDL_AtomicGet(&t->players->source_do_ready_up)){
    if(t->ready_capture_live||!t->app->boot->source_context_state||
       !marvel_product_context_state_read(t->app->boot->source_context_state,&t->ready_context)||
       t->ready_context.handed_off!=t->app->handed_off)return false;
    MarvelCookedBytes k={0};
    if(t->ready_context.handed_off){
       /* #20010 last ContextInfo, #20023 current Path (empty when null),
          #20024 SimplifyContextName: use committed snapshot of source
          Path even before Context ctor. Never inspect mutable native row. */
       if(!t->ready_context.postboot_bound)return false;
       k=t->ready_context.postboot_type;
       if((!k.data&&k.size)||(!t->ready_context.context&&(k.data||k.size)))return false;
    }else if(t->ready_context.context){
       if(t->ready_context.kind>MARVEL_BOOT_MAIN)return false;
       /* Immutable per-kind BootRegistry row is published before the
          synchronized context snapshot. Never dereference mutable
          registry.current, or its concurrently retired flag. */
       const MarvelStage01NativeBootContextInfo*c=t->app->boot->registry.records+t->ready_context.kind;
       if(c->id!=t->ready_context.context||c->ticket!=t->ready_context.ticket||
          c->actual_source_object!=t->ready_context.actual_source_object||
          c->kind!=t->ready_context.kind||!c->type.data||!c->type.size)return false;
       k=c->type;
    }
    /* Original SimplifyContextName returns substring before first
       comma, including legitimate empty prefix. Preserve empty Path. */
    for(size_t i=0;i<k.size;++i)if(k.data[i]==','){k.size=i;break;}
    if(!t->ready_context.handed_off&&t->ready_context.context&&!k.size)return false;
    t->ready_name=k;t->ready_fixed=fixed_visit;t->ready_capture_live=true;
    /* #10335 IL002d: independent true PlayerManager.Singleton
       after the actual ContextNameStripped source getter. */
    bool ok=!process||actual_players(t);
    for(size_t i=0;ok&&i<t->players->count;++i){MarvelSourcePlayer*p=t->players->rows+i;
       if(!t->source->set_actual_player_ready||!t->source->set_actual_player_ready(t->source->ctx,p,t->ready_context.context,k)){ok=false;break;}}
    t->ready_capture_live=false;t->ready_fixed=0;
    t->ready_context=(MarvelProductContextSnapshot){0};t->ready_name=(MarvelCookedBytes){0};
    if(!ok)return false;
    SDL_AtomicCAS(&t->players->source_do_ready_up,1,0);
 }
 return true;
}
bool marvel_product_boot_context_tail_player_tick(MarvelProductBootContextTailOwner*t,uint64_t outer,uint64_t fixed_visit,float dt)
{
 if(!player_live(t)||!outer||!fixed_visit||fixed_visit<=t->last_ready_fixed||!isfinite(dt)||dt<0||
    !marvel_product_paris_tick_owns_source_visit(t->outer->paris,MARVEL_PARIS_PLAYER_TICK,outer,fixed_visit,dt)||!actual_players(t)||
    (!t->players->count?!t->source->owns_actual_empty_player_tick(t->source->ctx,t->players,outer,fixed_visit,dt):
      (!t->source->owns_actual_local_player_tick||!t->source->owns_actual_local_player_tick(t->source->ctx,t->players,outer,fixed_visit,dt))))return false;
 t->players->source_requested_save=false;
 if(!source_ready_up(t,fixed_visit,false))return false;
 t->last_ready_fixed=fixed_visit;return true;
}
bool marvel_product_boot_context_tail_player_tick_process(MarvelProductBootContextTailOwner*t,uint64_t outer,uint64_t fixed_visit,float dt)
{
 if(!player_live(t)||!t->app->handed_off||!outer||!fixed_visit||fixed_visit<=t->last_ready_fixed||!isfinite(dt)||dt<0||
    !t->source->owns_actual_process_player_tail||
    !marvel_product_paris_tick_owns_source_visit(t->outer->paris,MARVEL_PARIS_PLAYER_TICK,outer,fixed_visit,dt)||
    !t->source->owns_actual_process_player_tail(t->source->ctx,&t->app->globals->data->players,outer,fixed_visit,dt)||
    !actual_player_rows(t)||t->players->count!=1)return false;
 /* Exact #10335 source instance uses its same Players after UpdatePlayers.
    No extra Singleton before actual requestedSave=false. */
 t->players->source_requested_save=false;
 if(!source_ready_up(t,fixed_visit,true))return false;
 /* Exact independent #10335 IL0076 Singleton then ReadyForOnline
    #10293 enumerates real Players and returns false upon first NetInfo null.
    Only this genuine one-local source branch is admitted. */
 if(!actual_players(t)||t->players->count!=1)return false;
 const MarvelSourcePlayer*p=t->players->rows;
 if(!p->source_net_info_assigned||p->source_net_info)return false;
 t->process_ready_online=false;t->process_ready_online_fixed=fixed_visit;t->last_ready_fixed=fixed_visit;return true;
}
bool marvel_product_boot_context_tail_owns_player_getter(const MarvelProductBootContextTailOwner*t)
{
 if(!t||!t->player_getter_live)return false;
 if(player_live(t)&&t->outer->outer_live&&
    marvel_product_paris_tick_owns_source_visit(t->outer->paris,MARVEL_PARIS_PLAYER_TICK,t->outer->outer,t->outer->fixed,t->outer->fixed_dt))return true;
 if(!live(t))return false;
 const MarvelStage01NativeBootRuntime*b=t->app->boot;
 return (fixed(t,t->outer->fixed_dt)&&b->manager.request_pending&&!b->manager.worker)||loader(t,&b->worker.request);
}
bool marvel_product_boot_context_tail_owns_resetready_packet(const MarvelProductBootContextTailOwner*t,uint64_t manager,uint64_t visit,unsigned packet,const void*payload,bool reliable,const void*recipient)
{
 return live(t)&&t->packet_reset_live&&visit&&visit==t->packet_visit&&manager==t->local->network->manager&&
    packet==2&&!payload&&reliable&&!recipient&&fixed(t,t->outer->fixed_dt)&&
    t->app->boot->manager.request_pending&&!t->app->boot->manager.worker;
}
bool marvel_product_boot_context_tail_owns_network_channel(const MarvelProductBootContextTailOwner*t,uint64_t manager,unsigned value)
{
 if(!live(t)||manager!=t->local->network->manager||value>255||!loader(t,&t->app->boot->worker.request))return false;
 const MarvelStage01NativeBootRegistry*r=&t->app->boot->registry;
 return (t->channel_write_live&&value==t->channel_value&&r->current&&r->current->loaded)||
    (value==255&&r->source_uninit_channel_live&&r->current&&r->current->loaded&&!r->current->base_uninit);
}
bool marvel_product_boot_context_tail_owns_display_toggle(void*u,uint64_t id,bool enabled)
{
 MarvelProductBootContextTailOwner*t=u;
 if(!live(t)||!loader(t,&t->app->boot->worker.request))return false;
 const MarvelStage01NativeBootContextInfo*c=t->app->boot->registry.current;
 return c&&c->id==id&&(c->kind==MARVEL_BOOT_LOGO||c->kind==MARVEL_BOOT_VIDEO)&&
    (enabled?(c->loaded&&c->base_uninit==1):(!c->loaded&&c->base_init==1&&!c->base_uninit));
}
static bool display(void*u,uint64_t id,bool v)
{
 MarvelProductBootContextTailOwner*t=u;
 if(!marvel_product_boot_context_tail_owns_display_toggle(t,id,v)||
    !marvel_original_boot_display_toggle(&t->render->composition,id,v))return false;
 ++t->display_writes;return true;
}
static bool sampler(void*u,uint64_t id,bool value)
{
 MarvelProductBootContextTailOwner*t=u;
 if(!live(t)||!loader(t,&t->app->boot->worker.request))return false;
 const MarvelStage01NativeBootContextInfo*c=t->app->boot->registry.current;
 MarvelStage01NativeOpeningVideo*v=&t->app->boot->session.video;
 if(!c||c->kind!=MARVEL_BOOT_VIDEO||c->id!=id||!v->prepared||!v->texture_live||v->context!=id||
    !v->source||!v->source->verified)return false;
 /* Source Video.Reset #19858, then genuine Video.RegainFocus #19859
    after source Load, then Video.Uninit #19857. Never accept a generic
    duplicate or a write from a different source Context/Renderer. */
 if(value){
    if(c->loaded||c->base_init!=1||c->base_reset!=1||c->base_uninit||c->regain_focus)return false;
    if(c->source_load==0){if(t->forced_sampler||t->last_sampler_context==id||t->sampler_writes!=0)return false;}
    else if(c->source_load==1){if(!t->forced_sampler||t->last_sampler_context!=id||t->sampler_writes!=1)return false;}
    else return false;
 }else if(!t->forced_sampler||!c->loaded||c->source_load!=1||c->regain_focus!=1||
    c->base_uninit!=1||t->last_sampler_context!=id||t->sampler_writes!=2)return false;
#ifdef TMNX_MARVEL_ORIGINAL_FORCED_SAMPLER
 bool stored=value&&c->source_load==1?tmnxRenderOriginalReapplyForcedSampler(id):tmnxRenderOriginalSetForcedSampler(id,value);
 if(!stored||!tmnxRenderOriginalOwnsForcedSampler(id,value))return false;
#else
 if(!t->source->set_actual_forced_sampler(t->source->ctx,&t->render->renderer,id,value)||
    !t->source->owns_actual_forced_sampler(t->source->ctx,&t->render->renderer,id,value))return false;
#endif
 t->forced_sampler=value;t->last_sampler_context=id;++t->sampler_writes;return true;
}
static bool save(void*u,bool*out){MarvelProductBootContextTailOwner*t=u;return out&&live(t)&&t->source->read_actual_save_loading(t->source->ctx,out);}
static bool button(void*u,unsigned i,const TmnxOriginalPadSample*p,unsigned*out,bool*j){
 MarvelProductBootContextTailOwner*t=u;return fixed(t,t->outer->fixed_dt)&&p&&out&&j&&t->source->read_actual_button_type(t->source->ctx,i,p,out,j);}
bool marvel_product_boot_context_tail_read_shader_timer(const MarvelProductBootContextTailOwner*t,float*out)
{if(!live(t)||!out||!isfinite(t->display_shader_timer))return false;*out=t->display_shader_timer;return true;}
bool marvel_product_boot_context_tail_prepare(MarvelProductBootContextTailOwner*t,const MarvelProductBootContextTailOps*s,
    MarvelStage01ProductApplicationOwner*a,MarvelProductNativeOuterFrame*f,MarvelProductBootOverlayRuntime*o,
    MarvelProductBootRenderRegistration*r,MarvelProductLocalServices*l)
{
 if(!t||t->prepared||!s||!s->ctx||!s->owns_actual_root||!s->tick_actual_debug_menus||!s->read_actual_save_loading||
    !s->read_actual_button_type||!s->complete_actual_pack_reload||
#ifndef TMNX_MARVEL_ORIGINAL_FORCED_SAMPLER
    !s->set_actual_forced_sampler||!s->owns_actual_forced_sampler||
#endif
    !s->owns_actual_empty_player_tick||!s->prepare_actual_logo_content||!s->prepare_actual_video_source||!s->owns_actual_video_source||!s->retire_actual_video_source||!s->owns_actual_load_tail||!a||!f||!o||!r||!l)return false;
 *t=(MarvelProductBootContextTailOwner){.source=s,.app=a,.outer=f,.overlays=o,.render=r,.local=l,.prepared=true};
 if(!root(t)||a->boot_prepared)return false;
 t->ops=(MarvelProductNativeBootSource){.ctx=t,.owns_application=owner,.tick_debug_prefix=debug,.tick_loading_overlays=loading,.tick_popup_gates=popup,
   .tick_dlc=dlc,.pause_context=pause_,.loading_animation_visible=visible,.tick_cutscene_finished=cutscene_finished,
   .reload_actual_asset_packs=pack_reload,.set_received_game_sync=sync_,.prepare_actual_logo_content=logo_content,.prepare_actual_video_source=video_source_prepare,
    .owns_actual_video_source=video_source_owns,.retire_actual_video_source=video_source_retire,.finish_source_load=finish,.display_shader=display,
   .video_sampler=sampler,.save_loading=save,.read_original_button_type=button,.before_actual_load=marvel_product_boot_context_tail_before_load};
 return true;
}
const MarvelProductNativeBootSource*marvel_product_boot_context_tail_ops(const MarvelProductBootContextTailOwner*t)
{return root(t)?&t->ops:NULL;}

bool marvel_product_boot_context_tail_owns_ready_capture(const MarvelProductBootContextTailOwner*t,
    const MarvelSourcePlayer*p,uint64_t fixed_visit,uint64_t context,MarvelCookedBytes name)
{
 if(!player_live(t)||!t->ready_capture_live||!fixed_visit||fixed_visit!=t->ready_fixed||
    fixed_visit!=t->outer->fixed||!t->players||!p||!p->local||!p->live||
    context!=t->ready_context.context||name.data!=t->ready_name.data||name.size!=t->ready_name.size)return false;
 for(size_t i=0;i<t->players->count;++i)if(t->players->rows+i==p)return true;
 return false;
}
