#include "marvel_product_process_player_rows_scope.h"
#include <string.h>
static bool fail(MarvelProductProcessPlayerRowsScope*s){if(s)s->failed=true;return false;}
static bool same_raw(const TmnxOriginalPadSample*a,const TmnxOriginalPadSample*b){
 return a->scan_epoch==b->scan_epoch&&a->attachment_generation==b->attachment_generation&&a->instance==b->instance&&
    a->port==b->port&&a->attached==b->attached&&a->previous_attached==b->previous_attached&&
    a->current.buttons==b->current.buttons&&a->previous.buttons==b->previous.buttons&&
    !memcmp(a->current.axis,b->current.axis,sizeof a->current.axis)&&!memcmp(a->previous.axis,b->previous.axis,sizeof a->previous.axis);
}
static bool stable(const MarvelProductProcessPlayerRowsScope*s)
{
 return s&&s->prepared&&!s->failed&&s->title&&s->runtime&&s->binding&&s->binding->prepared&&s->binding->bound&&!s->binding->main_only&&
    s->binding->app&&s->binding->app==s->runtime->app&&s->binding->app->handed_off&&s->binding->app->postboot_bound&&
    s->binding->app->globals==s->title->canonical_globals&&s->title->postboot==s->binding&&
    s->runtime->outer&&s->runtime->outer->thread==SDL_ThreadID()&&
    marvel_product_native_title_input_owns_process_row(s->title,s->manager,s->player);
}
static bool raw(const MarvelProductProcessPlayerRowsScope*,TmnxOriginalPadSample*);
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
bool marvel_product_process_player_rows_prepare(MarvelProductProcessPlayerRowsScope*s,const MarvelProductProcessPlayerRowsScopeOps*h,
 MarvelProductNativeTitleInput*t,const MarvelProductParisRuntimeOwner*r,const MarvelProductPostbootRootBinding*b,uint64_t old,uint64_t ticket,uint64_t accepted)
{
 if(!s||s->prepared||!h||!h->ctx||!h->owns_actual_accepted_request||!h->owns_actual_persisted_player||!h->owns_actual_tail_complete||
    !t||!t->canonical_globals||!t->canonical_globals->data||!r||!b||!old||old!=t->context||!ticket||!accepted||
    !r->outer||!b->app||!b->app->in_context_visit||b->app->last_context!=accepted||
    !b->loader.source_inflight||b->loader.last_visit!=accepted||b->loader.thread||b->loader.worker||
    !marvel_product_native_outer_owns_fixed(r->outer,accepted,r->outer->fixed_dt)||
    r->last_input_fixed!=accepted||!r->source_scan||
    (b->loader.popup_gate_live?b->app->last_dispatch>=accepted:b->app->last_dispatch!=accepted))return false;
 *s=(MarvelProductProcessPlayerRowsScope){.ops=h,.title=t,.runtime=r,.binding=b,.manager=&t->canonical_globals->data->players,.player=t->player,
    .old_context=old,.ticket=ticket,.accepted_visit=accepted,.last_scan=r->source_scan,.prepared=true,.accepted_from_popup=b->loader.popup_gate_live};
 /* Retain the exact already-open Context/Popup frame, not another scan
    or a replacement PlayerManager frame on the accepting fixed visit. */
 return (stable(s)&&raw(s,&s->accepted_raw)&&accepted_context_frame(s)&&h->owns_actual_accepted_request(h->ctx,s))||fail(s);
}
static bool observation(const MarvelProductProcessPlayerRowsScope*s,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 const MarvelProductPostbootLoader*l=&s->binding->loader;
 if(v==s->accepted_visit)return marvel_product_postboot_loader_read_accepted_player(l,v,dt,out)&&
    out->old_context==s->old_context&&out->ticket==s->ticket&&out->accepted_fixed&&!out->pending_fade&&!out->worker&&
    out->current_dispatched!=s->accepted_from_popup;
 if(l->postload_player_observation.visit==v)return marvel_product_postboot_loader_read_postload_player(l,v,dt,out)&&
    out->old_context==s->old_context&&out->ticket==s->ticket&&out->postload&&!out->worker&&!out->pending_fade&&!out->accepted_fixed&&
    !out->current_dispatched&&out->current_context&&out->current_context!=s->old_context&&out->completed_worker;
 bool ok=l->worker?marvel_product_postboot_loader_read_worker_player(l,v,dt,out):
    marvel_product_postboot_loader_read_pending_player(l,v,dt,out);
 return ok&&out->old_context==s->old_context&&out->ticket==s->ticket&&!out->accepted_fixed&&!out->current_dispatched&&!out->postload&&
    ((out->worker&&!out->pending_fade)||(!out->worker&&out->pending_fade));
}
static bool raw(const MarvelProductProcessPlayerRowsScope*s,TmnxOriginalPadSample*out)
{
 const MarvelSourceControllerOwner*c=&s->title->controller;
 return c->native_seat<4&&tmnxOriginalPadRead(c->native_seat,out)&&out->attached&&out->port&&
    out->attachment_generation==c->attachment_generation&&out->scan_epoch==s->runtime->source_scan&&
    same_raw(out,&s->runtime->pads[c->native_seat]);
}
bool marvel_product_process_player_rows_begin(MarvelProductProcessPlayerRowsScope*s,uint64_t outer,uint64_t visit,float dt)
{
 if(!stable(s)||s->rows_live||s->rows_done||visit<s->accepted_visit||visit<=s->last_visit||
    !marvel_product_paris_runtime_owns_player_rows(s->runtime,s->manager,outer,visit,dt)||
    !observation(s,visit,dt,&s->observation)||!raw(s,&s->raw))return fail(s);
 if(visit==s->accepted_visit){
    if(s->last_visit||s->runtime->source_scan!=s->last_scan||!same_raw(&s->raw,&s->accepted_raw)||
       !accepted_context_frame(s))return fail(s);
 }else if(s->runtime->source_scan<=s->last_scan)return fail(s);
 /* Actual same persisted Save authorization before original player lock.
    Subsequent in-lock callbacks use this retained source visit only. */
 s->outer=outer;s->visit=visit;s->dt=dt;s->scan=s->raw.scan_epoch;
 if(!s->ops->owns_actual_accepted_request(s->ops->ctx,s)||!s->ops->owns_actual_persisted_player(s->ops->ctx,s))return fail(s);
 s->rows_live=true;return true;
}
bool marvel_product_process_player_rows_owns(const MarvelProductProcessPlayerRowsScope*s,uint64_t manager,uint64_t controller,uint64_t visit)
{
 MarvelProductPostbootWorkerPlayerObservation o={0};TmnxOriginalPadSample p={0};
 return stable(s)&&s->rows_live&&!s->rows_done&&manager==s->manager->id&&controller==s->player->controller&&visit==s->visit&&
    marvel_product_paris_runtime_owns_player_rows(s->runtime,s->manager,s->outer,visit,s->dt)&&
    observation(s,visit,s->dt,&o)&&o.worker==s->observation.worker&&o.pending_fade==s->observation.pending_fade&&
    o.accepted_fixed==s->observation.accepted_fixed&&o.current_dispatched==s->observation.current_dispatched&&
    o.postload==s->observation.postload&&o.current_context==s->observation.current_context&&o.completed_worker==s->observation.completed_worker&&raw(s,&p)&&same_raw(&p,&s->raw);
}
bool marvel_product_process_player_rows_finish(MarvelProductProcessPlayerRowsScope*s)
{
 if(!s||!s->manager||!s->player||!s->title||!marvel_product_process_player_rows_owns(s,s->manager->id,s->player->controller,s->visit)||
    s->title->frame_live||s->title->ticking||s->title->controller.frame_active||
    s->title->source_tick!=s->visit||s->title->controller.last_source_tick!=s->visit||s->title->gameplay.last_tick!=s->visit)return fail(s);
 s->rows_live=false;s->rows_done=true;return true;
}
bool marvel_product_process_player_rows_owns_tail(const MarvelProductProcessPlayerRowsScope*s,uint64_t outer,uint64_t visit,float dt)
{
 MarvelProductPostbootWorkerPlayerObservation o={0};
 return stable(s)&&s->rows_done&&!s->rows_live&&outer==s->outer&&visit==s->visit&&dt==s->dt&&
    s->runtime->player_update_inflight&&!s->runtime->player_rows_inflight&&s->runtime->last_player_rows==visit&&
    marvel_product_paris_tick_owns_source_visit(s->runtime->paris,MARVEL_PARIS_PLAYER_TICK,outer,visit,dt)&&
    observation(s,visit,dt,&o)&&o.worker==s->observation.worker&&o.pending_fade==s->observation.pending_fade&&
    o.accepted_fixed==s->observation.accepted_fixed&&o.current_dispatched==s->observation.current_dispatched&&
    o.postload==s->observation.postload&&o.current_context==s->observation.current_context&&o.completed_worker==s->observation.completed_worker;
}
bool marvel_product_process_player_rows_set_ready(const MarvelProductProcessPlayerRowsScope*s,const MarvelProductBootContextTailOwner*t,
 MarvelSourcePlayer*p,uint64_t context,MarvelCookedBytes name)
{
 if(!s||!t||p!=s->player||!marvel_product_process_player_rows_owns_tail(s,s->outer,s->visit,s->dt)||
    !s->runtime->occurrence||t!=s->runtime->occurrence->tail||!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_boot_context_tail_owns_ready_capture(t,p,s->visit,context,name))return false;
 /* Actual original SetReady #10276 writes current captured source
    ContextNameStripped; local NetInfo null skips its packet2 branch. */
 p->source_ready_context=name;return true;
}
bool marvel_product_process_player_rows_tail_complete(const MarvelProductProcessPlayerRowsScope*s,const MarvelProductBootContextTailOwner*t)
{
 return s&&t&&s->runtime&&s->runtime->occurrence&&t==s->runtime->occurrence->tail&&
    marvel_product_process_player_rows_owns_tail(s,s->outer,s->visit,s->dt)&&
    t->players==s->manager&&t->last_ready_fixed==s->visit&&t->process_ready_online_fixed==s->visit&&
    !t->process_ready_online&&!s->manager->source_requested_save;
}
bool marvel_product_process_player_rows_consume_tail(MarvelProductProcessPlayerRowsScope*s)
{
 if(!s||!marvel_product_process_player_rows_owns_tail(s,s->outer,s->visit,s->dt)||
    !s->ops->owns_actual_tail_complete(s->ops->ctx,s))return fail(s);
 s->last_visit=s->visit;s->last_scan=s->scan;s->rows_done=false;s->outer=s->visit=s->scan=0;s->dt=0;
 s->observation=(MarvelProductPostbootWorkerPlayerObservation){0};return true;
}
