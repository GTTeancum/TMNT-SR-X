#include "marvel_product_mission_controller_scope.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelProductMissionControllerScope*s){if(s)s->failed=true;return false;}
static bool same(const TmnxOriginalPadSample*a,const TmnxOriginalPadSample*b)
{return a->scan_epoch==b->scan_epoch&&a->attachment_generation==b->attachment_generation&&a->instance==b->instance&&
 a->port==b->port&&a->attached==b->attached&&a->previous_attached==b->previous_attached&&a->current.buttons==b->current.buttons&&
 a->previous.buttons==b->previous.buttons&&!memcmp(a->current.axis,b->current.axis,sizeof a->current.axis)&&!memcmp(a->previous.axis,b->previous.axis,sizeof a->previous.axis);}
static bool same_sample(const MarvelSourceMenuButtonSample*a,const MarvelSourceMenuButtonSample*b)
{return a->visit==b->visit&&a->controller==b->controller&&a->scan_epoch==b->scan_epoch&&a->attachment_generation==b->attachment_generation&&
 a->current==b->current&&a->previous==b->previous&&a->connected==b->connected&&a->previous_connected==b->previous_connected&&a->swap_accept_cancel==b->swap_accept_cancel;}
static bool stable(const MarvelProductMissionControllerScope*s)
{
 return s&&s->prepared&&!s->failed&&s->ops&&s->title&&s->idle&&s->idle->attached&&!s->idle->failed&&s->binding&&s->binding->bound&&!s->binding->main_only&&
    s->runtime&&s->runtime->app==s->binding->app&&s->runtime->outer&&s->runtime->outer->thread==SDL_ThreadID()&&
    s->binding->app->globals==s->title->canonical_globals&&s->title->postboot==s->binding&&
    marvel_product_native_title_input_owns_process_row(s->title,s->manager,s->player);
}
static bool raw(const MarvelProductMissionControllerScope*s,TmnxOriginalPadSample*out)
{
 const MarvelSourceControllerOwner*c=&s->title->controller;
 return c->native_seat<4&&tmnxOriginalPadRead(c->native_seat,out)&&out->attached&&out->port&&
    out->attachment_generation==c->attachment_generation&&out->scan_epoch==s->runtime->source_scan&&same(out,&s->runtime->pads[c->native_seat]);
}
static bool launch(const MarvelProductMissionControllerScope*s)
{
 const MarvelProductMissionIdleOwner*i=s->idle;const MarvelProductMissionLaunch*l=i->launch;
 const MarvelSourceMenuButtonSample*a=&i->accept_sample,*b=&l->sample;
 const MarvelNYNativeContextOwner*c=s->binding->app->contexts;
 return l->complete&&l->requested&&!l->in_accept&&!l->failed&&i->last_accept==s->visit&&l->visit==s->visit&&l->context==s->context&&
    l->ticket==c->pending_ticket&&c->pending_is_frontend&&c->pending_target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&
    c->pending_frontend.source_context==s->context&&c->pending_frontend.source_visit==s->visit&&i->flow->request_live&&
    i->flow->requested_ticket==l->ticket&&i->message->sent&&!i->message->live&&i->message->last_mode==1&&i->message->last_visit==s->visit&&
    a->visit==s->visit&&a->controller==s->player->controller&&a->connected&&a->scan_epoch==s->scan&&a->attachment_generation==s->raw.attachment_generation&&
    b->visit==a->visit&&b->controller==a->controller&&b->scan_epoch==a->scan_epoch&&b->attachment_generation==a->attachment_generation&&
    b->current==a->current&&b->previous==a->previous&&b->connected==a->connected&&b->previous_connected==a->previous_connected&&b->swap_accept_cancel==a->swap_accept_cancel&&
    s->sample_bound&&same_sample(a,&s->sample)&&
    s->ops->owns_actual_completed_launch(s->ops->ctx,s);
}
static bool current(const MarvelProductMissionControllerScope*s,bool pending)
{
 if(!stable(s))return false;
 const MarvelProductPostbootFrontend*f=s->idle->map->init->frontend;const MarvelProductPostbootLoader*l=&s->binding->loader;
 const MarvelNYNativeContextOwner*c=s->binding->app->contexts;MarvelProductPostbootRegistrySnapshot x={0};
 if(!f||!f->focused||!f->entered||!c||c->loader_worker||l->thread||l->worker||l->main_thread!=SDL_ThreadID()||
    !marvel_product_postboot_registry_read(&s->binding->registry,&x)||!x.loaded||x.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||
    x.source.context!=s->context||x.source.ticket!=s->ticket||x.source.actual_source_object!=f||x.source.worker||x.source.exiting||
    f->menu.controller!=s->player->controller)return false;
 return pending?c->pending&&x.source.loading_state==0&&launch(s):!c->pending&&(x.source.loading_state==4||x.source.loading_state==5);
}
bool marvel_product_mission_controller_prepare(MarvelProductMissionControllerScope*s,MarvelProductNativeTitleInput*t,MarvelProductMissionIdleOwner*i,const MarvelProductParisRuntimeOwner*r,const MarvelProductMissionControllerOps*h)
{
 if(!s||s->prepared||!t||!i||!i->attached||!i->map||!i->map->init||!i->map->init->frontend||!r||!h||!h->ctx||
    !h->owns_actual_persisted_player||!h->owns_actual_context_phase||!h->owns_actual_completed_launch||!h->owns_actual_tail_complete||
    !t->canonical_globals||!t->canonical_globals->data)return false;
 MarvelProductPostbootFrontend*f=i->map->init->frontend;
 if(!f->info)return false;
 *s=(MarvelProductMissionControllerScope){.ops=h,.title=t,.idle=i,.runtime=r,.binding=f->binding,
    .manager=&t->canonical_globals->data->players,.player=t->player,.context=f->info->context,.ticket=f->info->ticket,.prepared=true};
 return current(s,false)&&h->owns_actual_persisted_player(h->ctx,s)||fail(s);
}
static bool context_phase(const MarvelProductMissionControllerScope*s)
{
 const MarvelStage01ProductApplicationOwner*a=s->binding->app;const MarvelProductPostbootLoader*l=&s->binding->loader;
 return a->in_context_visit&&a->last_context==s->visit&&a->last_dispatch==s->visit&&l->source_inflight&&l->last_visit==s->visit&&
    marvel_product_native_outer_owns_fixed(s->runtime->outer,s->visit,s->dt)&&s->ops->owns_actual_context_phase(s->ops->ctx,s);
}
bool marvel_product_mission_controller_begin(MarvelProductMissionControllerScope*s,uint64_t v,float dt)
{
 if(!current(s,false)||s->opening||s->frame_live||s->rows_live||s->rows_done||!v||v<=s->last_visit||!isfinite(dt)||dt<0||
    s->runtime->last_input_fixed!=v||s->runtime->source_scan<=s->last_scan||!raw(s,&s->raw))return fail(s);
 s->outer=s->runtime->outer->outer;s->visit=v;s->dt=dt;s->scan=s->raw.scan_epoch;s->pending_launch=false;s->sample_bound=false;
 if(!context_phase(s)||!s->ops->owns_actual_persisted_player(s->ops->ctx,s))return fail(s);
 s->opening=true;s->frame_live=true;return true;
}
bool marvel_product_mission_controller_owns_frame(const MarvelProductMissionControllerScope*s,uint64_t c,uint64_t v)
{
 if(!stable(s)||!s->frame_live||s->rows_done||c!=s->context||v!=s->visit)return false;
 const MarvelSourceControllerOwner*t=&s->title->controller;TmnxOriginalPadSample p={0};
 bool pending=s->binding->app->contexts->pending;
 if(!current(s,pending)||!raw(s,&p)||!same(&p,&s->raw))return false;
 if(s->rows_live)return !s->opening&&marvel_product_paris_runtime_owns_player_rows(s->runtime,s->manager,s->outer,v,s->dt)&&
    t->frame_active&&!t->player_tick_manager&&t->context==c&&t->visit==v&&t->input.live&&s->sample_bound&&same(&t->input.raw,&s->raw)&&same_sample(&t->input.sample,&s->sample);
 if(!context_phase(s))return false;
 /* During original begin, owns_context_visit precedes Controller fields
    and InputManager sample capture; actual captured visit is rechecked
    after successful begin by direct native adapter. */
 return s->opening?!pending:(t->frame_active&&!t->player_tick_manager&&t->context==c&&t->visit==v&&t->input.live&&s->sample_bound&&same(&t->input.raw,&s->raw)&&same_sample(&t->input.sample,&s->sample));
}
bool marvel_product_mission_controller_begin_rows(MarvelProductMissionControllerScope*s,uint64_t o,uint64_t v,float dt)
{
 if(!stable(s)||s->opening||!s->frame_live||s->rows_live||s->rows_done||o!=s->outer||v!=s->visit||dt!=s->dt||
    s->binding->app->in_context_visit||s->binding->loader.source_inflight||!marvel_product_paris_runtime_owns_player_rows(s->runtime,s->manager,o,v,dt))return fail(s);
 s->pending_launch=s->binding->app->contexts->pending;
 if(s->pending_launch){
    MarvelProductPostbootWorkerPlayerObservation z={0};
    if(!marvel_product_postboot_loader_read_character_accepted(&s->binding->loader,v,dt,&z)||
       z.old_context!=s->context||z.ticket!=s->idle->launch->ticket)return fail(s);
 }
 if(!current(s,s->pending_launch)||!s->ops->owns_actual_persisted_player(s->ops->ctx,s))return fail(s);
 s->rows_live=true;return marvel_product_mission_controller_owns_frame(s,s->context,v)||fail(s);
}
bool marvel_product_mission_controller_finish_rows(MarvelProductMissionControllerScope*s)
{
 if(!stable(s)||!s->rows_live||!s->frame_live||s->opening||s->rows_done||
    !marvel_product_paris_runtime_owns_player_rows(s->runtime,s->manager,s->outer,s->visit,s->dt)||
    !current(s,s->pending_launch)||s->title->frame_live||s->title->ticking||s->title->controller.frame_active||
    s->title->source_tick!=s->visit||s->title->controller.last_source_tick!=s->visit||s->title->gameplay.last_tick!=s->visit)return fail(s);
 s->rows_live=false;s->frame_live=false;s->rows_done=true;return true;
}
bool marvel_product_mission_controller_owns_tail(const MarvelProductMissionControllerScope*s,uint64_t o,uint64_t v,float dt)
{
 return stable(s)&&s->rows_done&&!s->rows_live&&!s->frame_live&&o==s->outer&&v==s->visit&&dt==s->dt&&
    s->runtime->player_update_inflight&&!s->runtime->player_rows_inflight&&s->runtime->last_player_rows==v&&
    marvel_product_paris_tick_owns_source_visit(s->runtime->paris,MARVEL_PARIS_PLAYER_TICK,o,v,dt)&&current(s,s->pending_launch);
}
bool marvel_product_mission_controller_set_ready(const MarvelProductMissionControllerScope*s,const MarvelProductBootContextTailOwner*t,MarvelSourcePlayer*p,uint64_t c,MarvelCookedBytes name)
{
 if(!s||!t||p!=s->player||!marvel_product_mission_controller_owns_tail(s,s->outer,s->visit,s->dt)||!s->runtime->occurrence||
    t!=s->runtime->occurrence->tail||!p->source_net_info_assigned||p->source_net_info||
    !marvel_product_boot_context_tail_owns_ready_capture(t,p,s->visit,c,name)||c!=s->context)return false;
 p->source_ready_context=name;return true;
}
bool marvel_product_mission_controller_consume_tail(MarvelProductMissionControllerScope*s,const MarvelProductBootContextTailOwner*t)
{
 if(!s||!t||!marvel_product_mission_controller_owns_tail(s,s->outer,s->visit,s->dt)||!s->runtime->occurrence||t!=s->runtime->occurrence->tail||
    t->players!=s->manager||t->last_ready_fixed!=s->visit||t->process_ready_online_fixed!=s->visit||t->process_ready_online||
    s->manager->source_requested_save||!s->ops->owns_actual_tail_complete(s->ops->ctx,s))return fail(s);
 s->last_visit=s->visit;s->last_scan=s->scan;s->rows_done=false;s->outer=s->visit=s->scan=0;s->dt=0;return true;
}
