#include "marvel_product_context_state.h"
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_stage01_product_global_services.h"
#include "animdata.h"
#include "marvel_ny_native_context_owner.h"
static bool live(const MarvelProductContextState*s){return s&&s->ready&&!SDL_AtomicGet((SDL_atomic_t*)&s->failed)&&s->mutex&&s->boot&&s->globals&&s->manager&&s->generation;}
static bool source_loading(const MarvelProductContextState*s){return s->just_done||s->worker_alive||(s->loading_state!=5&&s->loading_state!=3);}
static bool begin(MarvelProductContextState*s){return live(s)&&!SDL_LockMutex(s->mutex);}
static bool end(MarvelProductContextState*s,bool ok){
 if(!ok)SDL_AtomicSet(&s->failed,1);
 /* Source native Animator audio gate must see same original Loading value,
  * including loader's registry-before-Init overlap. High native product
  * atomic global opt-in avoids cross-thread unsynchronized reads. */
 if(ok)gContextLoading=source_loading(s);
 return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_prepare(MarvelProductContextState*s,const MarvelStage01NativeBootRuntime*b,const MarvelProductGlobalServices*g,uint64_t manager,uint64_t gen,void*ctx,bool(*write)(void*,bool)){
 if(!s||s->ready||SDL_AtomicGet(&s->failed)||!b||!g||!g->prepared||g->generation!=gen||!manager||!gen||!write||b->manager.prepared||b->manager.current||b->manager.loading_state!=5||b->registry.current)return false;
 SDL_mutex*m=SDL_CreateMutex();if(!m)return false;
 *s=(MarvelProductContextState){.boot=b,.globals=g,.manager=manager,.generation=gen,.source=ctx,.owns_actual_use_global_write=write,.loading_state=5,.mutex=m,.ready=true};
 SDL_AtomicSet(&s->use_global_content,0);gContextLoading=false;return true;
}
bool marvel_product_context_state_owns_boot(const MarvelProductContextState*s,const MarvelStage01NativeBootRuntime*b,const MarvelProductGlobalServices*g){
 if(!live(s)||s->boot!=b||s->globals!=g||g->generation!=s->generation)return false;
 MarvelProductContextSnapshot out;return marvel_product_context_state_read(s,&out)&&out.manager==s->manager&&out.generation==g->generation;
}
bool marvel_product_context_state_read(const MarvelProductContextState*cs,MarvelProductContextSnapshot*out){
 MarvelProductContextState*s=(MarvelProductContextState*)cs;if(!out||!begin(s))return false;
 const bool loading=source_loading(s);
 /* Direct snapshot cannot lie about source native Animator gate. */
 bool ok=s->handed_off||gContextLoading==loading;
 if(ok)*out=(MarvelProductContextSnapshot){.context=s->context,.ticket=s->ticket,.worker=s->worker,.manager=s->manager,.generation=s->generation,.kind=s->kind,.loading_state=s->loading_state,.loading=loading,.use_global_content=SDL_AtomicGet(&s->use_global_content)!=0,.worker_alive=s->worker_alive,.just_done=s->just_done,.handed_off=s->handed_off,.actual_source_object=s->actual_source_object,.postboot_kind=s->postboot_kind,.postboot_type=s->postboot_type,.postboot_bound=s->postboot_bound,.postboot_should_render_loading=s->postboot_should_render_loading,.exiting=s->exiting};
 return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_mark_exiting(MarvelProductContextState*s,uint64_t context,uint64_t ticket,const void*object)
{
 if(!s||!context||!ticket||!object||!begin(s))return false;
 /* The actual Exit visit is the retained normal MainMenu, no concurrent
    source load or pending switch. Source exit flag is not LoadingState. */
 bool ok=!s->exiting&&s->context==context&&s->ticket==ticket&&s->actual_source_object==object&&
    !s->worker&&!s->worker_alive&&!s->pending_ticket&&!s->just_done&&s->loading_state==5&&
    s->kind==MARVEL_BOOT_MAIN&&(!s->handed_off||(s->postboot_bound&&s->postboot_kind==MARVEL_NY_NATIVE_MAIN_MENU));
 if(ok)s->exiting=true;
 return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_use_global(MarvelProductContextState*s,bool value){
 if(!live(s)||!s->owns_actual_use_global_write(s->source,value)||!begin(s))return false;
 /* Original source volatile shared field, independent of thread. */
 SDL_AtomicSet(&s->use_global_content,value?1:0);return SDL_UnlockMutex(s->mutex)==0;
}
bool marvel_product_context_state_initialize_loading(MarvelProductContextState*s,const MarvelProductGlobalServices*g,uint64_t manager)
{
 if(!s||!g||s->globals!=g||s->manager!=manager||!manager||
    !marvel_product_global_services_step_current(g,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)||!g->context_targets||
    !g->context_audio_class||!begin(s))return false;
 /* Exact original ContextManager.Init #20061 0xc2..c4 writes zero
    after actual context projection and before SavingHUD/Popup Init. */
 MarvelStage01NativeBootRuntime*b=(MarvelStage01NativeBootRuntime*)s->boot;
 bool ok=!s->context_initialized&&!s->handed_off&&s->loading_state==5&&!s->context&&!s->pending_ticket&&!s->worker&&
    b&&!b->manager.prepared&&b->manager.loading_state==5&&!b->registry.current;
 if(ok){s->context_initialized=true;s->loading_state=0;b->manager.loading_state=0;}
 return end(s,ok);
}
/* Called only under actual shared source ContextState mutex. Source
 * #20093 checks Loading AND nonempty _nextContext before deferring;
 * #20079 0x2e4..0x2ea clears that previous source context request.
 * Original state4 can still Tick the registered Video (see #20065).
 * Admit the reached Video StateDone->Main source request before reveal
 * completion, not any arbitrary switch during another active load. */
static bool owns_video_done_reveal_request(const MarvelProductContextState*s,uint64_t ticket,uint64_t prior,MarvelSourceBootKind target){
 const MarvelStage01NativeBootRuntime*b=s->boot;
 const MarvelBootContextManager*m=&b->manager;
 const MarvelStage01NativeBootSession*v=&b->session;
 const MarvelStage01NativeBootRegistry*r=&b->registry;
 const MarvelStage01NativeBootContextInfo*c=r->current;
 const MarvelBootContextRequest*q=&m->next;
 return s->loading_state==4&&s->kind==MARVEL_BOOT_VIDEO&&target==MARVEL_BOOT_MAIN&&
    !s->pending_ticket&&!s->source_context&&!s->worker&&!s->worker_alive&&!s->just_done&&
    prior&&s->context==prior&&s->ticket&&ticket&&ticket!=s->ticket&&
    b->prepared&&b->source_context_state==s&&!b->handed_off&&
    m->prepared&&!m->failed&&m->ticking&&m->last_visit&&m->ops&&m->ops->source_context_state==s&&
    m->current==prior&&m->current_kind==MARVEL_BOOT_VIDEO&&m->entered_ticket==s->ticket&&
    m->loading_state==0&&m->request_pending&&!m->worker&&q->ticket==ticket&&q->source_context==prior&&
    q->from==MARVEL_BOOT_VIDEO&&q->target==MARVEL_BOOT_MAIN&&!q->initial&&q->duration==0&&q->fade_music&&
    m->fields&&q->type.data==m->fields->main_menu.data&&q->type.size==m->fields->main_menu.size&&q->type.data&&q->type.size&&
    !q->rgba[0]&&!q->rgba[1]&&!q->rgba[2]&&q->rgba[3]==255&&
    r->prepared&&!r->failed&&r->manager==m&&r->session==v&&r->count==2&&c==r->records+1&&
    c->registered&&c->loaded&&!c->retired&&c->kind==MARVEL_BOOT_VIDEO&&c->id==prior&&c->ticket==s->ticket&&
    c->base_init==1&&c->base_reset==1&&!c->base_uninit&&c->source_load==1&&c->regain_focus==1&&
    c->actual_source_object==&v->opening&&s->actual_source_object==c->actual_source_object&&
    v->prepared&&!v->failed&&!v->video_retired&&v->kind==MARVEL_BOOT_VIDEO&&v->context==prior&&v->video_context==prior&&
    v->last_visit==m->last_visit&&v->opening.live&&!v->opening.failed&&!v->opening.transition_requested&&
    v->opening.context==prior&&v->opening.phase==MARVEL_VIDEO_DONE&&
    v->video.prepared&&!v->video.failed&&v->video.context==prior&&v->video.stopped&&!v->video.playing&&
    v->video.source_stop_visits&&v->video.audio.stopped&&!v->video.audio.claimed;
}
bool marvel_product_context_state_request(MarvelProductContextState*s,uint64_t ticket,uint64_t prior,MarvelSourceBootKind target){
 if(!begin(s))return false;
 bool ready=prior?(s->loading_state==5||owns_video_done_reveal_request(s,ticket,prior,target)):s->loading_state==0;
 bool ok=!s->handed_off&&s->context_initialized&&ready&&!s->pending_ticket&&!s->worker&&!s->just_done&&ticket&&prior==s->context&&target<=MARVEL_BOOT_MAIN&&
  (prior?(target==(MarvelSourceBootKind)(s->kind+1)):target==MARVEL_BOOT_LOGO);
 if(ok){s->pending_ticket=ticket;s->source_context=prior;s->pending_kind=target;s->loading_state=0;}
 return end(s,ok);
}
bool marvel_product_context_state_worker_begin(MarvelProductContextState*s,uint64_t worker,uint64_t ticket){
 if(!begin(s))return false;bool ok=!s->handed_off&&worker&&ticket&&ticket==s->pending_ticket&&!s->worker&&!s->worker_alive&&s->loading_state==0;
 if(ok){s->worker=worker;s->worker_alive=true;}return end(s,ok);
}
bool marvel_product_context_state_worker_end(MarvelProductContextState*s,uint64_t worker){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->worker_alive&&worker&&worker==s->worker&&s->loading_state==0;
 if(ok)s->worker_alive=false;return end(s,ok);
}
bool marvel_product_context_state_register(MarvelProductContextState*s,uint64_t id,uint64_t ticket,uint64_t worker,MarvelSourceBootKind kind,const void*obj){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->worker_alive&&s->loading_state==0&&worker&&worker==s->worker&&ticket&&ticket==s->pending_ticket&&kind==s->pending_kind&&id&&obj&&!s->context&&!s->actual_source_object;
 if(ok){s->context=id;s->ticket=ticket;s->kind=kind;s->actual_source_object=obj;}
 return end(s,ok);
}
bool marvel_product_context_state_retire(MarvelProductContextState*s,uint64_t id){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->worker_alive&&s->loading_state==0&&s->pending_ticket&&id&&id==s->context&&id==s->source_context&&s->actual_source_object;
 if(ok){s->context=0;s->ticket=0;s->actual_source_object=NULL;}
 return end(s,ok);
}
bool marvel_product_context_state_done(MarvelProductContextState*s,uint64_t worker,uint64_t ticket,uint64_t id){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->loading_state==0&&!s->worker_alive&&worker&&worker==s->worker&&ticket&&ticket==s->pending_ticket&&id&&id==s->context&&ticket==s->ticket&&s->actual_source_object;
 if(ok){s->worker=0;s->pending_ticket=0;s->source_context=0;s->just_done=true;s->loading_state=4;}
 return end(s,ok);
}
bool marvel_product_context_state_clear_done(MarvelProductContextState*s){
 if(!begin(s))return false;bool ok=!s->handed_off&&s->just_done&&s->loading_state==4;
 if(ok)s->just_done=false;return end(s,ok);
}
bool marvel_product_context_state_faded(MarvelProductContextState*s){
 if(!begin(s))return false;bool ok=!s->handed_off&&!s->just_done&&s->loading_state==4&&!s->worker&&!s->pending_ticket&&s->context;
 if(ok)s->loading_state=5;return end(s,ok);
}
bool marvel_product_context_state_handoff(MarvelProductContextState*s,uint64_t id,uint64_t ticket){
 if(!begin(s))return false;bool ok=!s->handed_off&&!source_loading(s)&&s->loading_state==5&&s->context==id&&id&&s->ticket==ticket&&ticket&&s->kind==MARVEL_BOOT_MAIN&&!s->worker&&!s->pending_ticket;
 if(ok){
    /* Main remains the same registered source object; no new identity. */
    const MarvelStage01NativeBootContextInfo*c=s->boot->registry.current;
    ok=c&&c->id==id&&c->ticket==ticket&&c->kind==MARVEL_BOOT_MAIN&&c->actual_source_object==s->actual_source_object&&c->type.data&&c->type.size;
    if(ok){s->handed_off=true;s->postboot_bound=true;s->postboot_kind=MARVEL_NY_NATIVE_MAIN_MENU;s->postboot_type=c->type;s->postboot_should_render_loading=s->boot->manager.should_render_loading;}
 }return end(s,ok);
}

bool marvel_product_context_state_owns_loader_wait(const MarvelProductContextState*cs,const MarvelStage01NativeBootRuntime*b,
    uint64_t worker,uint64_t ticket,uint64_t prior,MarvelSourceBootKind target)
{
    MarvelProductContextState*s=(MarvelProductContextState*)cs;
    if(!worker||!ticket||target>MARVEL_BOOT_MAIN||!begin(s))return false;
    /* Source LoadContext has entered its real worker, but has not yet
       killed old current context / created any new source ContextInfo. */
    bool ok=s->boot==b&&!s->handed_off&&s->context_initialized&&s->worker_alive&&
       s->worker==worker&&s->pending_ticket==ticket&&s->pending_kind==target&&
       s->source_context==prior&&s->context==prior&&s->loading_state==0&&!s->just_done&&
       source_loading(s)&&gContextLoading&&
       (prior?(s->ticket&&s->actual_source_object&&target==(MarvelSourceBootKind)(s->kind+1)):
          (!s->ticket&&!s->actual_source_object&&target==MARVEL_BOOT_LOGO));
    return SDL_UnlockMutex(s->mutex)==0&&ok;
}

static bool postboot(const MarvelProductContextState*s)
{return s->handed_off&&s->postboot_bound&&s->context_initialized;}
static bool valid_next(unsigned old,unsigned target)
{
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    /* The genuine Main->Prologue Cutscene Context request is distinct
       from Main->Mission and the Stage01 CharacterSelect illustration.
       Actual End may request distinct Prologue Stage, never Stage01. */
    if((old==MARVEL_NY_NATIVE_MAIN_MENU&&target==MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE)||
       (old==MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE&&target==MARVEL_NY_NATIVE_PROLOGUE_STAGE))return true;
#endif
    return (old==MARVEL_NY_NATIVE_MAIN_MENU&&target==MARVEL_NY_NATIVE_MISSION_SELECT)||
       (old==MARVEL_NY_NATIVE_MISSION_SELECT&&target==MARVEL_NY_NATIVE_CHARACTER_SELECT)||
       (old==MARVEL_NY_NATIVE_CHARACTER_SELECT&&target==MARVEL_NY_NATIVE_ILLUSTRATION)||
       (old==MARVEL_NY_NATIVE_ILLUSTRATION&&target==MARVEL_NY_NATIVE_STAGE);
}
bool marvel_product_context_state_postboot_request(MarvelProductContextState*s,uint64_t old,unsigned old_kind,unsigned target,uint64_t ticket)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&s->context==old&&old&&s->postboot_kind==old_kind&&s->actual_source_object&&
       s->postboot_type.data&&s->postboot_type.size&&valid_next(old_kind,target)&&
       !s->pending_ticket&&!s->worker&&!s->worker_alive&&!s->just_done&&
       (s->loading_state==5
        /* #20093 Loading with empty _nextContext admits actual source
           current MissionSelect during fade-in. No worker/pending above. */
        ||(s->loading_state==4&&old_kind==MARVEL_NY_NATIVE_MISSION_SELECT&&target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&!s->postboot_should_render_loading)
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
        /* #20093 permits Loading with no pending _nextContext. Only
           actual current Prologue End route; preserve other source gates. */
        ||(s->loading_state==4&&old_kind==MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE&&target==MARVEL_NY_NATIVE_PROLOGUE_STAGE)
#endif
       )&&ticket;
    if(ok){s->pending_ticket=ticket;s->source_context=old;s->postboot_pending_kind=target;s->loading_state=0;}
    return end(s,ok);
}
bool marvel_product_context_state_postboot_worker_begin(MarvelProductContextState*s,uint64_t worker,uint64_t ticket)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&worker&&ticket&&s->pending_ticket==ticket&&!s->worker&&!s->worker_alive&&s->loading_state==0&&!s->postboot_should_render_loading;
    /* Original #20091 stores true immediately before actual loader creation. */
    if(ok){s->postboot_should_render_loading=true;s->worker=worker;s->worker_alive=true;}
    return end(s,ok);
}
bool marvel_product_context_state_postboot_owns_loader(const MarvelProductContextState*cs,uint64_t old,unsigned old_kind,unsigned target,uint64_t ticket,uint64_t worker)
{
    MarvelProductContextState*s=(MarvelProductContextState*)cs;if(!begin(s))return false;
    bool current_valid=(s->context==old&&s->postboot_kind==old_kind&&s->postboot_type.data&&s->postboot_type.size)||
       (!s->context&&!s->ticket&&!s->actual_source_object&&!s->postboot_type.data&&!s->postboot_type.size)||
       (s->context&&s->context!=old&&s->ticket==ticket&&s->postboot_kind==target&&((s->postboot_type.data&&s->postboot_type.size)||(!s->postboot_type.data&&!s->postboot_type.size&&!s->actual_source_object)));
    bool ok=postboot(s)&&worker&&old&&ticket&&s->worker==worker&&s->worker_alive&&s->pending_ticket==ticket&&
       s->source_context==old&&s->postboot_pending_kind==target&&valid_next(old_kind,target)&&s->loading_state==0&&
       source_loading(s)&&gContextLoading&&current_valid;
    return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_owns_first_mission_fade(const MarvelProductContextState*cs,uint64_t old,uint64_t old_ticket,uint64_t ticket,const void*actual_main)
{
    MarvelProductContextState*s=(MarvelProductContextState*)cs;
    if(!begin(s))return false;
    bool ok=postboot(s)&&old&&old_ticket&&ticket&&actual_main&&
       s->source_context==old&&s->context==old&&s->ticket==old_ticket&&s->actual_source_object==actual_main&&
       s->postboot_kind==MARVEL_NY_NATIVE_MAIN_MENU&&s->pending_ticket==ticket&&s->postboot_pending_kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
       !s->worker&&!s->worker_alive&&s->loading_state==0&&!s->just_done&&!s->postboot_should_render_loading&&!s->exiting&&
       source_loading(s)&&gContextLoading;
    return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_owns_first_mission_worker(const MarvelProductContextState*cs,uint64_t old,uint64_t ticket,uint64_t worker)
{
    MarvelProductContextState*s=(MarvelProductContextState*)cs;
    if(!begin(s))return false;
    /* Source #20065 _loadingThread is retained until real observation,
       including stopped-before-DoneLoading. Neither worker_alive nor
       actual current ContextInfo existence is required for PlayerTick. */
    bool ok=postboot(s)&&old&&ticket&&worker&&s->source_context==old&&s->pending_ticket==ticket&&
       s->worker==worker&&s->postboot_pending_kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
       s->loading_state==0&&!s->just_done&&s->postboot_should_render_loading&&source_loading(s)&&gContextLoading;
    return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_owns_mission_character_fade(const MarvelProductContextState*cs,uint64_t old,uint64_t old_ticket,uint64_t ticket,const void*actual_mission)
{
    MarvelProductContextState*s=(MarvelProductContextState*)cs;
    if(!begin(s))return false;
    bool ok=postboot(s)&&old&&old_ticket&&ticket&&actual_mission&&
       s->source_context==old&&s->context==old&&s->ticket==old_ticket&&s->actual_source_object==actual_mission&&
       s->postboot_kind==MARVEL_NY_NATIVE_MISSION_SELECT&&s->pending_ticket==ticket&&s->postboot_pending_kind==MARVEL_NY_NATIVE_CHARACTER_SELECT&&
       !s->worker&&!s->worker_alive&&s->loading_state==0&&!s->just_done&&!s->postboot_should_render_loading&&!s->exiting&&
       source_loading(s)&&gContextLoading;
    return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_owns_mission_character_worker(const MarvelProductContextState*cs,uint64_t old,uint64_t ticket,uint64_t worker)
{
    MarvelProductContextState*s=(MarvelProductContextState*)cs;
    if(!begin(s))return false;
    bool ok=postboot(s)&&old&&ticket&&worker&&s->source_context==old&&s->pending_ticket==ticket&&
       s->worker==worker&&s->postboot_pending_kind==MARVEL_NY_NATIVE_CHARACTER_SELECT&&
       s->loading_state==0&&!s->just_done&&s->postboot_should_render_loading&&source_loading(s)&&gContextLoading;
    return SDL_UnlockMutex(s->mutex)==0&&ok;
}
bool marvel_product_context_state_postboot_retire(MarvelProductContextState*s,uint64_t old)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&old&&old==s->context&&old==s->source_context&&s->pending_ticket&&s->worker&&s->worker_alive&&
       !s->actual_source_object&&s->loading_state==0;
    if(ok){s->context=0;s->ticket=0;s->postboot_type=(MarvelCookedBytes){0};}
    return end(s,ok);
}
bool marvel_product_context_state_postboot_add_info(MarvelProductContextState*s,uint64_t id,uint64_t ticket,uint64_t worker,unsigned kind)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&id&&id!=s->source_context&&ticket&&worker&&worker==s->worker&&s->worker_alive&&
       ticket==s->pending_ticket&&kind==s->postboot_pending_kind&&s->loading_state==0&&
       !s->context&&!s->ticket&&!s->actual_source_object&&!s->postboot_type.data&&!s->postboot_type.size;
    if(ok){s->context=id;s->ticket=ticket;s->postboot_kind=kind;}
    return end(s,ok);
}
bool marvel_product_context_state_postboot_set_path(MarvelProductContextState*s,uint64_t id,uint64_t worker,MarvelCookedBytes path)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&id&&s->context==id&&id!=s->source_context&&worker&&s->worker==worker&&s->worker_alive&&
       s->ticket&&s->ticket==s->pending_ticket&&s->postboot_kind==s->postboot_pending_kind&&!s->actual_source_object&&
       !s->postboot_type.data&&!s->postboot_type.size&&path.data&&path.size&&s->loading_state==0;
    if(ok)s->postboot_type=path;return end(s,ok);
}
bool marvel_product_context_state_postboot_set_object(MarvelProductContextState*s,uint64_t id,uint64_t worker,const void*obj)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&id&&s->context==id&&id!=s->source_context&&worker&&s->worker==worker&&s->worker_alive&&
       s->ticket&&s->ticket==s->pending_ticket&&s->postboot_type.data&&s->postboot_type.size&&obj&&
       s->postboot_kind==s->postboot_pending_kind&&!s->actual_source_object&&s->loading_state==0;
    if(ok)s->actual_source_object=obj;
    return end(s,ok);
}
bool marvel_product_context_state_postboot_clear_object(MarvelProductContextState*s,uint64_t id,uint64_t worker,const void*obj)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&id&&s->context==id&&id==s->source_context&&worker&&s->worker==worker&&s->worker_alive&&
       s->pending_ticket&&obj&&s->actual_source_object==obj&&s->loading_state==0;
    if(ok)s->actual_source_object=NULL;
    return end(s,ok);
}
bool marvel_product_context_state_postboot_worker_end(MarvelProductContextState*s,uint64_t worker)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&worker&&worker==s->worker&&s->worker_alive&&s->pending_ticket&&s->context&&
       s->ticket==s->pending_ticket&&s->actual_source_object&&s->loading_state==0;
    if(ok)s->worker_alive=false;return end(s,ok);
}
bool marvel_product_context_state_postboot_done(MarvelProductContextState*s,uint64_t worker,uint64_t ticket,uint64_t id)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&s->loading_state==0&&!s->worker_alive&&worker&&worker==s->worker&&ticket&&ticket==s->pending_ticket&&
       id&&id==s->context&&ticket==s->ticket&&s->actual_source_object&&s->postboot_kind==s->postboot_pending_kind;
    if(ok){s->worker=0;s->pending_ticket=0;s->source_context=0;s->just_done=true;s->loading_state=4;}
    return end(s,ok);
}
/* Reached original #20063 no-delayed/no-loading-controller branch,
   after virtual FadeIn and actual loading-animation hide, before Message14. */
