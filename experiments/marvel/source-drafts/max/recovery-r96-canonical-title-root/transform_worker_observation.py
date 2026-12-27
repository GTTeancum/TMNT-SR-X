#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,out=map(Path,sys.argv[1:3]);assert p.resolve()!=out.resolve();out.mkdir(parents=True,exist_ok=False)
def load(x):return(p/x).read_text()
def rep(s,a,z):
    assert s.count(a)==1,(a,s.count(a));return s.replace(a,z)
sh=load('marvel_product_context_state.h')
sh=rep(sh,'bool marvel_product_context_state_postboot_retire','/* Actual process PlayerManager.Tick may overlap the retained first\n * Main-to-Mission loader. No CurrentContextInfo object/path is read. */\nbool marvel_product_context_state_owns_first_mission_worker(const MarvelProductContextState*,uint64_t old,uint64_t ticket,uint64_t worker);\nbool marvel_product_context_state_postboot_retire')
sc=load('marvel_product_context_state.c')
sc=rep(sc,'bool marvel_product_context_state_postboot_retire(MarvelProductContextState*s,uint64_t old)','''bool marvel_product_context_state_owns_first_mission_worker(const MarvelProductContextState*cs,uint64_t old,uint64_t ticket,uint64_t worker)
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
bool marvel_product_context_state_postboot_retire(MarvelProductContextState*s,uint64_t old)''')
lh=load('marvel_product_postboot_loader.h')
lh=rep(lh,'typedef struct MarvelProductPostbootLoader {','''typedef struct MarvelProductPostbootWorkerPlayerObservation {
    uint64_t visit,old_context,ticket,worker;
    float dt;
    bool started;
} MarvelProductPostbootWorkerPlayerObservation;
typedef struct MarvelProductPostbootLoader {''')
lh=rep(lh,'} MarvelProductPostbootLoader;','    MarvelProductPostbootWorkerPlayerObservation worker_player_observation;\n} MarvelProductPostbootLoader;')
lh=rep(lh,'bool marvel_product_postboot_context_tick','/* Exact completed source Context.Tick observation, not an input receipt. */\nbool marvel_product_postboot_loader_read_worker_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);\nbool marvel_product_postboot_context_tick')
lc=load('marvel_product_postboot_loader.c')
lc=rep(lc,' o->source_inflight=true;o->last_visit=visit;bool ok=false;',' o->source_inflight=true;o->last_visit=visit;bool ok=false;\n o->worker_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};')
lc=rep(lc,' o->dlc_gate_live=true;ok=o->source->tick_actual_dlc_tail(o->source->ctx,dt);o->dlc_gate_live=false;\nend:o->source_inflight=false;return ok;',''' o->dlc_gate_live=true;ok=o->source->tick_actual_dlc_tail(o->source->ctx,dt);o->dlc_gate_live=false;
 /* Original #20065 worker presence suppresses CurrentContext.Tick.
    Record only this actually completed first Mission source occurrence.
    Worker may concurrently retire/register the actual ContextInfo. */
 if(ok&&!o->main_only&&!tick&&result.suppress_current&&state.worker&&state.ticket&&
    state.loading_state==0&&state.should_render_loading&&!state.just_done&&
    !g.popup_visible&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&!g.debug_multiplayer_paused&&!g.freeze_context&&
    o->target==MARVEL_NY_NATIVE_MISSION_SELECT&&o->old.kind==MARVEL_NY_NATIVE_MAIN_MENU&&
    o->worker==state.worker&&o->ticket==state.ticket&&o->thread&&
    marvel_product_context_state_owns_first_mission_worker(o->state,o->old.actual_context,o->ticket,o->worker)){
    o->worker_player_observation=(MarvelProductPostbootWorkerPlayerObservation){visit,o->old.actual_context,o->ticket,o->worker,dt,result.worker_started};
 }
end:o->source_inflight=false;return ok;''')
lc+='''\nbool marvel_product_postboot_loader_read_worker_player(const MarvelProductPostbootLoader*o,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!out||!live(o)||o->main_only||o->source_inflight||o->app->in_context_visit||o->main_thread!=SDL_ThreadID()||
    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->last_dispatch>=visit||!o->thread)return false;
 const MarvelProductPostbootWorkerPlayerObservation*v=&o->worker_player_observation;
 if(v->visit!=visit||v->dt!=dt||v->worker!=o->worker||v->ticket!=o->ticket||
    !marvel_product_context_state_owns_first_mission_worker(o->state,v->old_context,v->ticket,v->worker))return false;
 int status=SDL_AtomicGet((SDL_atomic_t*)&o->status);if(status!=1&&status!=2)return false;
 *out=*v;return true;
}
'''
for name,s,sha in [('marvel_product_context_state.c',sc,'014086d8ef2f6189997c31f790bdbe8d8ed78a450c7ccb8fdc648f7e222d686c'),('marvel_product_context_state.h',sh,'0a747e17fe27061e068352ce6956f248e3bb456139d64c6a6a960992cce27f3e'),('marvel_product_postboot_loader.c',lc,'8a0ed4601e4952580b68db121a9ed14990c378025e3cac9d945ba39f16f0c60b'),('marvel_product_postboot_loader.h',lh,'07e53ce5e9030430a15020b2d14a8154259e3257a2d39fd677faf6a17d74ffb4')]:
    raw=s.encode();assert hashlib.sha256(raw).hexdigest()==sha;(out/name).write_bytes(raw)
