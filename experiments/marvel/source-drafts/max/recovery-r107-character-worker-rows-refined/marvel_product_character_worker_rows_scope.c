#include "marvel_product_character_worker_rows_scope.h"
#include <string.h>
static bool fail(MarvelProductCharacterWorkerRowsScope*s){if(s)s->failed=true;return false;}
static bool same_raw(const TmnxOriginalPadSample*a,const TmnxOriginalPadSample*b){
 return a->scan_epoch==b->scan_epoch&&a->attachment_generation==b->attachment_generation&&a->instance==b->instance&&
    a->port==b->port&&a->attached==b->attached&&a->previous_attached==b->previous_attached&&
    a->current.buttons==b->current.buttons&&a->previous.buttons==b->previous.buttons&&
    !memcmp(a->current.axis,b->current.axis,sizeof a->current.axis)&&!memcmp(a->previous.axis,b->previous.axis,sizeof a->previous.axis);
}
static bool stable(const MarvelProductCharacterWorkerRowsScope*s)
{
 return s&&s->prepared&&!s->failed&&!s->finished&&s->player&&s->receipt&&s->receipt->prepared&&!s->receipt->failed&&
    s->receipt->binding==s->binding&&s->receipt->runtime==s->runtime&&s->receipt->title==s->title&&s->receipt->player==s->player&&
    s->receipt->manager==s->manager&&s->receipt->old_context==s->old_context&&s->receipt->ticket==s->ticket&&s->receipt->visit==s->accepted_visit&&
    s->receipt->player_id==s->player->id&&s->receipt->controller==s->player->controller&&s->receipt->save==s->player->save&&
    s->binding&&s->binding->loader.character_receipt==s->receipt&&s->title&&s->runtime&&s->binding&&s->binding->prepared&&s->binding->bound&&!s->binding->main_only&&
    s->binding->app&&s->binding->app==s->runtime->app&&s->binding->app->handed_off&&s->binding->app->postboot_bound&&
    s->binding->app->globals==s->title->canonical_globals&&s->title->postboot==s->binding&&
    s->runtime->outer&&s->runtime->outer->thread==SDL_ThreadID()&&
    marvel_product_native_title_input_owns_process_row(s->title,s->manager,s->player);
}
static bool raw(const MarvelProductCharacterWorkerRowsScope*,TmnxOriginalPadSample*);
bool marvel_product_character_worker_rows_prepare(MarvelProductCharacterWorkerRowsScope*s,const MarvelProductCharacterWorkerRowsScopeOps*h,
 MarvelProductNativeTitleInput*t,const MarvelProductMissionCharacterReceipt*r,const MarvelProductMissionControllerScope*m,float dt)
{
 if(!s||s->prepared||!h||!h->ctx||!h->owns_actual_retained_accepted_save||!h->owns_actual_tail_complete||!t||!r||!m||!r->runtime||!r->runtime->occurrence||
    !r->runtime->occurrence->tail||!r->runtime->outer||!r->binding||r->binding->loader.character_receipt!=r||r->title!=t||t->mission_scope!=m||
    m->title!=t||m->runtime!=r->runtime||m->binding!=r->binding||m->manager!=r->manager||m->player!=r->player||
    !m->prepared||m->failed||m->opening||m->frame_live||m->rows_live||m->rows_done||!m->pending_launch||m->last_visit!=r->visit||m->last_scan!=r->scan||
    r->runtime->last_input_fixed!=r->visit||r->runtime->source_scan!=r->scan||
    !r->runtime->player_update_inflight||r->runtime->player_rows_inflight||r->runtime->last_player_rows!=r->visit||
    !marvel_product_paris_tick_owns_source_visit(r->runtime->paris,MARVEL_PARIS_PLAYER_TICK,r->runtime->outer->outer,r->visit,dt)||
    r->runtime->occurrence->tail->last_ready_fixed!=r->visit||r->runtime->occurrence->tail->process_ready_online_fixed!=r->visit||
    r->runtime->occurrence->tail->process_ready_online||r->manager->source_requested_save||
    t->source_frame!=r->visit||t->source_tick!=r->visit||t->frame_live||t->ticking||t->controller.frame_active||
    !marvel_product_mission_character_receipt_owns(r))return false;
 MarvelProductPostbootWorkerPlayerObservation o={0};
 if(!marvel_product_postboot_loader_read_character_accepted(&r->binding->loader,r->visit,dt,&o)||!o.accepted_fixed||!o.current_dispatched||
    o.old_context!=r->old_context||o.ticket!=r->ticket)return false;
 *s=(MarvelProductCharacterWorkerRowsScope){.ops=h,.receipt=r,.title=t,.runtime=r->runtime,.binding=r->binding,.manager=r->manager,.player=r->player,
    .old_context=r->old_context,.ticket=r->ticket,.accepted_visit=r->visit,.last_visit=r->visit,.last_scan=r->scan,.prepared=true};
 return stable(s)||fail(s);
}
static bool observation(const MarvelProductCharacterWorkerRowsScope*s,uint64_t v,float dt,MarvelProductPostbootWorkerPlayerObservation*out)
{
 const MarvelProductPostbootLoader*l=&s->binding->loader;
 if(v<=s->accepted_visit)return false;
 if(l->character_postload.visit==v)return marvel_product_postboot_loader_read_character_postload(l,v,dt,out)&&
    out->old_context==s->old_context&&out->ticket==s->ticket&&out->postload&&!out->worker&&!out->pending_fade&&!out->accepted_fixed&&
    !out->current_dispatched&&out->current_context&&out->current_context!=s->old_context&&out->completed_worker==s->receipt->worker&&out->completed_worker;
 bool ok=l->worker?marvel_product_postboot_loader_read_character_worker(l,v,dt,out):
    marvel_product_postboot_loader_read_character_pending(l,v,dt,out);
 return ok&&out->old_context==s->old_context&&out->ticket==s->ticket&&!out->accepted_fixed&&!out->current_dispatched&&!out->postload&&
    ((out->worker&&out->worker==s->receipt->worker&&s->receipt->reset_complete&&!out->pending_fade)||
     (!out->worker&&out->pending_fade&&!s->receipt->reset_complete));
}
static bool raw(const MarvelProductCharacterWorkerRowsScope*s,TmnxOriginalPadSample*out)
{
 const MarvelSourceControllerOwner*c=&s->title->controller;
 return c->native_seat<4&&tmnxOriginalPadRead(c->native_seat,out)&&out->attached&&out->port&&
    out->attachment_generation==c->attachment_generation&&out->scan_epoch==s->runtime->source_scan&&
    same_raw(out,&s->runtime->pads[c->native_seat]);
}
bool marvel_product_character_worker_rows_begin(MarvelProductCharacterWorkerRowsScope*s,uint64_t outer,uint64_t visit,float dt)
{
 if(!stable(s)||s->rows_live||s->rows_done||visit<s->accepted_visit||visit<=s->last_visit||
    !marvel_product_paris_runtime_owns_player_rows(s->runtime,s->manager,outer,visit,dt)||
    !observation(s,visit,dt,&s->observation)||!raw(s,&s->raw))return fail(s);
 if(s->runtime->source_scan<=s->last_scan)return fail(s);
 /* Independent actual durable accepted-save authority before original
    PlayerManager lock. A genuine Character.Reset write request neither
    implies persisted legal acceptance nor makes prior durable receipt fake. */
 s->outer=outer;s->visit=visit;s->dt=dt;s->scan=s->raw.scan_epoch;
 if(!s->ops->owns_actual_retained_accepted_save(s->ops->ctx,s))return fail(s);
 s->rows_live=true;return true;
}
bool marvel_product_character_worker_rows_owns(const MarvelProductCharacterWorkerRowsScope*s,uint64_t manager,uint64_t controller,uint64_t visit)
{
 MarvelProductPostbootWorkerPlayerObservation o={0};TmnxOriginalPadSample p={0};
 return stable(s)&&s->rows_live&&!s->rows_done&&manager==s->manager->id&&controller==s->player->controller&&visit==s->visit&&
    marvel_product_paris_runtime_owns_player_rows(s->runtime,s->manager,s->outer,visit,s->dt)&&
    observation(s,visit,s->dt,&o)&&o.worker==s->observation.worker&&o.pending_fade==s->observation.pending_fade&&
    o.accepted_fixed==s->observation.accepted_fixed&&o.current_dispatched==s->observation.current_dispatched&&
    o.postload==s->observation.postload&&o.current_context==s->observation.current_context&&o.completed_worker==s->observation.completed_worker&&raw(s,&p)&&same_raw(&p,&s->raw);
}
bool marvel_product_character_worker_rows_finish(MarvelProductCharacterWorkerRowsScope*s)
{
 if(!s||!s->manager||!s->player||!s->title||!marvel_product_character_worker_rows_owns(s,s->manager->id,s->player->controller,s->visit)||
    s->title->frame_live||s->title->ticking||s->title->controller.frame_active||
    s->title->source_tick!=s->visit||s->title->controller.last_source_tick!=s->visit||s->title->gameplay.last_tick!=s->visit)return fail(s);
 s->rows_live=false;s->rows_done=true;return true;
}
bool marvel_product_character_worker_rows_owns_tail(const MarvelProductCharacterWorkerRowsScope*s,uint64_t outer,uint64_t visit,float dt)
{
 MarvelProductPostbootWorkerPlayerObservation o={0};
 return stable(s)&&s->rows_done&&!s->rows_live&&outer==s->outer&&visit==s->visit&&dt==s->dt&&
    s->runtime->player_update_inflight&&!s->runtime->player_rows_inflight&&s->runtime->last_player_rows==visit&&
    marvel_product_paris_tick_owns_source_visit(s->runtime->paris,MARVEL_PARIS_PLAYER_TICK,outer,visit,dt)&&
    observation(s,visit,dt,&o)&&o.worker==s->observation.worker&&o.pending_fade==s->observation.pending_fade&&
    o.accepted_fixed==s->observation.accepted_fixed&&o.current_dispatched==s->observation.current_dispatched&&
    o.postload==s->observation.postload&&o.current_context==s->observation.current_context&&o.completed_worker==s->observation.completed_worker;
}
bool marvel_product_character_worker_rows_set_ready(const MarvelProductCharacterWorkerRowsScope*s,const MarvelProductBootContextTailOwner*t,
 MarvelSourcePlayer*p,uint64_t context,MarvelCookedBytes name)
{
 if(!s||!t||p!=s->player||!marvel_product_character_worker_rows_owns_tail(s,s->outer,s->visit,s->dt)||
    !s->runtime->occurrence||t!=s->runtime->occurrence->tail||!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_boot_context_tail_owns_ready_capture(t,p,s->visit,context,name))return false;
 /* Actual original SetReady #10276 writes current captured source
    ContextNameStripped; local NetInfo null skips its packet2 branch. */
 p->source_ready_context=name;return true;
}
bool marvel_product_character_worker_rows_tail_complete(const MarvelProductCharacterWorkerRowsScope*s,const MarvelProductBootContextTailOwner*t)
{
 return s&&t&&s->runtime&&s->runtime->occurrence&&t==s->runtime->occurrence->tail&&
    marvel_product_character_worker_rows_owns_tail(s,s->outer,s->visit,s->dt)&&
    t->players==s->manager&&t->last_ready_fixed==s->visit&&t->process_ready_online_fixed==s->visit&&
    !t->process_ready_online&&!s->manager->source_requested_save;
}
bool marvel_product_character_worker_rows_consume_tail(MarvelProductCharacterWorkerRowsScope*s)
{
 if(!s||!marvel_product_character_worker_rows_owns_tail(s,s->outer,s->visit,s->dt)||
    !s->ops->owns_actual_tail_complete(s->ops->ctx,s))return fail(s);
 s->finished=s->observation.postload==MARVEL_POSTBOOT_PLAYER_FADED_IN;
 s->last_visit=s->visit;s->last_scan=s->scan;s->rows_done=false;s->outer=s->visit=s->scan=0;s->dt=0;
 s->observation=(MarvelProductPostbootWorkerPlayerObservation){0};return true;
}
