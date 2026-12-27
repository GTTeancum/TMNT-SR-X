#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,q,out=map(Path,sys.argv[1:4]);assert not out.exists();out.mkdir(parents=True)
c=(p/'marvel_product_native_title_input.c').read_text()
def r(s,a,b):assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
key=' MarvelProductNativeTitleInput*n=u;\n return live(n)&&n->joined&&n->frame_live&&id==n->context&&v==n->source_frame&&current(n,id)&&'
c=r(c,key,''' MarvelProductNativeTitleInput*n=u;
 /* Only original accepting fixed's subsequent process source Tick may
    still own the already-open context token after the pending write. */
 if(n&&n->process_worker_ticking&&n->process_rows&&n->process_rows->observation.accepted_fixed){
    const MarvelProductProcessPlayerRowsScope*s=n->process_rows;
    const MarvelSourceControllerOwner*c=&n->controller;
    return id==s->old_context&&id==n->context&&v==s->accepted_visit&&c->frame_active&&!c->player_tick_manager&&
       c->context==id&&c->visit==v&&c->input.live&&c->input.active.source_context==id&&!c->input.active.source_player_manager&&
       c->input.active.visit==v&&c->input.raw.scan_epoch==s->scan&&process_frame(n,n->canonical_manager,c->id,v);
 }
 return live(n)&&n->joined&&n->frame_live&&id==n->context&&v==n->source_frame&&current(n,id)&&''')
a=c.index(' if(!n||n->failed||!n->process_rows||n->process_worker_ticking||n->ticking||n->frame_live||',c.index('bool marvel_product_native_title_input_player_tick_worker'))
e=' if(!marvel_product_process_player_rows_begin(s,outer,visit,dt))return fail(n);'
z=c.index(e,a)+len(e)
c=c[:a]+''' if(!n||n->failed||!n->process_rows||n->process_worker_ticking||n->ticking||
    n->controller.player_tick_manager||visit<=n->source_tick)return false;
 MarvelProductProcessPlayerRowsScope*s=n->process_rows;
 bool same_fixed=visit==s->accepted_visit;
 if(same_fixed){
    if(!n->frame_live||!n->controller.frame_active||visit!=n->source_frame)return false;
 }else if(n->frame_live||n->controller.frame_active||visit<=n->source_frame)return false;
 if(!marvel_product_process_player_rows_begin(s,outer,visit,dt)||same_fixed!=s->observation.accepted_fixed)return fail(n);'''+c[z:]
c=r(c,' n->process_worker_ticking=true;n->ticking=true;n->tick_dt=dt;n->source_frame=visit;n->frame_live=true;\n if(!marvel_source_controller_begin_player_tick(&n->controller,m->id,visit)||\n    !marvel_source_controller_source_tick(&n->controller,visit,dt)||',''' n->process_worker_ticking=true;n->ticking=true;n->tick_dt=dt;
 if(same_fixed){
    /* Keep the actual original context token/raw sample through the
       later source Controller.Tick; no second begin or native scan. */
    if(!frame(n,s->old_context,visit))goto end;
 }else{
    n->source_frame=visit;n->frame_live=true;
    if(!marvel_source_controller_begin_player_tick(&n->controller,m->id,visit))goto end;
 }
 if(!marvel_source_controller_source_tick(&n->controller,visit,dt)||''')
m=(q/'marvel_product_main_mission_receipt.c').read_text()
m=r(m,'    s->old_context==old&&s->ticket==ticket&&s->accepted_visit==visit&&s->last_scan>=r->scan&&','    s->old_context==old&&s->ticket==ticket&&s->accepted_visit==visit&&s->accepted_from_popup==r->from_popup&&\n    s->accepted_raw.scan_epoch==r->scan&&s->last_scan>=r->scan&&')
for n,s,e in [('marvel_product_native_title_input.c',c,'59c887115deaca8fc062e9328904ff54277177f832f98e2cd588d686387de92a'),('marvel_product_main_mission_receipt.c',m,'a6fc70ec9bfba820b453f5ee759a6684474b49b7e44e5664769b1eaf5ea9b7f7')]:
 b=s.encode();assert hashlib.sha256(b).hexdigest()==e,(n,hashlib.sha256(b).hexdigest());(out/n).write_bytes(b)
