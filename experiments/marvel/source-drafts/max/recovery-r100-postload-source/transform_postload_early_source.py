#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,q,out=map(Path,sys.argv[1:4]);assert not out.exists();out.mkdir(parents=True)
h=(p/'marvel_product_postboot_loader.h').read_text();c=(p/'marvel_product_postboot_loader.c').read_text()
def r(s,a,b,n=1):
 assert s.count(a)==n,(a,s.count(a));return s.replace(a,b)
h=r(h,'typedef struct MarvelProductPostbootWorkerPlayerObservation {','''typedef enum MarvelProductPostbootPlayerEarlyPhase {
 MARVEL_POSTBOOT_PLAYER_DONE_LOADING=1,
 MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE,
 MARVEL_POSTBOOT_PLAYER_FADED_IN
} MarvelProductPostbootPlayerEarlyPhase;
typedef struct MarvelProductPostbootWorkerPlayerObservation {''')
h=r(h,'    bool started,pending_fade,accepted_fixed,current_dispatched;','    bool started,pending_fade,accepted_fixed,current_dispatched;\n    MarvelProductPostbootPlayerEarlyPhase postload;\n    uint64_t current_context,completed_worker;')
h=r(h,'    MarvelProductPostbootWorkerPlayerObservation worker_player_observation,pending_player_observation,accepted_player_observation;','    MarvelProductPostbootWorkerPlayerObservation worker_player_observation,pending_player_observation,accepted_player_observation,postload_player_observation;\n    uint64_t first_mission_old_context,first_mission_completed_worker,first_mission_completed_ticket,first_mission_completed_context;')
key='bool marvel_product_postboot_loader_read_accepted_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);'
h=r(h,key,key+'''
/* Original DoneLoading/clear_just_done/faded-in early returns, after
 * genuine first Mission ContextInfo registration and worker retirement. */
bool marvel_product_postboot_loader_read_postload_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);
''')
c=r(c,'static bool begin_loader(','''static bool retained_source_worker(const MarvelProductPostbootLoader*o)
{
 if(!o||!o->worker)return false;
 int status=SDL_AtomicGet((SDL_atomic_t*)&o->status);
 /* Original _loadingThread is still retained when stopped but
    TickCutsceneFinished=false. SDL handle may already have joined. */
 return (o->thread&&(status==1||status==2)&&!o->observed_stopped)||
    (!o->thread&&o->observed_stopped&&status==2);
}
static bool postload_first_mission(const MarvelProductPostbootLoader*o,MarvelProductPostbootPlayerEarlyPhase phase)
{
 if(!live(o)||o->main_only||o->thread||o->worker||o->ticket||o->observed_stopped||SDL_AtomicGet((SDL_atomic_t*)&o->status)||
    !o->first_mission_old_context||!o->first_mission_completed_worker||!o->first_mission_completed_ticket||!o->first_mission_completed_context||
    o->first_mission_completed_context==o->first_mission_old_context||
    o->target!=MARVEL_NY_NATIVE_MISSION_SELECT||o->created.context!=o->first_mission_completed_context||
    !o->created.actual_source_object||!o->created.actual_type.data||!o->created.actual_type.size)return false;
 const MarvelNYNativeContextOwner*c=o->app->contexts;
 if(!c||!c->live||c->failed||c->pending||c->loader_worker||c->loader_ticket||c->ticking||
    c->current.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||c->current.actual_context!=o->created.context||
    c->entered_ticket!=o->first_mission_completed_ticket||!c->ops||!c->ops->read_active)return false;
 MarvelProductContextSnapshot s={0};MarvelNYNativeCurrentContext actual={0};
 if(!marvel_product_context_state_read(o->state,&s)||!s.handed_off||!s.postboot_bound||s.exiting||
    s.worker||s.worker_alive||s.postboot_should_render_loading||s.postboot_kind!=MARVEL_NY_NATIVE_MISSION_SELECT||
    s.context!=o->created.context||s.ticket!=o->first_mission_completed_ticket||s.actual_source_object!=o->created.actual_source_object||
    s.postboot_type.data!=o->created.actual_type.data||s.postboot_type.size!=o->created.actual_type.size||
    !c->ops->read_active(c->ops->ctx,&actual)||actual.kind!=c->current.kind||actual.actual_context!=c->current.actual_context)return false;
 /* Same new actual source ContextInfo, after each distinct source
    early-return state write; no old Main object/path is read. */
 switch(phase){
 case MARVEL_POSTBOOT_PLAYER_DONE_LOADING:return s.loading_state==4&&s.just_done&&s.loading;
 case MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE:return s.loading_state==4&&!s.just_done&&s.loading;
 case MARVEL_POSTBOOT_PLAYER_FADED_IN:return s.loading_state==5&&!s.just_done&&!s.loading;
 default:return false;
 }
}
static bool begin_loader(''')
key=' if(!before_ok)return false;'
c=r(c,key,key+'''
 /* The previous completed new ContextInfo cannot authorize a later
    unrelated transition. Retire the process-only completion receipt. */
 o->first_mission_old_context=o->first_mission_completed_worker=o->first_mission_completed_ticket=o->first_mission_completed_context=0;''')