bool marvel_product_context_state_postboot_clear_render_loading(MarvelProductContextState*s,uint64_t id,uint64_t ticket)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&id&&ticket&&s->context==id&&s->ticket==ticket&&s->actual_source_object&&
       s->loading_state==4&&s->just_done&&!s->worker&&!s->worker_alive&&!s->pending_ticket&&s->postboot_should_render_loading;
    if(ok)s->postboot_should_render_loading=false;
    return end(s,ok);
}
bool marvel_product_context_state_postboot_clear_done(MarvelProductContextState*s)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&s->just_done&&s->loading_state==4;
    if(ok)s->just_done=false;return end(s,ok);
}
bool marvel_product_context_state_postboot_faded(MarvelProductContextState*s)
{
    if(!begin(s))return false;
    bool ok=postboot(s)&&!s->just_done&&s->loading_state==4&&!s->worker&&!s->pending_ticket&&s->context;
    if(ok)s->loading_state=5;return end(s,ok);
}
bool marvel_product_context_state_postboot_read_async(void*u,MarvelNYNativeAsyncState*out)
{
    MarvelProductContextState*s=u;if(!out||!begin(s))return false;
    bool ok=postboot(s)&&gContextLoading==source_loading(s);
    if(ok)*out=(MarvelNYNativeAsyncState){.worker=s->worker,.ticket=s->pending_ticket,.loading_state=s->loading_state,.worker_alive=s->worker_alive,.just_done=s->just_done,.should_render_loading=s->postboot_should_render_loading};
    return SDL_UnlockMutex(s->mutex)==0&&ok;
}
