from pathlib import Path
import hashlib
q=Path('marvel-drafts/max')
d103=q/'recovery-r103-mission-ui-source';d98=q/'recovery-r98-pending-fade-source'/'transformed';d100=q/'recovery-r100-postload-source'/'transformed'
files={}
def rep(s,a,b):
 assert s.count(a)==1,a
 return s.replace(a,b)
for d,k in [(d103,'marvel_product_mission_ui_owner'),(d98,'marvel_product_context_state'),(d100,'marvel_product_postboot_loader')]:
 for suffix in ['.h','.c']:
  p=d/(k+suffix);files[k+suffix]=p.read_text()
k='marvel_product_mission_ui_owner.h';h=files[k]
h=rep(h,'typedef struct MarvelProductMissionUIOwner MarvelProductMissionUIOwner;','typedef struct MarvelProductMissionUIOwner MarvelProductMissionUIOwner;\nstruct MarvelProductMissionLateTail;')
a='bool marvel_product_mission_ui_tick_tail(MarvelProductMissionUIOwner*,uint64_t,float);'
h=rep(h,a,a+'\nbool marvel_product_mission_ui_tick_tail_after_launch(MarvelProductMissionUIOwner*,const struct MarvelProductMissionLateTail*,uint64_t,float);')
files[k]=h
k='marvel_product_mission_ui_owner.c';c=files[k]
c=rep(c,'#include "marvel_product_mission_ui_owner.h"','#include "marvel_product_mission_ui_owner.h"\n#include "marvel_product_mission_late_tail.h"')
c=rep(c,'bool marvel_product_mission_ui_tick_tail(MarvelProductMissionUIOwner*r,uint64_t v,float dt)\n{\n if(!fixed(r,v,dt)||r->phase||f(r)->menu.state!=0)return fail(r);','''static bool tick_tail(MarvelProductMissionUIOwner*r,const MarvelProductMissionLateTail*late,uint64_t v,float dt)
{
 if(!(late?marvel_product_mission_late_tail_owns_ui(late,r,v,dt):fixed(r,v,dt))||r->phase||f(r)->menu.state!=0)return fail(r);''')
a='bool marvel_product_mission_ui_render_lines(MarvelProductMissionUIOwner*r,uint64_t v)'
c=rep(c,a,'''bool marvel_product_mission_ui_tick_tail(MarvelProductMissionUIOwner*r,uint64_t v,float dt)
{return tick_tail(r,NULL,v,dt);}
bool marvel_product_mission_ui_tick_tail_after_launch(MarvelProductMissionUIOwner*r,const MarvelProductMissionLateTail*late,uint64_t v,float dt)
{return late&&tick_tail(r,late,v,dt);}
'''+a)
files[k]=c
k='marvel_product_context_state.h';h=files[k]
a='bool marvel_product_context_state_owns_first_mission_fade(const MarvelProductContextState*,uint64_t old,uint64_t old_ticket,uint64_t ticket,const void*actual_main);'
h=rep(h,a,a+'\n/* Distinct actual MissionSelect -> CharacterSelect source request. */\nbool marvel_product_context_state_owns_mission_character_fade(const MarvelProductContextState*,uint64_t,uint64_t,uint64_t,const void*);\nbool marvel_product_context_state_owns_mission_character_worker(const MarvelProductContextState*,uint64_t,uint64_t,uint64_t);')
files[k]=h
k='marvel_product_context_state.c';c=files[k]
a='''       (s->loading_state==5
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT'''
b='''       (s->loading_state==5
        /* #20093 Loading with empty _nextContext admits actual source
           current MissionSelect during fade-in. No worker/pending above. */
        ||(s->loading_state==4&&old_kind==MARVEL_NY_NATIVE_MISSION_SELECT&&target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&!s->postboot_should_render_loading)
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT'''
c=rep(c,a,b)
a='bool marvel_product_context_state_postboot_retire(MarvelProductContextState*s,uint64_t old)'
b='''bool marvel_product_context_state_owns_mission_character_fade(const MarvelProductContextState*cs,uint64_t old,uint64_t old_ticket,uint64_t ticket,const void*actual_mission)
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
'''
c=rep(c,a,b+a);files[k]=c
k='marvel_product_postboot_loader.h';h=files[k]
h=rep(h,'    bool before_load_live;\n}', '    bool before_load_live;\n    bool registry_create_live; /* actual loader TLS create callback, not telemetry */\n}')
files[k]=h
k='marvel_product_postboot_loader.c';c=files[k]
a=''' if(!o->source->create_actual_registered(o->source->ctx,o->target,o->ticket,o->worker,&o->created)||
    !o->created.context'''
