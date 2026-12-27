#!/usr/bin/env python3
import sys,hashlib
from pathlib import Path
p,q,out=map(Path,sys.argv[1:4]);assert not out.exists();out.mkdir(parents=True)
h=(p/'marvel_product_process_player_rows_scope.h').read_text();c=(q/'marvel_product_process_player_rows_scope.c').read_text()
def r(s,a,b,n=1):
 assert s.count(a)==n,(a,s.count(a));return s.replace(a,b)
h=r(h,' TmnxOriginalPadSample raw;',' TmnxOriginalPadSample raw,accepted_raw;')
h=r(h,' bool prepared,rows_live,rows_done,failed;',' bool prepared,rows_live,rows_done,failed,accepted_from_popup;')
c=r(c,'bool marvel_product_process_player_rows_prepare(','''static bool raw(const MarvelProductProcessPlayerRowsScope*,TmnxOriginalPadSample*);
static bool accepted_context_frame(const MarvelProductProcessPlayerRowsScope*s)
{
 const MarvelProductNativeTitleInput*t=s->title;
 const MarvelSourceControllerOwner*c=&t->controller;
 return t->frame_live&&!t->ticking&&t->source_frame==s->accepted_visit&&t->source_tick<s->accepted_visit&&
    c->frame_active&&!c->player_tick_manager&&c->visit==s->accepted_visit&&c->context==s->old_context&&
    c->last_source_tick<s->accepted_visit&&t->gameplay.last_tick<s->accepted_visit&&c->input.live&&
    c->input.active.visit==s->accepted_visit&&c->input.active.source_context==s->old_context&&!c->input.active.source_player_manager&&
    c->input.active.controller==c->id&&same_raw(&c->input.raw,&s->accepted_raw);
}
bool marvel_product_process_player_rows_prepare(''')
a=c.index('    r->last_input_fixed!=accepted||!r->source_scan||b->loader.thread||b->loader.worker)return false;')
z=c.index(' return (stable(s)&&h->owns_actual_accepted_request(h->ctx,s))||fail(s);',a)+len(' return (stable(s)&&h->owns_actual_accepted_request(h->ctx,s))||fail(s);')
c=c[:a]+'''    !r->outer||!b->app||!b->app->in_context_visit||b->app->last_context!=accepted||
    !b->loader.source_inflight||b->loader.last_visit!=accepted||b->loader.thread||b->loader.worker||
    !marvel_product_native_outer_owns_fixed(r->outer,accepted,r->outer->fixed_dt)||
    r->last_input_fixed!=accepted||!r->source_scan||
    (b->loader.popup_gate_live?b->app->last_dispatch>=accepted:b->app->last_dispatch!=accepted))return false;
 *s=(MarvelProductProcessPlayerRowsScope){.ops=h,.title=t,.runtime=r,.binding=b,.manager=&t->canonical_globals->data->players,.player=t->player,
    .old_context=old,.ticket=ticket,.accepted_visit=accepted,.last_scan=r->source_scan,.prepared=true,.accepted_from_popup=b->loader.popup_gate_live};
 /* Retain the exact already-open Context/Popup frame, not another scan
    or a replacement PlayerManager frame on the accepting fixed visit. */
 return (stable(s)&&raw(s,&s->accepted_raw)&&accepted_context_frame(s)&&h->owns_actual_accepted_request(h->ctx,s))||fail(s);'''+c[z:]
a=c.index(' bool ok=l->thread?',c.index('static bool observation('));z=c.index('\n}',a)
c=c[:a]+''' if(v==s->accepted_visit)return marvel_product_postboot_loader_read_accepted_player(l,v,dt,out)&&
    out->old_context==s->old_context&&out->ticket==s->ticket&&out->accepted_fixed&&!out->pending_fade&&!out->worker&&
    out->current_dispatched!=s->accepted_from_popup;
 bool ok=l->thread?marvel_product_postboot_loader_read_worker_player(l,v,dt,out):
    marvel_product_postboot_loader_read_pending_player(l,v,dt,out);
 return ok&&out->old_context==s->old_context&&out->ticket==s->ticket&&!out->accepted_fixed&&!out->current_dispatched&&
    ((out->worker&&!out->pending_fade)||(!out->worker&&out->pending_fade));'''+c[z:]
a=c.index(' if(!stable(s)||s->rows_live||s->rows_done||visit<=s->accepted_visit||visit<=s->last_visit||')
end='    s->runtime->source_scan<=s->last_scan||!observation(s,visit,dt,&s->observation)||!raw(s,&s->raw))return fail(s);'
z=c.index(end,a)+len(end)
c=c[:a]+''' if(!stable(s)||s->rows_live||s->rows_done||visit<s->accepted_visit||visit<=s->last_visit||
    !marvel_product_paris_runtime_owns_player_rows(s->runtime,s->manager,outer,visit,dt)||
    !observation(s,visit,dt,&s->observation)||!raw(s,&s->raw))return fail(s);
 if(visit==s->accepted_visit){
    if(s->last_visit||s->runtime->source_scan!=s->last_scan||!same_raw(&s->raw,&s->accepted_raw)||
       !accepted_context_frame(s))return fail(s);
 }else if(s->runtime->source_scan<=s->last_scan)return fail(s);'''+c[z:]
c=r(c,' if(!s->ops->owns_actual_persisted_player(s->ops->ctx,s))return fail(s);',' if(!s->ops->owns_actual_accepted_request(s->ops->ctx,s)||!s->ops->owns_actual_persisted_player(s->ops->ctx,s))return fail(s);')
key='o.worker==s->observation.worker&&o.pending_fade==s->observation.pending_fade'
c=r(c,key,key+'&&\n    o.accepted_fixed==s->observation.accepted_fixed&&o.current_dispatched==s->observation.current_dispatched',2)
for n,s,e in [('marvel_product_process_player_rows_scope.h',h,'0537a0df89adba5c983e588e5b757b9a369b0f121f5db3cd0d64ff74708911a1'),('marvel_product_process_player_rows_scope.c',c,'36838e1d7700b6d78eda6be30b08ca8e9da5ed3c771c85ed3b89320ad2b8e858')]:
 b=s.encode();assert hashlib.sha256(b).hexdigest()==e,(n,hashlib.sha256(b).hexdigest());(out/n).write_bytes(b)
