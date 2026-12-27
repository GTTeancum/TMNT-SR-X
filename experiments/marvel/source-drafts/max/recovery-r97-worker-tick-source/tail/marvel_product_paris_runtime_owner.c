#include "marvel_product_paris_runtime_owner.h"
#include <3ds.h>
#include "render.h"
#include "marvel_product_postboot_registry.h"
#include <math.h>
#include <string.h>
static bool root(const MarvelProductParisRuntimeOwner*r)
{
 return r&&r->prepared&&r->source&&r->app&&r->app->constructor_complete&&!r->app->failed&&r->app->globals&&
    r->source->owns_actual_root(r->source->ctx,r->app)&&r->core->globals==r->app->globals&&r->core->process->boot==r->app->boot&&
    r->occurrence->app==r->app&&r->occurrence->outer==r->outer&&r->save->system==r->core->saves&&r->save->paris==r->paris;
}
static bool live(const MarvelProductParisRuntimeOwner*r)
{return root(r)&&r->app->boot_prepared&&r->app->boot->prepared&&r->paris->prepared&&!r->paris->failed;}
static bool actual_outer(void*u,uint64_t id,float dt){MarvelProductParisRuntimeOwner*r=u;return live(r)&&marvel_product_native_outer_owns_frame(r->outer,id,dt);}
static bool owns_root(void*u,const MarvelStage01ProductApplicationOwner*a){MarvelProductParisRuntimeOwner*r=u;return live(r)&&r->app==a;}
static bool draw_post(void*u,const MarvelStage01ProductApplicationOwner*a,uint64_t id){MarvelProductParisRuntimeOwner*r=u;return owns_root(r,a)&&a->handed_off&&r->source->draw_actual_postboot(r->source->ctx,a,id);}
static bool init_state(void*u,bool*i,bool*b){MarvelProductParisRuntimeOwner*r=u;return live(r)&&marvel_stage01_product_application_read_init(r->app,i,b);}
static bool start(void*u){MarvelProductParisRuntimeOwner*r=u;return live(r)&&marvel_stage01_product_application_start_init(r->app);}
static bool finish(void*u){MarvelProductParisRuntimeOwner*r=u;return live(r)&&r->app->boot->global.start_returned&&marvel_stage01_product_application_finish_init(r->app);}
static bool step(void*u,float*out){MarvelProductParisRuntimeOwner*r=u;if(!live(r)||!out)return false;*out=0.01666666753590107f;return true;}
static bool active(void*u,bool*out){MarvelProductParisRuntimeOwner*r=u;return out&&live(r)&&r->source->read_actual_game_active(r->source->ctx,out);}
static bool steam_overlay(void*u,bool*out){MarvelProductParisRuntimeOwner*r=u;bool steam=true;if(!out||!live(r)||!marvel_product_native_core_read_steam(r->core,&steam)||steam)return false;
 /* Actual native Steam provider absent, source overlay flag default false. */
 *out=false;return true;}
static bool input_game_active(void*u,bool value){MarvelProductParisRuntimeOwner*r=u;if(!live(r)||!r->core->input->input_initialized||!r->outer->outer_live)return false;
 r->core->input->game_active=value;return true;}
static bool set_changed(void*u,bool v){MarvelProductParisRuntimeOwner*r=u;if(!live(r)||!r->outer->outer_live)return false;r->frame_changed=v;return true;}
static bool read_changed(void*u,bool*v){MarvelProductParisRuntimeOwner*r=u;if(!live(r)||!v||!r->outer->outer_live)return false;*v=r->frame_changed;return true;}
static bool players(MarvelProductParisRuntimeOwner*r,MarvelSourcePlayerManager**out)
{
 if(r->player_getter_inflight||!r->app->globals->data->players_constructed)return false;
 r->player_getter_inflight=true;bool ok=marvel_product_global_services_player_singleton(r->app->globals);r->player_getter_inflight=false;
 MarvelStage01ProductGlobalData*g=r->app->globals->data;
 if(!ok||!marvel_source_players_owns_constructor(&g->players,g->player_manager,false)||g->players.class_empty_only)return false;
 *out=&g->players;return true;
}
bool marvel_product_paris_runtime_owns_player_getter(const MarvelProductParisRuntimeOwner*r)
{return live(r)&&r->player_getter_inflight&&r->outer->outer_live&&r->paris->source_visit_live&&
 (r->paris->source_visit==MARVEL_PARIS_RENDERER_TICK||r->paris->source_visit==MARVEL_PARIS_PLAYER_TICK);}