b=''' if(o->registry_create_live)goto release;
 o->registry_create_live=true;
 bool created_ok=o->source->create_actual_registered(o->source->ctx,o->target,o->ticket,o->worker,&o->created);
 o->registry_create_live=false;
 if(!created_ok||
    !o->created.context'''
c=rep(c,a,b);files[k]=c
k='marvel_product_postboot_loader.h';h=files[k]
h=rep(h,'typedef struct MarvelProductPostbootLoader {','struct MarvelProductMissionCharacterReceipt;\ntypedef struct MarvelProductPostbootLoader {')
h=rep(h,'    bool registry_create_live; /* actual loader TLS create callback, not telemetry */\n}', '''    bool registry_create_live; /* actual loader TLS create callback, not telemetry */
    const struct MarvelProductMissionCharacterReceipt *character_receipt;
    MarvelProductPostbootWorkerPlayerObservation character_accepted,character_pending,character_worker,character_postload;
    uint64_t character_completed_worker,character_completed_ticket,character_completed_context;
}''')
a='bool marvel_product_postboot_loader_read_postload_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);'
h=rep(h,a,a+'''
/* Distinct actual MissionSelect -> CharacterSelect source phases.
 * These observations never alias first Main->Mission receipts. */
bool marvel_product_postboot_loader_bind_character_receipt(MarvelProductPostbootLoader*,const struct MarvelProductMissionCharacterReceipt*);
bool marvel_product_postboot_loader_read_character_accepted(const MarvelProductPostbootLoader*,uint64_t,float,MarvelProductPostbootWorkerPlayerObservation*);
bool marvel_product_postboot_loader_read_character_pending(const MarvelProductPostbootLoader*,uint64_t,float,MarvelProductPostbootWorkerPlayerObservation*);
bool marvel_product_postboot_loader_read_character_worker(const MarvelProductPostbootLoader*,uint64_t,float,MarvelProductPostbootWorkerPlayerObservation*);
bool marvel_product_postboot_loader_read_character_postload(const MarvelProductPostbootLoader*,uint64_t,float,MarvelProductPostbootWorkerPlayerObservation*);''')
files[k]=h
k='marvel_product_postboot_loader.c';c=files[k]
c=rep(c,'#include "marvel_product_postboot_loader.h"','#include "marvel_product_postboot_loader.h"\n#include "marvel_product_mission_character_receipt.h"')
a='static bool postload_first_mission(const MarvelProductPostbootLoader*o,MarvelProductPostbootPlayerEarlyPhase phase)'
b='''bool marvel_product_postboot_loader_bind_character_receipt(MarvelProductPostbootLoader*o,const MarvelProductMissionCharacterReceipt*r)
{
 if(!live(o)||!r||o->character_receipt||!o->source_inflight||o->main_thread!=SDL_ThreadID()||o->thread||o->worker||
    r->binding==NULL||&r->binding->loader!=o||r->visit!=o->last_visit||o->app->last_dispatch!=r->visit||
    !r->preworker_object||r->reset_complete||!marvel_product_mission_character_receipt_owns(r))return false;
 const MarvelNYNativeContextOwner*c=o->app->contexts;
 if(!c->pending||!c->pending_is_frontend||c->pending_ticket!=r->ticket||c->pending_target!=MARVEL_NY_NATIVE_CHARACTER_SELECT||
    c->current.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||c->current.actual_context!=r->old_context||
    c->pending_frontend.source_visit!=r->visit)return false;
 o->character_receipt=r;return true;
}
static bool pending_character(const MarvelProductPostbootLoader*o,uint64_t old,uint64_t ticket)
{
 const MarvelProductMissionCharacterReceipt*r=o->character_receipt;const MarvelNYNativeContextOwner*c=o->app->contexts;
 return r&&r->prepared&&!r->failed&&!r->reset_complete&&r->preworker_object&&old==r->old_context&&ticket==r->ticket&&
    !o->main_only&&!o->thread&&!o->worker&&!SDL_AtomicGet((SDL_atomic_t*)&o->status)&&c&&c->pending&&c->pending_is_frontend&&
    c->pending_ticket==ticket&&c->pending_target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&c->current.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
    c->current.actual_context==old&&c->pending_frontend.source_context==old&&c->pending_frontend.source_visit==r->visit&&
    marvel_product_context_state_owns_mission_character_fade(o->state,old,r->old_ticket,ticket,r->preworker_object);
}
static bool worker_character(const MarvelProductPostbootLoader*o)
{
 const MarvelProductMissionCharacterReceipt*r=o->character_receipt;
 return r&&r->prepared&&!r->failed&&r->reset_complete&&!r->preworker_object&&o->old.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
    o->target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&o->old.actual_context==r->old_context&&o->ticket==r->ticket&&o->worker==r->worker&&
    retained_source_worker(o)&&marvel_product_context_state_owns_mission_character_worker(o->state,r->old_context,r->ticket,r->worker);
}
static bool postload_character(const MarvelProductPostbootLoader*o,MarvelProductPostbootPlayerEarlyPhase phase)
{
 const MarvelProductMissionCharacterReceipt*r=o->character_receipt;const MarvelNYNativeContextOwner*c=o->app->contexts;
 if(!live(o)||!r||!r->prepared||r->failed||!r->reset_complete||r->preworker_object||o->thread||o->worker||o->ticket||
    o->observed_stopped||SDL_AtomicGet((SDL_atomic_t*)&o->status)||o->target!=MARVEL_NY_NATIVE_CHARACTER_SELECT||
    o->character_completed_worker!=r->worker||o->character_completed_ticket!=r->ticket||!o->character_completed_context||
    o->created.context!=o->character_completed_context||o->created.context==r->old_context||!o->created.actual_source_object||
    !marvel_cooked_string_equals(o->created.actual_type,r->path)||!c||!c->live||c->failed||c->pending||c->loader_worker||c->loader_ticket||c->ticking||
    c->current.kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT||c->current.actual_context!=o->created.context||
    c->entered_ticket!=r->ticket||!c->ops||!c->ops->read_active)return false;
 MarvelProductContextSnapshot s={0};MarvelNYNativeCurrentContext actual={0};
 if(!marvel_product_context_state_read(o->state,&s)||!s.handed_off||!s.postboot_bound||s.exiting||s.worker||s.worker_alive||s.postboot_should_render_loading||
    s.postboot_kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT||s.context!=o->created.context||s.ticket!=r->ticket||
    s.actual_source_object!=o->created.actual_source_object||s.postboot_type.data!=o->created.actual_type.data||s.postboot_type.size!=o->created.actual_type.size||
    !c->ops->read_active(c->ops->ctx,&actual)||actual.kind!=c->current.kind||actual.actual_context!=c->current.actual_context)return false;
 switch(phase){
 case MARVEL_POSTBOOT_PLAYER_DONE_LOADING:return s.loading_state==4&&s.just_done&&s.loading;
 case MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE:return s.loading_state==4&&!s.just_done&&s.loading;
 case MARVEL_POSTBOOT_PLAYER_FADED_IN:return s.loading_state==5&&!s.just_done&&!s.loading;
 default:return false;
 }
}
'''
c=rep(c,a,b+a)
a=''' if(o->before_load_live||o->before_load_ticket||o->before_load_worker)return false;
 o->before_load_ticket=ticket;'''
