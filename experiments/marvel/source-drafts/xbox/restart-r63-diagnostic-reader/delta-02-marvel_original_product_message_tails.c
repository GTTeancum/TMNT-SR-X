#include "marvel_product_context_state.h"
#include "marvel_original_product_message_tails.h"
static bool live(const MarvelOriginalProductMessageTails*t)
{return t&&t->prepared&&!t->failed&&t->app&&t->app->prepared&&!t->app->failed&&t->globals&&t->globals==t->app->globals&&
 t->generation==t->globals->generation&&t->boot==t->app->boot&&t->process&&t->process->prepared&&!t->process->failed&&t->process->globals==t->globals&&t->process->boot==t->boot&&t->ops&&t->ops->owns_actual_application(t->ops->ctx,t->globals,t->generation);}
static bool known(const MarvelOriginalGlobalMessage*q){return q&&(q->id==0||q->id==3||q->id==5||q->id==9||q->id==14||q->id==25||q->id==29
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 ||((q->id==15||q->id==16)&&q->origin==MARVEL_SOURCE_MSG_ROOM_CINEMATIC)
#endif
 );}
bool marvel_original_product_message_tails_prepare(MarvelOriginalProductMessageTails*t,MarvelStage01ProductApplicationOwner*a,MarvelProductProcessCtor*p,MarvelProductBootRenderRegistration*r,MarvelProductSourceSingletons*s,const MarvelOriginalProductMessageTailOps*o)
{
 if(!t||t->prepared||!a||!a->prepared||!a->globals||!a->globals->prepared||a->globals->constructed||!a->boot||!p||!p->prepared||p->globals!=a->globals||p->boot!=a->boot||!r||!s||!o||
    !o->owns_actual_application||!o->process_current_language||!o->process_multidash_language)return false;
 *t=(MarvelOriginalProductMessageTails){.globals=a->globals,.app=a,.boot=a->boot,.render=r,.process=p,.singletons=s,.ops=o,.generation=a->generation,.prepared=true};
 return live(t);
}
static bool same_context(const MarvelOriginalProductMessageTails*t,uint64_t id)
{
 uint64_t actual=0;bool load=false,save=false;
 return live(t)&&id&&marvel_product_process_context_read(t->process,&actual,&load,&save)&&actual==id&&load&&save;
}
bool marvel_original_product_message_tails_bind_context_ctor(MarvelOriginalProductMessageTails*t,uint64_t id)
{
 if(!live(t)||!id||t->context_identity||!marvel_product_global_services_ctor_current(t->globals,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT)||
    !same_context(t,id)||t->boot->prepared||t->boot->registry.current||
    t->boot->manager.current||t->boot->manager.loading_state!=5||t->boot->manager.worker||t->boot->manager.request_pending)return false;
 t->context_identity=id;return true;
}
static bool boot_current(MarvelOriginalProductMessageTails*t,bool*present)
{
 MarvelStage01NativeBootRuntime*b=t->boot;
 const MarvelStage01NativeBootContextInfo*c=b->registry.current;
 *present=false;
 if(!c)return !b->manager.current||b->manager.request_pending;
 if(!c->registered||c->retired||!marvel_stage01_native_boot_registry_owns_registered(&b->registry,c->kind,c->id,c->ticket)||
    (c->kind!=MARVEL_BOOT_LOGO&&c->kind!=MARVEL_BOOT_VIDEO&&c->kind!=MARVEL_BOOT_MAIN))return false;
 if(c->loaded){
   if(c->id!=b->manager.current||b->manager.current_kind!=c->kind||!marvel_stage01_native_boot_registry_owns_loaded(&b->registry,c->kind,c->id,c->ticket))return false;
 }else{
   /* Original source Main.Reset title music sees current new ContextInfo
    * on actual Context Loader before DoneLoading commits public scheduler. */
   if(c->kind!=MARVEL_BOOT_MAIN||c->base_init!=1||c->base_reset!=1||c->source_load||c->regain_focus||
      !b->manager.request_pending||b->manager.worker!=c->worker||b->manager.next.target!=c->kind||b->manager.next.ticket!=c->ticket||
      !marvel_stage01_native_boot_load_on_worker(&b->worker,c->worker,&b->manager.next))return false;
 }
 *present=true;return true;
}
bool marvel_original_product_message_context_tail(void*u,const MarvelOriginalGlobalMessage*q,bool*present)
{
 MarvelOriginalProductMessageTails*t=u;bool current=false;MarvelNYNativeCurrentContext source_context={0};
 if(!live(t)||!known(q)||!present||!t->context_identity||
    !same_context(t,t->context_identity))return false;
 *present=true;++t->context_calls;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(q->origin==MARVEL_SOURCE_MSG_ROOM_CINEMATIC){
    const MarvelOriginalProductMessageSystem*m=t->app->source->actual_message_system;
    MarvelNYNativeContextOwner*x=t->app->contexts;MarvelNYNativeCurrentContext c={0};
    if(!marvel_original_product_messages_owns_room_cinematic(m,q)||!t->globals->constructed||!t->app->handed_off||!x||!x->live||
       !x->ops||!x->ops->read_active||!x->ops->read_active(x->ops->ctx,&c)||c.kind!=MARVEL_NY_NATIVE_PROLOGUE_STAGE||
       c.kind!=x->current.kind||!c.actual_context||c.actual_context!=x->current.actual_context||
       !t->ops->process_actual_prologue_stage_cinematic||!t->ops->process_actual_prologue_stage_cinematic(t->ops->ctx,&c,q))return false;
    ++t->current_context_calls;
    /* #148 separately invokes existing MultiDash virtual only if nonnull. */
    if(t->globals->context_tail){
       if(!t->render->prepared||t->render->globals!=t->globals||t->render->boot!=t->boot||t->render->derived!=t->globals->context_tail||
          !t->render->dash||!marvel_product_multidash_owns(t->render->dash)||!t->ops->process_actual_multidash_cinematic||
          !t->ops->process_actual_multidash_cinematic(t->ops->ctx,t->render->dash,q))return false;
       ++t->multidash_calls;
    }else if(t->render->derived)return false;
    return true;
 }
#endif
 if(!t->globals->constructed){
    /* Paris constructed GameContextManager before loading the initial saves.
     * Original static GetSingleton returns that same object immediately;
     * current Context and MultiDash are still null at Save9. */
    return q->id==9&&q->origin==MARVEL_SOURCE_MSG_INITIAL_SAVE&&!t->boot->prepared&&!t->boot->registry.current&&
      !t->boot->manager.current&&!t->boot->manager.request_pending&&!t->render->derived;
 }
 if(!t->boot->prepared){
    /* Source ContextManager.Init exists and original StartInit synchronously
     * sends Loc0 before the first context request. Actual derived MultiDash
     * handles the source language change; static CurrentContextInfo null. */
    MarvelProductContextSnapshot s={0};const MarvelProductContextState*c=&t->process->source_context_state;
    if(q->id!=0||q->origin!=MARVEL_SOURCE_MSG_LANGUAGE||!t->globals->initialize_context_prefix_complete||t->globals->start_prefix_complete||
       !marvel_product_global_services_step_current(t->globals,MARVEL_GLOBAL_LOC_INIT)||!t->globals->overlays||t->globals->overlays->source_context_state!=c||
       c->boot!=t->boot||!marvel_product_context_state_read(c,&s)||s.manager!=t->context_identity||s.generation!=t->generation||s.loading_state!=0||s.context||s.worker_alive||s.handed_off||
       t->boot->registry.current||t->boot->manager.current||t->boot->manager.worker||t->boot->manager.request_pending||!t->boot->global.initializing||t->boot->global.initial_request_reached||
       !t->globals->context_tail||!t->render->prepared||t->render->derived!=t->globals->context_tail||!t->render->dash||!marvel_product_multidash_owns(t->render->dash)||
       !t->ops->process_multidash_language(t->ops->ctx,t->render->dash))return false;
    ++t->multidash_calls;return true;
 }
 if(t->globals->overlays==NULL||t->globals->overlays->manager!=t->context_identity)return false;
 if(q->origin==MARVEL_SOURCE_MSG_PLAYER_REMOVED||q->origin==MARVEL_SOURCE_MSG_TITLE_PLAYER_ADDED){
    const MarvelOriginalProductMessageSystem*m=t->app->source->actual_message_system;
    if(!marvel_original_product_messages_owns_title_player_notice(m,q)||
       !t->globals->context_tail||!t->render->prepared||t->render->globals!=t->globals||
       t->render->boot!=t->boot||t->render->derived!=t->globals->context_tail||
       !t->render->dash||!marvel_product_multidash_owns(t->render->dash))return false;
    /* Original MainMenu has no ProcessMessage override; inherited
     * MenuContext handles only ID0. MultiDash base then ID0 branch only.
     * Original derived GameContextManager extra branch ID8 only; actual
     * registered listeners were already visited in the real source bus. */
    ++t->current_context_calls;++t->multidash_calls;return true;
 }
 if(q->id==3){
    /* Actual original initial controller AddPlayer can occur on
     * Paris.UpdatePlatform while Logo or Video are current or an original
     * transition has cleared/published the source ContextInfo. Read the
     * real synchronized original current source state. These exact two
     * classes inherit Context.ProcessMessage literal ret; no rendering,
     * no current-context virtual load/tick or user selection is inferred. */
    const MarvelProductContextState*c=&t->process->source_context_state;MarvelProductContextSnapshot s={0};
    const MarvelSourcePlayer*p=q->player_info;MarvelStage01ProductGlobalData*d=t->globals->data;
    if(q->origin!=MARVEL_SOURCE_MSG_PLAYER_ADDED||!p||!d||q->actual_origin!=&d->players||q->origin_identity!=p->join_visit||
       p!=marvel_source_player(&d->players,p->id)||t->app->handed_off||c->boot!=t->boot||
       !marvel_product_context_state_read(c,&s)||s.manager!=t->context_identity||s.generation!=t->generation||s.handed_off)return false;
    if(s.context){
       const void*actual=s.kind==MARVEL_BOOT_LOGO?(const void*)&t->boot->session.logo:
                         s.kind==MARVEL_BOOT_VIDEO?(const void*)&t->boot->session.opening:NULL;
       if(!actual||s.actual_source_object!=actual||!s.ticket)return false;
       ++t->current_context_calls;
    }else if(s.actual_source_object)return false;
    /* Actual GameContextManager.ProcessMessage #148 forwards to
     * MultiDash. Its override #1968 calls MenuContext.ProcessMessage
     * #13928, then branches into its _onlineState language/cache tail
     * only for ID0. ID3 thus reaches the exact no-effect virtual path.
     * Actual derived GameContextManager extra message branch is ID8. */
    if(!t->globals->context_tail||!t->render->prepared||t->render->globals!=t->globals||t->render->boot!=t->boot||
       t->render->derived!=t->globals->context_tail||!t->render->dash||!marvel_product_multidash_owns(t->render->dash))return false;
    ++t->multidash_calls;return true;
 }
 if(!t->app->handed_off){
    if(!boot_current(t,&current))return false;
 }else{
    MarvelNYNativeCurrentContext c={0};
    MarvelNYNativeContextOwner*x=t->app->contexts;
    if(!x||!x->live||!x->ops||!x->ops->read_active||!x->ops->read_active(x->ops->ctx,&c)||
       c.actual_context!=x->current.actual_context||c.kind!=x->current.kind||!c.actual_context||
       (c.kind!=MARVEL_NY_NATIVE_MAIN_MENU&&c.kind!=MARVEL_NY_NATIVE_MISSION_SELECT&&c.kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT))return false;
    current=true;source_context=c;
 }
 /* Actual original Context.ProcessMessage literal ret, MenuContext
  * handles 0; MissionSelect #1890 and CharacterSelect #1642 add 8 only.
  * For exact reached source9/14/25/29 these real classes do no work.
  * GameContextManager #148 calls current and MultiDash, extra ID8 only. */
 if(current){
    if(q->id==0){
       if(!t->app->handed_off){
          const MarvelStage01NativeBootContextInfo*c=t->boot->registry.current;
          /* LogoScreen/VideoContext inherit base Context literal ret;
           * MainMenu source MenuContext must actually process language. */
          if(!c)return false;
          if(c->kind==MARVEL_BOOT_MAIN&&!t->ops->process_current_language(t->ops->ctx,t->boot,NULL))return false;
       }else if(!t->ops->process_current_language(t->ops->ctx,t->boot,&source_context))return false;
    }
    ++t->current_context_calls;
 }
 if(t->globals->context_tail){
    if(!t->render->prepared||t->render->globals!=t->globals||t->render->boot!=t->boot||
       t->render->derived!=t->globals->context_tail||!t->render->dash||!marvel_product_multidash_owns(t->render->dash))return false;
    if(q->id==0&&!t->ops->process_multidash_language(t->ops->ctx,t->render->dash))return false;
    ++t->multidash_calls;
 }else if(t->render->derived)return false;
 return true;
}
bool marvel_original_product_message_gameinfo_tail(void*u,const MarvelOriginalGlobalMessage*q,bool*present)
{
 MarvelOriginalProductMessageTails*t=u;
 if(!live(t)||!known(q)||!present||
    (t->globals->source_singletons&&t->globals->source_singletons!=t->singletons))return false;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(q->origin==MARVEL_SOURCE_MSG_ROOM_CINEMATIC&&!marvel_original_product_messages_owns_room_cinematic(t->app->source->actual_message_system,q))return false;
#endif
 /* Actual GameInfoBase getter #18638 is a static read, not a lazy
  * derived GameInfo.GetSingleton. Same process source slot, initially NULL. */
 uint64_t id=t->singletons->game_info;
 if(!id){if(t->globals->receipt[MARVEL_GLOBAL_GAMEINFO_INIT])return false;*present=false;++t->gameinfo_null;return true;}
 if(!t->singletons->prepared||t->singletons->failed||t->singletons->globals!=t->globals||
    id!=t->singletons->game_info)return false;
 /* Actual source GameInfoBase.ProcessMessage is empty; GameInfo #172
  * handles only 76,82,126. Exact actual same constructed identity. */
 *present=true;++t->gameinfo_calls;return true;
}