static bool renderer(MarvelProductParisRuntimeOwner*r,float dt)
{
 MarvelProductGlobalProvider*p=r->app->source->actual_global_provider;MarvelSourcePlayerManager*list=NULL;bool game_active;
 if(!p||!p->cursor_ready||!p->cursor.set||animatorMarvelMessageFault(&p->cursor)||!active(r,&game_active)||!players(r,&list)||
    !marvel_product_frontend_buttons_owns(r->app->globals->frontend,r->app->globals->buttons)||
    r->app->globals->data->engine.max_players!=4)return false;
 /* Original Renderer.Tick #15539: existing Cursor makes window mouse
    visibility !Game.IsActive, then Cursor.Animator.Tick and ButtonRender. */
 p->platform->is_mouse_visible=!game_active;animatorTick(&p->cursor,dt);
 if(animatorMarvelMessageFault(&p->cursor))return false;
 /* Actual ButtonRender.Tick #16049 enumerates 4*28 button and 4*256
    key timers. Detect... methods check actual source PlayerManager list;
    empty real roster gives no flashes. Nonempty actual participant must
    use real source controller/provider, never synthesize a pad. */
 for(unsigned i=0;i<4;++i){
    for(unsigned j=0;j<28;++j){bool flash=false;
       if(!r->disable_button_flash&&i<list->count&&!r->source->read_actual_button_flash(r->source->ctx,list,i,j,false,&flash))return false;
       if(flash)r->button_flash[j][i]=.08f;if(r->button_flash[j][i]>0)r->button_flash[j][i]-=dt;++r->button_tests;}
    for(unsigned j=0;j<256;++j){bool flash=false;
       if(!r->disable_button_flash&&i<list->count&&!r->source->read_actual_button_flash(r->source->ctx,list,i,j,true,&flash))return false;
       if(flash)r->key_flash[j][i]=.08f;if(r->key_flash[j][i]>0)r->key_flash[j][i]-=dt;++r->key_tests;}
 }
 ++r->renderer_ticks;return true;
}
static bool input(MarvelProductParisRuntimeOwner*r,uint64_t fixed)
{
 if(!r->core->input->input_initialized||fixed<=r->last_input_fixed)return false;
 unsigned slots;bool xid;if(!tmnxOriginalPadTopology(&slots,&xid)||slots!=4||!xid)return false;
 /* Actual native scan at original fixed InputManager.Tick, no synthetic
    press. Source Steam-specific branch legitimately absent on this port. */
 hidScanInput();
 for(unsigned i=0;i<4;++i){if(!tmnxOriginalPadRead(i,r->pads+i)||!r->pads[i].scan_epoch||
   (i&&r->pads[i].scan_epoch!=r->pads[0].scan_epoch))return false;}
 if(r->pads[0].scan_epoch<=r->source_scan)return false;
 r->source_scan=r->pads[0].scan_epoch;r->last_input_fixed=fixed;++r->input_ticks;return true;
}
static bool sample(const TmnxOriginalPadSample*a,const TmnxOriginalPadSample*b){
 return a->scan_epoch==b->scan_epoch&&a->attachment_generation==b->attachment_generation&&a->instance==b->instance&&
    a->port==b->port&&a->attached==b->attached&&a->previous_attached==b->previous_attached&&
    a->current.buttons==b->current.buttons&&a->previous.buttons==b->previous.buttons&&
    !memcmp(a->current.axis,b->current.axis,sizeof a->current.axis)&&!memcmp(a->previous.axis,b->previous.axis,sizeof a->previous.axis);}