b=''' if(target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&o->character_receipt&&!pending_character(o,old->actual_context,ticket))return false;
 if(o->before_load_live||o->before_load_ticket||o->before_load_worker)return false;
 o->before_load_ticket=ticket;'''
c=rep(c,a,b)
a=''' if(!before_ok)return false;
 /* The previous completed new ContextInfo'''
b=''' if(!before_ok)return false;
 if(target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&o->character_receipt&&(!o->character_receipt->reset_complete||
    o->character_receipt->worker!=worker||o->character_receipt->preworker_object))return false;
 o->character_completed_worker=o->character_completed_ticket=o->character_completed_context=0;
 /* The previous completed new ContextInfo'''
c=rep(c,a,b)
a=''' o->worker=0;o->ticket=0;o->native_thread=0;o->observed_stopped=false;
 SDL_AtomicSet(&o->status,0);return true;'''
b=''' if(o->target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&o->character_receipt){
    const MarvelProductMissionCharacterReceipt*r=o->character_receipt;
    if(!r->reset_complete||r->preworker_object||r->worker!=worker||r->ticket!=ticket||o->old.actual_context!=r->old_context||
       current->actual_context==r->old_context||!final.handed_off||!final.postboot_bound||final.worker||final.worker_alive||
       !final.just_done||final.loading_state!=4||!final.loading||final.context!=current->actual_context||final.ticket!=ticket||
       final.postboot_kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT||final.actual_source_object!=o->created.actual_source_object||
       final.postboot_type.data!=o->created.actual_type.data||final.postboot_type.size!=o->created.actual_type.size||
       !marvel_cooked_string_equals(final.postboot_type,r->path))return false;
    o->character_completed_worker=worker;o->character_completed_ticket=ticket;o->character_completed_context=current->actual_context;
 }
'''+a
c=rep(c,a,b)
a=''' o->postload_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};
 MarvelNYNativeAsyncState'''
