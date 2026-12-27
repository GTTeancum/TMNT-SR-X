#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,out=map(Path,sys.argv[1:3]);assert not out.exists();out.mkdir(parents=True)
h=(p/'marvel_product_postboot_loader.h').read_text();c=(p/'marvel_product_postboot_loader.c').read_text()
def rep(s,a,b):
 assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
h=rep(h,'    bool started,pending_fade;','    bool started,pending_fade,accepted_fixed,current_dispatched;')
h=rep(h,'    MarvelProductPostbootWorkerPlayerObservation worker_player_observation,pending_player_observation;','    MarvelProductPostbootWorkerPlayerObservation worker_player_observation,pending_player_observation,accepted_player_observation;')
key='bool marvel_product_postboot_loader_read_pending_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);'
h=rep(h,key,key+'''
/* Same fixed as a genuine newly queued Main/Popup first Mission action.
 * Observed only after the completed current/Popup and DLC source tail. */
bool marvel_product_postboot_loader_read_accepted_player(const MarvelProductPostbootLoader*,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*);
''')
key=' o->pending_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};'
c=rep(c,key,key+'\n o->accepted_player_observation=(MarvelProductPostbootWorkerPlayerObservation){0};')
c=rep(c,'end:o->source_inflight=false;return ok;',''' /* #20065 the actual Main.Tick or preceding Popup.Tick can queue a new
    string SwitchToContext during this fixed visit. The state captured
    BEFORE dispatch may still be 5; independently re-read actual state
    after the successful DLC tail. No worker or loading receipt is
    fabricated from the earlier snapshot. */
 if(ok&&!o->main_only&&!result.source_return_early&&!result.worker_started&&!c->loader_worker&&
    c->pending&&c->pending_is_frontend&&c->pending_frontend.source_visit==visit&&
    c->pending_target==MARVEL_NY_NATIVE_MISSION_SELECT&&c->current.kind==MARVEL_NY_NATIVE_MAIN_MENU&&
    !g.popup_visible&&!g.cheat_visible&&!g.debug_level_visible&&!g.debug_save_visible&&!g.debug_multiplayer_paused&&!g.freeze_context){
    MarvelNYNativeAsyncState after={0};
    if(!read_state(o,&after)){ok=false;goto end;}
    if(!after.worker&&!after.worker_alive&&!after.just_done&&!after.should_render_loading&&after.loading_state==0&&
       after.ticket&&c->pending_ticket==after.ticket&&pending_first_mission(o,c->current.actual_context,after.ticket)&&
       (tick?o->app->last_dispatch==visit:o->app->last_dispatch<visit)){
       o->accepted_player_observation=(MarvelProductPostbootWorkerPlayerObservation){
         .visit=visit,.old_context=c->current.actual_context,.ticket=after.ticket,.dt=dt,
         .accepted_fixed=true,.current_dispatched=tick};
    }
 }
end:o->source_inflight=false;return ok;''')
c+='''\nbool marvel_product_postboot_loader_read_accepted_player(const MarvelProductPostbootLoader*o,uint64_t visit,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 if(!out||!live(o)||o->main_only||o->source_inflight||o->app->in_context_visit||o->main_thread!=SDL_ThreadID()||
    !visit||o->last_visit!=visit||o->app->last_context!=visit||o->app->contexts->loader_worker)return false;
 const MarvelProductPostbootWorkerPlayerObservation*v=&o->accepted_player_observation;
 if(v->visit!=visit||v->dt!=dt||!v->accepted_fixed||v->pending_fade||v->started||v->worker||
    o->app->contexts->pending_frontend.source_visit!=visit||
    (v->current_dispatched?o->app->last_dispatch!=visit:o->app->last_dispatch>=visit)||
    !pending_first_mission(o,v->old_context,v->ticket))return false;
 *out=*v;return true;
}
'''
for n,s,e in [('marvel_product_postboot_loader.h',h,'f89f88c51071e88883f9a1c9f8f146be4cb0a269de4ad53c91ea55cf6f40fed5'),('marvel_product_postboot_loader.c',c,'a55efbfb356028992a9d5a47d1967d3407f7b6050e9a7718cae33bbe47261447')]:
 b=s.encode();assert hashlib.sha256(b).hexdigest()==e,(n,hashlib.sha256(b).hexdigest());(out/n).write_bytes(b)