bool marvel_product_paris_runtime_button_type(void*u,unsigned i,const TmnxOriginalPadSample*p,unsigned*out,bool*j)
{
 MarvelProductParisRuntimeOwner*r=u;
 if(!live(r)||!p||!out||!j||i>=4||!p->attached||!p->attachment_generation||!p->port||
    !sample(p,&r->pads[i])||r->last_input_fixed!=r->outer->fixed||!marvel_product_native_outer_owns_fixed(r->outer,r->outer->fixed,r->outer->fixed_dt))return false;
 /* Actual compiled XID-only native provider gives Xbox family0; actual
    original IsJapanese from the same mutable source InputManager. */
 *out=0;*j=r->core->input->japanese;return true;
}
bool marvel_product_paris_runtime_owns_platform_visit(const MarvelProductParisRuntimeOwner*r,MarvelPlatformControllerCaller c,uint64_t v)
{return live(r)&&c==MARVEL_PLATFORM_UPDATE&&v&&r->platform_inflight&&v==r->platform_token&&
 marvel_product_paris_tick_owns_source_visit(r->paris,MARVEL_PARIS_PLATFORM_TICK,r->outer->outer,r->platform_fixed,r->paris->source_dt);}
static bool platform(MarvelProductParisRuntimeOwner*r,uint64_t fixed)
{
 uint64_t token=0;MarvelProductGlobalServices*g=r->app->globals;
 if(r->platform_inflight||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<UINT64_MAX;if(ok)token=++*g->serial;
 if(!marvel_product_global_services_identity_end(g)||!ok)return false;
 r->platform_inflight=true;r->platform_token=token;r->platform_fixed=fixed;
 ok=marvel_product_platform_controller_visit(r->app->source->actual_global_provider->controllers,MARVEL_PLATFORM_UPDATE,token);
 r->platform_inflight=false;r->platform_token=0;r->platform_fixed=0;if(ok)r->last_platform_fixed=fixed;return ok;
}
bool marvel_product_paris_runtime_owns_empty_player_tick(void*u,const MarvelSourcePlayerManager*p,uint64_t outer,uint64_t fixed,float dt)
{
 MarvelProductParisRuntimeOwner*r=u;
 return live(r)&&r->player_update_inflight&&p==&r->app->globals->data->players&&!p->count&&
    marvel_product_paris_tick_owns_source_visit(r->paris,MARVEL_PARIS_PLAYER_TICK,outer,fixed,dt);
}
bool marvel_product_paris_runtime_owns_player_rows(const MarvelProductParisRuntimeOwner*r,const MarvelSourcePlayerManager*m,uint64_t outer,uint64_t fixed,float dt)
{
 return live(r)&&r->player_rows_inflight&&!r->player_update_inflight&&m==r->player_rows_owner&&
    m==&r->app->globals->data->players&&outer==r->player_rows_outer&&fixed==r->player_rows_fixed&&dt==r->player_rows_dt&&
    r->last_input_fixed==fixed&&r->source_scan&&r->last_platform_fixed==fixed&&
    marvel_product_paris_tick_owns_source_visit(r->paris,MARVEL_PARIS_PLAYER_TICK,outer,fixed,dt);
}
static bool player_tick(MarvelProductParisRuntimeOwner*r,uint64_t outer,uint64_t fixed,float dt)
{
 MarvelSourcePlayerManager*p=NULL;if(!players(r,&p)||r->player_update_inflight||r->player_rows_inflight)return false;
 r->player_rows_inflight=true;r->player_rows_owner=p;r->player_rows_outer=outer;r->player_rows_fixed=fixed;r->player_rows_dt=dt;
 bool updated=r->source->update_actual_players(r->source->ctx,p,outer,fixed,dt);
 r->player_rows_inflight=false;r->player_rows_owner=NULL;r->player_rows_outer=0;r->player_rows_fixed=0;r->player_rows_dt=0;
 if(!updated)return false;r->last_player_rows=fixed;
 /* Direct empty-source ReadyUp branch after real UpdatePlayers. For
    nonempty actual Controller/PlayerInfo state use separate source owner. */
 r->player_update_inflight=true;
 bool process=false,ok=true;
 if(r->source->read_actual_process_player_tail||r->source->finish_actual_process_player_tail){
    ok=r->source->read_actual_process_player_tail&&r->source->finish_actual_process_player_tail&&
       r->source->read_actual_process_player_tail(r->source->ctx,p,outer,fixed,dt,&process);
 }
 if(ok)ok=process?marvel_product_boot_context_tail_player_tick_process(r->occurrence->tail,outer,fixed,dt):
    marvel_product_boot_context_tail_player_tick(r->occurrence->tail,outer,fixed,dt);
 if(ok&&process)ok=r->source->finish_actual_process_player_tail(r->source->ctx,p,outer,fixed,dt);
 r->player_update_inflight=false;return ok;
}
static bool visit(void*u,MarvelParisTickVisit v,uint64_t outer,uint64_t fixed,float dt)
{
 MarvelProductParisRuntimeOwner*r=u;MarvelProductGlobalServices*g=r?r->app->globals:NULL;
 if(!live(r)||!marvel_product_paris_tick_owns_source_visit(r->paris,v,outer,fixed,dt))return false;
 switch(v){
 case MARVEL_PARIS_RENDERER_TICK:return renderer(r,dt);
 case MARVEL_PARIS_SAVE_TICK:return marvel_product_late_save_tick(r->save,outer,dt);
 case MARVEL_PARIS_ACHIEVEMENT_TICK:
   /* AchievementManagerBase.Tick #12780 literal ret on actual global
      initialized source manager, distinct from Achievements menu. */
   if(!g->achievements||!g->achievements->ready||g->achievements->failed)return false;++r->achievement_ticks;return true;
 case MARVEL_PARIS_INPUT_TICK:return input(r,fixed);
 case MARVEL_PARIS_ACTION_TICK:
   if(r->last_input_fixed!=fixed||!marvel_source_input_registry_global_tick(&g->data->input))return false;++r->action_ticks;return true;
 case MARVEL_PARIS_CONTEXT_TICK:return marvel_product_native_outer_context_visit(r->outer,outer,fixed,dt);
 case MARVEL_PARIS_EPIC_TICK:
   /* EpicHelper.Tick #9142 exact null interface branch returns. */
   if(!r->core->debug_epic->epic_attempted||r->core->debug_epic->epic_available||r->core->debug_epic->epic_initialized)return false;++r->epic_ticks;return true;
 case MARVEL_PARIS_PLATFORM_TICK:return platform(r,fixed);
 case MARVEL_PARIS_PLAYER_TICK:return player_tick(r,outer,fixed,dt);
 case MARVEL_PARIS_IAP_TICK:return marvel_product_local_services_iap_tick(g->local,outer);
 case MARVEL_PARIS_NETWORK_TICK:return marvel_product_local_network_tick(g->local->network,outer,dt);
 case MARVEL_PARIS_GAMEINFO_TICK:
   /* Exact concrete Game.exe GameInfo.Tick #169 literal ret, actual
      same initialized source GameInfo singleton. */
   if(!g->source_singletons||!marvel_product_source_game_info_owns(g->source_singletons,g->source_singletons->game_info))return false;++r->gameinfo_ticks;return true;
 default:return false;}
}
static bool audio(void*u,uint64_t v,float dt,bool a,bool f){MarvelProductParisRuntimeOwner*r=u;return live(r)&&marvel_original_product_audio_app_root_outer_tick(r->occurrence->audio,v,dt,a,f);}
static bool debug(void*u,bool*out){MarvelProductParisRuntimeOwner*r=u;return live(r)&&out&&r->source->read_actual_debug_music_trace(r->source->ctx,out);}
static bool debug_button(void*u,unsigned i,unsigned j,bool*out){MarvelProductParisRuntimeOwner*r=u;return live(r)&&out&&r->source->read_actual_debug_button(r->source->ctx,i,j,out);}
static bool clear_debug(void*u){MarvelProductParisRuntimeOwner*r=u;return live(r)&&r->source->clear_actual_debug_music_trace(r->source->ctx);}
static bool should_exit(void*u,bool*out){MarvelProductParisRuntimeOwner*r=u;return live(r)&&out&&r->source->read_actual_should_exit(r->source->ctx,out);}
static bool uninit(void*u){MarvelProductParisRuntimeOwner*r=u;return live(r)&&r->source->uninit_actual_application(r->source->ctx);}
static bool exit_game(void*u){MarvelProductParisRuntimeOwner*r=u;return root(r)&&r->source->exit_actual_game(r->source->ctx);}
bool marvel_product_paris_runtime_prepare(MarvelProductParisRuntimeOwner*r,const MarvelProductParisRuntimeSourceOps*s,
 MarvelStage01ProductApplicationOwner*a,MarvelProductNativeOuterFrame*f,MarvelProductParisTick*p,MarvelProductNativeCoreServices*c,
 MarvelProductBootOccurrenceRoot*occ,MarvelProductLateSaveWorker*save)
{
 if(!r||r->prepared||!s||!s->ctx||!s->owns_actual_root||!s->read_actual_game_active||!s->read_actual_should_exit||
    !s->update_actual_players||!s->read_actual_button_flash||!s->read_actual_debug_music_trace||!s->read_actual_debug_button||
    !s->clear_actual_debug_music_trace||!s->uninit_actual_application||!s->exit_actual_game||!s->draw_actual_postboot||
    !a||!f||!p||!c||!occ||!save)return false;
 *r=(MarvelProductParisRuntimeOwner){.source=s,.app=a,.outer=f,.paris=p,.core=c,.occurrence=occ,.save=save,.prepared=true,
   .source_scan=c->input->source_scan};
 if(!root(r))return false;
 r->paris_ops=(MarvelProductParisTickOps){.ctx=r,.owns_outer_frame=actual_outer,.read_init_state=init_state,.start_init=start,.finish_init=finish,
   .read_source_frame_step=step,.read_game_active=active,.read_steam_overlay=steam_overlay,.set_input_game_active=input_game_active,
   .set_context_frame_changed=set_changed,.read_context_frame_changed=read_changed,.visit=visit,.audio_tick=audio,
   .read_music_debug_trace=debug,.read_button_just_pressed=debug_button,.clear_music_trace_logs=clear_debug,.read_should_exit=should_exit,
   .uninit=uninit,.exit_game=exit_game};
 r->outer_ops=(MarvelProductNativeOuterFrameOps){r,owns_root,draw_post};
 return marvel_product_paris_tick_prepare(p,&r->paris_ops);
}
bool marvel_product_paris_runtime_prepare_outer(MarvelProductParisRuntimeOwner*r)
{
 if(!live(r)||r->outer->prepared)return false;
 return marvel_product_native_outer_prepare(r->outer,&r->outer_ops,r->app,r->paris,r->app->source->actual_global_provider->render,r->app->source->actual_boot_workers);
}
bool marvel_product_paris_runtime_resume_startinit(MarvelProductParisRuntimeOwner*r)
{
 if(!live(r)||!r->outer->prepared||r->outer->outer_live||r->outer->fixed_live||r->paris->last_outer||
    !marvel_source_global_boot_start_prefix_owns(&r->app->boot->global))return false;
 return marvel_stage01_product_application_start_init(r->app);
}
bool marvel_product_paris_runtime_step(MarvelProductParisRuntimeOwner*r)
{
 if(!live(r)||!r->outer->prepared||(r->app->boot->global.start_prefix_complete&&!r->app->boot->global.start_returned))return false;
 return marvel_product_native_outer_step(r->outer);
}


bool marvel_product_paris_runtime_read_completed(MarvelProductParisRuntimeOwner*r,uint64_t context,uint64_t*out,uint32_t*checksum,uint32_t*pixels)
{
 if(!live(r)||!out||!checksum||!pixels||!context||!r->outer->prepared||r->outer->outer_live||r->outer->fixed_live||
    r->outer->thread!=SDL_ThreadID()||!r->outer->actual_draws)return false;
 MarvelProductBootRenderer*b=&r->outer->render->renderer;
 uint64_t worker=0;
 if(!marvel_product_boot_renderer_source_worker(b,&worker)||worker||!b->mutex||SDL_LockMutex(b->mutex))return false;
 bool current_source=true;
 if(r->app->handed_off){
    MarvelProductPostbootRegistrySnapshot x={0};
    current_source=marvel_product_boot_renderer_read_postboot(b,&x)&&!x.source.worker&&x.loaded&&
       x.source.actual_source_object&&x.source.context==context&&b->completed_rendered_current;
 }
 bool ok=false,open=true;const C3D_RenderTarget*current=NULL,*completed=NULL;const uint32_t*p=NULL;
 unsigned w=0,h=0;
 if(current_source&&!b->failed&&!b->worker_live&&!b->outer_live&&!b->outer_lock&&!b->in_frame&&
    b->completed_frame&&b->completed_context==context&&b->outer_visit==r->outer->outer&&
    tmnxRenderOriginalFrameState(&open,&current,&completed)&&!open&&!current){
    /* The actual original custom pass bypasses the ordinary logical
       display target. Authenticate the exact latest native completed
       output and its true physical viewport, without a synthetic
       logical copy or an invented 480x270 receipt. */
    bool read=false;
    if(b->original_custom_pass){
      unsigned dw=0,dh=0,vw=0,vh=0;
      read=b->custom_output&&b->custom_output!=b->display&&b->custom_output!=b->post&&
        completed==b->custom_output&&tmnxOriginalScanoutGeometry(480,270,&dw,&dh,&vw,&vh)&&
        dw==b->device_width&&dh==b->device_height&&vw==b->viewport_width&&vh==b->viewport_height&&
        vw&&vh&&tmnxRenderCompletedOriginalCustomPixels(b->custom_output,&p,&w,&h)&&w==vw&&h==vh;
    }else{
      read=b->display&&completed==b->display&&tmnxRenderCompletedOriginalTargetPixels(b->display,&p,&w,&h)&&w==480&&h==270;
    }
    if(read&&p&&w&&h&&w<=UINT32_MAX/h&&b->completed_pixels==w*h){
      uint32_t hash=2166136261u;for(size_t i=0;i<(size_t)w*h;++i)
         for(unsigned j=0;j<4;++j){hash^=(p[i]>>(8*j))&255u;hash*=16777619u;}
      if(hash==b->completed_checksum){*out=b->completed_frame;*checksum=hash;*pixels=b->completed_pixels;ok=true;}
    }
 }
 return SDL_UnlockMutex(b->mutex)==0&&ok;
}

bool marvel_product_paris_runtime_keyboard_flash(void*u,const MarvelSourcePlayerManager*list,unsigned i,unsigned j,bool key,bool*out)
{
 MarvelProductParisRuntimeOwner*r=u;
 if(!out||!live(r)||!list||list!=&r->app->globals->data->players||i>=list->count||
    !marvel_product_paris_tick_owns_source_visit(r->paris,MARVEL_PARIS_RENDERER_TICK,r->outer->outer,0,r->paris->source_dt)||
    j>=(key?256u:28u))return false;
 const MarvelSourcePlayer*p=list->rows+i;const MarvelSourceControllerOwner*c=r->app->globals->data->input.controller;
 unsigned slots=0;bool xid=false;
 if(!p->live||!p->local||!p->controller||!c||!c->live||c->failed||!c->logical_keyboard||c->id!=p->controller||
    !c->ops||!c->ops->owns_keyboard_without_backend||!c->ops->owns_keyboard_without_backend(c->ops->ctx)||
    !tmnxOriginalPadTopology(&slots,&xid)||slots!=4||!xid||
    !marvel_product_input_ctor_owns(r->core->input,MARVEL_CTOR_INPUT_INIT,r->core->input->input_manager))return false;
 /* Source #16043 ControllerType6 returns false for button;
    #16044 actual native keyboard IsKeyJustPressed(...,true) cannot
    report a key from this proven XID-only source backend. */
 *out=false;return true;
}

/* Original Renderer DetectButtonFlash/DetectKeyFlash #16043/16044:
 * physical controller uses original InputManager.IsButtonJustPressed
 * #12029/#12031 previous/current retained GamePadState. This outer
 * Renderer.Tick precedes the new fixed input poll. No extra scan. */
bool marvel_product_paris_runtime_physical_flash(void*u,const MarvelSourcePlayerManager*list,unsigned i,unsigned j,bool key,bool*out)
{
 MarvelProductParisRuntimeOwner*r=u;
 if(!out||!live(r)||!list||list!=&r->app->globals->data->players||i>=list->count||
    !marvel_product_paris_tick_owns_source_visit(r->paris,MARVEL_PARIS_RENDERER_TICK,r->outer->outer,0,r->paris->source_dt)||
    j>=(key?256u:28u))return false;
 const MarvelSourcePlayer*p=list->rows+i;const MarvelSourceControllerOwner*c=r->app->globals->data->input.controller;
 if(!p->live||!p->local||!c||!c->live||c->failed||c->logical_keyboard||c->id!=p->controller||
    c->native_seat>=4||!c->attachment_generation||!r->last_input_fixed||!r->source_scan)return false;
 const TmnxOriginalPadSample*a=r->pads+c->native_seat;
 if(a->scan_epoch!=r->source_scan||a->attachment_generation!=c->attachment_generation)return false;
 if(key||j>=25||!a->attached){*out=false;return true;} /* source default button enum maps None */
 static const unsigned map[25]={0,1,2,3,4,5,6,7,15,16,8,9,10,17,18,19,20,21,22,23,24,11,12,13,14};
 MarvelXboxMenuVisit v={.visit=r->last_input_fixed,.controller=c->id,.source_context=c->context,
   .attachment_generation=c->attachment_generation,.native_seat=c->native_seat};
 uint32_t now=0,prior=0;
 if(!marvel_stage01_xbox_fna_virtual_buttons(NULL,&v,&a->current,a->attached,&now)||
    !marvel_stage01_xbox_fna_virtual_buttons(NULL,&v,&a->previous,a->previous_attached,&prior)||
    ((now|prior)&~0x01ff8000u)||((a->current.buttons|a->previous.buttons)&~0x7fffu))return false;
 uint32_t m=1u<<map[j];*out=((a->current.buttons|now)&m)&&
    (!a->previous_attached||!((a->previous.buttons|prior)&m));return true;
}

bool marvel_product_paris_runtime_update_empty(void*u,MarvelSourcePlayerManager*p,uint64_t outer,uint64_t fixed,float dt)
{
 MarvelProductParisRuntimeOwner*r=u;bool connected=true;
 if(!live(r)||!p||p!=&r->app->globals->data->players||p->failed||p->class_empty_only||!p->source_player_lock||
    !marvel_product_paris_tick_owns_source_visit(r->paris,MARVEL_PARIS_PLAYER_TICK,outer,fixed,dt)||
    !marvel_product_local_network_connected(r->app->globals->local->network,&connected)||connected||
    SDL_LockMutex(p->source_player_lock))return false;
 /* Original #10337 enters actual _playermutex, reverse loop starts
    Count-1. Genuine count0 visits no PlayerInfo or Controller. Original
    disconnected network tail and remote/need-sync flags remain absent. */
 bool empty=!p->count;
 return SDL_UnlockMutex(p->source_player_lock)==0&&empty;
}
