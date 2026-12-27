#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,q,out=map(Path,sys.argv[1:4]);assert not out.exists();out.mkdir(parents=True)
def rep(s,a,b,n=1):
 assert s.count(a)==n,(a,s.count(a));return s.replace(a,b)
h=(p/'marvel_product_context_state.h').read_text();c=(p/'marvel_product_context_state.c').read_text()
key='bool marvel_product_context_state_owns_first_mission_worker(const MarvelProductContextState*,uint64_t old,uint64_t ticket,uint64_t worker);'
h=rep(h,key,key+'\n/* Actual first Main-to-Mission pending fade before #20091 worker birth. */\nbool marvel_product_context_state_owns_first_mission_fade(const MarvelProductContextState*,uint64_t old,uint64_t old_ticket,uint64_t ticket,const void*actual_main);\n')
c=rep(c,'bool marvel_product_context_state_owns_first_mission_worker(','''bool marvel_product_context_state_owns_first_mission_fade(const MarvelProductContextState*cs,uint64_t old,uint64_t old_ticket,uint64_t ticket,const void*actual_main)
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
bool marvel_product_context_state_owns_first_mission_worker(''')
lh=(p/'marvel_product_postboot_loader.h').read_text();lc=(p/'marvel_product_postboot_loader.c').read_text()
lh=rep(lh,'    bool started;','    bool started,pending_fade;')
lh=rep(lh,'    MarvelProductPostbootWorkerPlayerObservation worker_player_observation;','    MarvelProductPostbootWorkerPlayerObservation worker_player_observation,pending_player_observation;\n    uint64_t before_load_ticket,before_load_worker;\n    bool before_load_live;')
key='bool marvel_product_postboot_loader_read_worker_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);'
lh=rep(lh,key,key+'''
/* Separate completed pending-fade Context.Tick occurrence: no worker. */
bool marvel_product_postboot_loader_read_pending_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);
/* Actual #20091 before worker/source shouldRenderLoading is published.
 * Only valid synchronously inside the reached before_actual_load hook. */
bool marvel_product_postboot_loader_owns_first_mission_reset(const MarvelProductPostbootLoader*,uint64_t old,uint64_t ticket,uint64_t visit);
''')
lc=rep(lc,'static bool begin_loader(','''static bool pending_first_mission(const MarvelProductPostbootLoader*o,uint64_t old,uint64_t ticket)
{
 const MarvelNYNativeContextOwner*c=o->app->contexts;
 if(o->thread||o->worker||SDL_AtomicGet((SDL_atomic_t*)&o->status))return false;
 const MarvelStage01NativeBootContextInfo*m=o->app->boot->registry.current;
 return !o->main_only&&c&&c->pending&&c->pending_is_frontend&&c->pending_ticket==ticket&&
    c->pending_target==MARVEL_NY_NATIVE_MISSION_SELECT&&c->current.kind==MARVEL_NY_NATIVE_MAIN_MENU&&
    c->current.actual_context==old&&c->pending_frontend.source_context==old&&c->pending_frontend.source_visit&&
    c->pending_frontend.target==MARVEL_NY_NATIVE_MISSION_SELECT&&
    m&&m->registered&&m->loaded&&!m->retired&&
    m->kind==MARVEL_BOOT_MAIN&&m->id==old&&m->ticket&&
    marvel_product_context_state_owns_first_mission_fade(o->state,old,m->ticket,ticket,m->actual_source_object);
}
bool marvel_product_postboot_loader_owns_first_mission_reset(const MarvelProductPostbootLoader*o,uint64_t old,uint64_t ticket,uint64_t visit)
{
 if(!live(o)||!o->before_load_live||!o->source_inflight||o->main_thread!=SDL_ThreadID()||
    !o->app->in_context_visit||!visit||o->last_visit!=visit||o->app->last_context!=visit||
    ticket!=o->before_load_ticket||!o->before_load_worker||!pending_first_mission(o,old,ticket))return false;
 const MarvelNYNativeContextOwner*c=o->app->contexts;
 return c->loader_worker==o->before_load_worker&&c->loader_ticket==ticket&&c->loader_target==MARVEL_NY_NATIVE_MISSION_SELECT&&
    c->loader_old.kind==MARVEL_NY_NATIVE_MAIN_MENU&&c->loader_old.actual_context==old;
}
static bool begin_loader(''')
lc=rep(lc,' if(!o->source->before_actual_load(o->source->ctx,old,target,ticket))return false;',''' if(o->before_load_live||o->before_load_ticket||o->before_load_worker)return false;
 o->before_load_ticket=ticket;o->before_load_worker=worker;o->before_load_live=true;
 bool before_ok=o->source->before_actual_load(o->source->ctx,old,target,ticket);
 o->before_load_live=false;o->before_load_ticket=o->before_load_worker=0;
 if(!before_ok)return false;''')