key=' if(!completed||!marvel_product_context_state_read(o->state,&final)||final.postboot_should_render_loading)return false;'
c=r(c,key,key+'''
 if(!o->main_only&&o->old.kind==MARVEL_NY_NATIVE_MAIN_MENU&&o->target==MARVEL_NY_NATIVE_MISSION_SELECT){
    if(!o->old.actual_context||current->actual_context==o->old.actual_context||!final.handed_off||!final.postboot_bound||
       final.worker||final.worker_alive||!final.just_done||final.loading_state!=4||!final.loading||
       final.context!=current->actual_context||final.ticket!=ticket||final.postboot_kind!=MARVEL_NY_NATIVE_MISSION_SELECT||
       final.actual_source_object!=o->created.actual_source_object||
       final.postboot_type.data!=o->created.actual_type.data||final.postboot_type.size!=o->created.actual_type.size)return false;
    o->first_mission_old_context=o->old.actual_context;o->first_mission_completed_worker=worker;
    o->first_mission_completed_ticket=ticket;o->first_mission_completed_context=current->actual_context;
 }''')
key=' o->accepted_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};'
c=r(c,key,key+'\n o->postload_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};')
c=r(c,' if(result.source_return_early){ok=true;goto end;}',''' if(result.source_return_early){
    /* Original #20065 returns before Popup/current/DLC at DoneLoading,
       justDoneLoading clear, and state4->5. Outer Game.Tick still reaches
       PlayerManager.Tick. Preserve each actual early-return occurrence. */
    MarvelProductPostbootPlayerEarlyPhase phase=0;
    if(result.load_done&&state.loading_state==0&&state.worker&&state.worker==o->first_mission_completed_worker&&
       state.ticket==o->first_mission_completed_ticket)phase=MARVEL_POSTBOOT_PLAYER_DONE_LOADING;
    else if(!result.load_done&&!state.worker&&!state.ticket&&state.loading_state==4){
       phase=state.just_done?MARVEL_POSTBOOT_PLAYER_CLEAR_JUST_DONE:MARVEL_POSTBOOT_PLAYER_FADED_IN;
    }
    if(phase&&o->app->last_dispatch<visit&&postload_first_mission(o,phase)){
       o->postload_player_observation=(MarvelProductPostbootWorkerPlayerObservation){
          .visit=visit,.old_context=o->first_mission_old_context,.ticket=o->first_mission_completed_ticket,.dt=dt,
          .postload=phase,.current_context=o->first_mission_completed_context,.completed_worker=o->first_mission_completed_worker};
    }
    ok=true;goto end;
 }''')
c=r(c,'    o->worker==state.worker&&o->ticket==state.ticket&&o->thread&&','    o->worker==state.worker&&o->ticket==state.ticket&&retained_source_worker(o)&&')
c=r(c,'    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->last_dispatch>=visit||!o->thread)return false;','    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->last_dispatch>=visit||!retained_source_worker(o))return false;')
c+='''\nbool marvel_product_postboot_loader_read_postload_player(const MarvelProductPostbootLoader*o,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!out||!live(o)||o->source_inflight||o->app->in_context_visit||o->main_thread!=SDL_ThreadID()||
    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->last_dispatch>=visit)return false;
 const MarvelProductPostbootWorkerPlayerObservation*v=&o->postload_player_observation;
 if(v->visit!=visit||v->dt!=dt||v->worker||v->started||v->pending_fade||v->accepted_fixed||v->current_dispatched||
    v->old_context!=o->first_mission_old_context||v->ticket!=o->first_mission_completed_ticket||
    v->current_context!=o->first_mission_completed_context||v->completed_worker!=o->first_mission_completed_worker||
    !postload_first_mission(o,v->postload))return false;
 *out=*v;return true;
}
'''
s=(q/'marvel_product_process_player_rows_scope.c').read_text()
a=s.index(' bool ok=l->thread?marvel_product_postboot_loader_read_worker_player(l,v,dt,out):')
e='    ((out->worker&&!out->pending_fade)||(!out->worker&&out->pending_fade));'
z=s.index(e,a)+len(e)
s=s[:a]+''' if(l->postload_player_observation.visit==v)return marvel_product_postboot_loader_read_postload_player(l,v,dt,out)&&
    out->old_context==s->old_context&&out->ticket==s->ticket&&out->postload&&!out->worker&&!out->pending_fade&&!out->accepted_fixed&&
    !out->current_dispatched&&out->current_context&&out->current_context!=s->old_context&&out->completed_worker;
 bool ok=l->worker?marvel_product_postboot_loader_read_worker_player(l,v,dt,out):
    marvel_product_postboot_loader_read_pending_player(l,v,dt,out);
 return ok&&out->old_context==s->old_context&&out->ticket==s->ticket&&!out->accepted_fixed&&!out->current_dispatched&&!out->postload&&
    ((out->worker&&!out->pending_fade)||(!out->worker&&out->pending_fade));'''+s[z:]
key='o.accepted_fixed==s->observation.accepted_fixed&&o.current_dispatched==s->observation.current_dispatched'
s=r(s,key,key+'&&\n    o.postload==s->observation.postload&&o.current_context==s->observation.current_context&&o.completed_worker==s->observation.completed_worker',2)
for n,v,e in [('marvel_product_postboot_loader.h',h,'07a012ff04e05250f38fed7b36686115104b8987082f5c9b7611ed7e91aec5db'),('marvel_product_postboot_loader.c',c,'b2f7f60801d75f537041679463fae86c7c60cf1d577a9ccfb639a333f0aebce7'),('marvel_product_process_player_rows_scope.c',s,'b9378e96b463506825201e88eab953c608b95f166d632fea5f623b2e15b08e1e')]:
 b=v.encode();assert hashlib.sha256(b).hexdigest()==e,(n,hashlib.sha256(b).hexdigest());(out/n).write_bytes(b)