b=''' o->postload_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};
 o->character_accepted=o->character_pending=o->character_worker=o->character_postload=(MarvelProductPostbootWorkerPlayerObservation){0};
 MarvelNYNativeAsyncState'''
c=rep(c,a,b)
a='''    ok=true;goto end;
 }
 MarvelBootContextTickGates g={0};'''
b='''    phase=0;
    if(result.load_done&&state.loading_state==0&&state.worker&&state.worker==o->character_completed_worker&&
       state.ticket==o->character_completed_ticket)phase=MARVEL_POSTBOOT_PLAYER_DONE_LOADING;
    else if(!result.load_done&&!state.worker&&!state.ticket&&state.loading_state==4)
       phase=state.just_done?MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE:MARVEL_POSTBOOT_PLAYER_FADED_IN;
    if(phase&&o->app->last_dispatch<visit&&postload_character(o,phase)){
       o->character_postload=(MarvelProductPostbootWorkerPlayerObservation){.visit=visit,.old_context=o->character_receipt->old_context,
          .ticket=o->character_completed_ticket,.dt=dt,.postload=phase,.current_context=o->character_completed_context,.completed_worker=o->character_completed_worker};
    }
    ok=true;goto end;
 }
 MarvelBootContextTickGates g={0};'''
c=rep(c,a,b)
a='''end:o->source_inflight=false;return ok;
}'''
b=''' /* R106 distinct actual CharacterSelect transition: observations only
    after genuine original current/DLC completion or suppress branch. */
 if(ok&&o->character_receipt&&!g.popup_visible&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&!g.debug_multiplayer_paused&&!g.freeze_context){
    const MarvelProductMissionCharacterReceipt*r=o->character_receipt;
    if(!tick&&result.suppress_current&&state.worker&&state.ticket&&state.loading_state==0&&state.should_render_loading&&!state.just_done&&
       worker_character(o)&&state.worker==r->worker&&state.ticket==r->ticket){
       o->character_worker=(MarvelProductPostbootWorkerPlayerObservation){visit,r->old_context,r->ticket,r->worker,dt,result.worker_started};
    }
    if(!tick&&!result.worker_started&&!result.source_return_early&&!state.worker&&state.ticket==r->ticket&&state.loading_state==0&&
       !state.should_render_loading&&!state.just_done&&!state.worker_alive&&!c->loader_worker&&r->visit<visit&&pending_character(o,r->old_context,r->ticket)){
       o->character_pending=(MarvelProductPostbootWorkerPlayerObservation){.visit=visit,.old_context=r->old_context,.ticket=r->ticket,.dt=dt,.pending_fade=true};
    }
    if(tick&&r->visit==visit&&o->app->last_dispatch==visit&&!c->loader_worker&&pending_character(o,r->old_context,r->ticket)){
       MarvelNYNativeAsyncState after={0};
       if(!read_state(o,&after)){ok=false;goto end;}
       if(after.loading_state==0&&after.ticket==r->ticket&&!after.worker&&!after.worker_alive&&!after.just_done&&!after.should_render_loading)
          o->character_accepted=(MarvelProductPostbootWorkerPlayerObservation){.visit=visit,.old_context=r->old_context,.ticket=r->ticket,.dt=dt,.accepted_fixed=true,.current_dispatched=true};
    }
 }
end:o->source_inflight=false;return ok;
}'''
c=rep(c,a,b)
c+='''
static bool character_read(const MarvelProductPostbootLoader*o,uint64_t v,float dt,const MarvelProductPostbootWorkerPlayerObservation*obs)
{return live(o)&&o->character_receipt&&!o->source_inflight&&!o->app->in_context_visit&&o->main_thread==SDL_ThreadID()&&v&&
    o->last_visit==v&&o->app->last_context==v&&obs->visit==v&&obs->dt==dt&&
    obs->old_context==o->character_receipt->old_context&&obs->ticket==o->character_receipt->ticket;}
bool marvel_product_postboot_loader_read_character_accepted(const MarvelProductPostbootLoader*o,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!o||!out||!character_read(o,v,dt,&o->character_accepted)||o->app->last_dispatch!=v||!o->character_accepted.accepted_fixed||
    !o->character_accepted.current_dispatched||!pending_character(o,o->character_accepted.old_context,o->character_accepted.ticket))return false;
 *out=o->character_accepted;return true;
}
bool marvel_product_postboot_loader_read_character_pending(const MarvelProductPostbootLoader*o,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!o||!out||!character_read(o,v,dt,&o->character_pending)||o->app->last_dispatch>=v||!o->character_pending.pending_fade||
    !pending_character(o,o->character_pending.old_context,o->character_pending.ticket))return false;
 *out=o->character_pending;return true;
}
bool marvel_product_postboot_loader_read_character_worker(const MarvelProductPostbootLoader*o,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!o||!out||!character_read(o,v,dt,&o->character_worker)||o->app->last_dispatch>=v||
    o->character_worker.worker!=o->worker||!worker_character(o))return false;
 *out=o->character_worker;return true;
}
bool marvel_product_postboot_loader_read_character_postload(const MarvelProductPostbootLoader*o,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!o||!out||!character_read(o,v,dt,&o->character_postload)||o->app->last_dispatch>=v||
    o->character_postload.current_context!=o->character_completed_context||o->character_postload.completed_worker!=o->character_completed_worker||
    !postload_character(o,o->character_postload.postload))return false;
 *out=o->character_postload;return true;
}
'''
files[k]=c
k='marvel_product_mission_controller_scope.c';c=(q/'recovery-r105-mission-controller-scope'/k).read_text()
assert hashlib.sha256(c.encode()).hexdigest()=='0022f2dd9f4c9dd1fd9d72884ab8dfc6833876eb3fec9fd4aa2589625caaf165'
a=''' s->pending_launch=s->binding->app->contexts->pending;
 if(!current(s,s->pending_launch)||!s->ops->owns_actual_persisted_player(s->ops->ctx,s))return fail(s);'''