key=' o->worker_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};'
lc=rep(lc,key,key+'\n o->pending_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};')
lc=rep(lc,'end:o->source_inflight=false;return ok;',''' /* Pending source loadingState0 suppresses CurrentContext.Tick before
    a worker exists; original Game.Tick still reaches PlayerManager.Tick. */
 if(ok&&!tick&&!result.source_return_early&&!result.worker_started&&!state.worker&&state.ticket&&
    state.loading_state==0&&!state.should_render_loading&&!state.just_done&&!state.worker_alive&&
    !g.popup_visible&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&!g.debug_multiplayer_paused&&!g.freeze_context&&
    !c->loader_worker&&c->pending_frontend.source_visit<visit&&pending_first_mission(o,c->current.actual_context,state.ticket)){
    o->pending_player_observation=(MarvelProductPostbootWorkerPlayerObservation){
      .visit=visit,.old_context=c->current.actual_context,.ticket=state.ticket,.dt=dt,.pending_fade=true};
 }
end:o->source_inflight=false;return ok;''')
lc+='''\nbool marvel_product_postboot_loader_read_pending_player(const MarvelProductPostbootLoader*o,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!out||!live(o)||o->source_inflight||o->app->in_context_visit||o->main_thread!=SDL_ThreadID()||
    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->last_dispatch>=visit||o->app->contexts->loader_worker)return false;
 const MarvelProductPostbootWorkerPlayerObservation*v=&o->pending_player_observation;
 if(v->visit!=visit||v->dt!=dt||!v->pending_fade||v->worker||v->started||
    !pending_first_mission(o,v->old_context,v->ticket))return false;
 *out=*v;return true;
}
'''
sc=(q/'marvel_product_process_player_rows_scope.c').read_text()
sc=rep(sc,' return marvel_product_postboot_loader_read_worker_player(&s->binding->loader,v,dt,out)&&\n    out->old_context==s->old_context&&out->ticket==s->ticket&&out->worker;',' const MarvelProductPostbootLoader*l=&s->binding->loader;\n bool ok=l->thread?marvel_product_postboot_loader_read_worker_player(l,v,dt,out):\n    marvel_product_postboot_loader_read_pending_player(l,v,dt,out);\n return ok&&out->old_context==s->old_context&&out->ticket==s->ticket&&\n    ((out->worker&&!out->pending_fade)||(!out->worker&&out->pending_fade));')
sc=rep(sc,'o.worker==s->observation.worker','o.worker==s->observation.worker&&o.pending_fade==s->observation.pending_fade',2)
for n,s,e in [('marvel_product_context_state.h',h,'227db84d2fb797b6efd852c2bc7ff5e808ab37dc9e16671b1503894e7fb4a744'),('marvel_product_context_state.c',c,'4ff2c9437e1b13b272fdef1bb02ab05def0e03d9503ae6429abb1f027884eac1'),('marvel_product_postboot_loader.h',lh,'cbd03a196ac695db985599ab0270e196fa5532c529e67d9bcbc3d1daee9f4c7d'),('marvel_product_postboot_loader.c',lc,'ced141fd1401c7c895339ebe337497506f00408cea8a09852f5b9cb3cf0f3e19'),('marvel_product_process_player_rows_scope.c',sc,'06ec0eb213c48aa76c3474d8ab2d2f986218bb21f5ab70fb2edd02b9c27fba44')]:
 raw=s.encode();assert hashlib.sha256(raw).hexdigest()==e,(n,hashlib.sha256(raw).hexdigest());(out/n).write_bytes(raw)