b=''' s->pending_launch=s->binding->app->contexts->pending;
 if(s->pending_launch){
    MarvelProductPostbootWorkerPlayerObservation z={0};
    if(!marvel_product_postboot_loader_read_character_accepted(&s->binding->loader,v,dt,&z)||
       z.old_context!=s->context||z.ticket!=s->idle->launch->ticket)return fail(s);
 }
 if(!current(s,s->pending_launch)||!s->ops->owns_actual_persisted_player(s->ops->ctx,s))return fail(s);'''
c=rep(c,a,b);files[k]=c
expected={
'marvel_product_mission_ui_owner.h':'ff57ba9f5e2a9167c6686a7ac8d88df1ea4078585d61d7a42ef1feb60d915b89',
'marvel_product_mission_ui_owner.c':'74e8db0451b2bea8679635143bb27801d48c4228861ee1422b64515fbf1c7921',
'marvel_product_context_state.h':'a0b5c068bf717d7360727785cd3f5028ce14a1653bf92181b70ea0c52ae380dc',
'marvel_product_context_state.c':'f3edf39454ff58c1f314bf388553c9645ace922ca608e97f02df510ffbb5c159',
'marvel_product_postboot_loader.h':'019d9c5c948e6dbe7314f5a82d6cc3c453a95229366c9f7926705ea6cc92f6c5',
'marvel_product_postboot_loader.c':'4cce9ebc04cc76828e5134c6687794ddc5d3dafbf7912dbdb5a5f5679fb26124',
'marvel_product_mission_controller_scope.c':'2252d140baf7b57cc1def1fb20bdf236d8a9d4f70ebf6e36ce8a85511d03d96f'}
out=q/'recovery-r106-mission-character-worker'/'transformed'
out.mkdir(exist_ok=True)
for k,s in files.items():
 digest=hashlib.sha256(s.encode()).hexdigest()
 assert digest==expected[k],(k,digest,expected[k])
 (out/k).write_text(s)
 print(k,digest)
