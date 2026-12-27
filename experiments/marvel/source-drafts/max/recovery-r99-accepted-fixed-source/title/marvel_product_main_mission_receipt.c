#include "marvel_product_main_mission_receipt.h"
#include <string.h>
bool marvel_product_main_mission_receipt_capture(MarvelProductMainMissionReceipt*r,const MarvelProductMainMissionReceiptOps*h,
 const MarvelProductMainStorySwitch*s,const MarvelProductParisRuntimeOwner*p)
{
 if(!r||r->prepared||!h||!h->ctx||!h->owns_actual_completed_choice||!h->owns_actual_completed_choice_save||
    !s||!s->prepared||s->failed||!s->requested||!s->complete||s->in_visit||s->occurrence||s->prompt_live||
    !s->ticket||!s->visit||s->last_visit!=s->visit||!s->binding||!s->title||!s->flow||!p||!p->outer||
    !p->core||p->app!=s->binding->app||p->last_input_fixed!=s->visit||!p->source_scan||
    !marvel_product_native_outer_owns_fixed(p->outer,s->visit,p->outer->fixed_dt))return false;
 const MarvelProductPostbootRootBinding*b=s->binding;
 const MarvelStage01ProductApplicationOwner*a=b->app;
 const MarvelProductNativeTitleInput*t=s->title;
 if(!a||!a->globals||!a->globals->data||!a->boot||t->canonical_globals!=a->globals)return false;
 const MarvelNYNativeContextOwner*c=a->contexts;
 if(!b->prepared||!b->bound||b->failed||b->main_only||!a->handed_off||!a->postboot_bound||!a->in_context_visit||a->last_context!=s->visit||
    !b->loader.source_inflight||b->loader.last_visit!=s->visit||b->loader.thread||b->loader.worker||
    !c||!c->pending||!c->pending_is_frontend||c->loader_worker||c->pending_ticket!=s->ticket||
    c->pending_target!=MARVEL_NY_NATIVE_MISSION_SELECT||c->current.kind!=MARVEL_NY_NATIVE_MAIN_MENU||c->current.actual_context!=s->context||
    c->pending_frontend.source_visit!=s->visit||!s->flow->request_live||s->flow->requested_ticket!=s->ticket||
    !marvel_frontend_flow_owns_switch(s->flow,&c->current,&c->pending_frontend,s->ticket)||
    !marvel_cooked_string_equals(s->path,"Paris.Game.Menu.MissionSelect, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null"))return false;
 const MarvelStage01NativeBootContextInfo*m=a->boot->registry.current;
 const MarvelSourcePlayerManager*manager=&t->canonical_globals->data->players;
 const MarvelSourcePlayer*player=t->player;
 if(t->postboot!=b||t->canonical_globals!=a->globals||!m||!m->registered||!m->loaded||m->retired||m->id!=s->context||
    !marvel_product_context_state_owns_first_mission_fade(b->loader.state,m->id,m->ticket,s->ticket,m->actual_source_object)||
    !marvel_product_native_title_input_owns_process_row(t,manager,player))return false;
 if(s->from_popup){
    if(s->raw_result!=1||!s->popup||!b->loader.popup_gate_live||a->last_dispatch>=s->visit)return false;
 }else if(b->loader.popup_gate_live||s->popup||s->raw_result||a->last_dispatch!=s->visit||
    s->sample.visit!=s->visit||s->sample.scan_epoch!=p->source_scan||s->sample.controller!=player->controller||
    !s->sample.connected||s->sample.attachment_generation!=t->controller.attachment_generation)return false;
 if(!h->owns_actual_completed_choice(h->ctx,s)||!h->owns_actual_completed_choice_save(h->ctx,t,player))return false;
 *r=(MarvelProductMainMissionReceipt){.binding=b,.runtime=p,.title=t,.manager=manager,.player=player,
   .old_context=s->context,.ticket=s->ticket,.visit=s->visit,.scan=p->source_scan,.player_id=player->id,
   .controller_id=player->controller,.save_id=player->save,.join_token=t->join_token,.from_popup=s->from_popup,.prepared=true};
 return true;
}
bool marvel_product_main_mission_receipt_owns(const MarvelProductMainMissionReceipt*r,const MarvelProductProcessPlayerRoot*root,
 uint64_t old,uint64_t ticket,uint64_t visit)
{
 if(!r||!r->prepared||!root||!root->prepared||!r->runtime||!r->runtime->outer||
    r->runtime->outer->thread!=SDL_ThreadID()||!r->title||!r->manager||!r->player)return false;
 const MarvelProductProcessPlayerRowsScope*s=&root->rows;
 /* Only stable process objects/scalars here. No old Main, Flow, tree,
    ContextInfo, source request path or worker-owned registry access. */
 return old==r->old_context&&ticket==r->ticket&&visit==r->visit&&old&&ticket&&visit&&
    s->binding==r->binding&&s->runtime==r->runtime&&s->title==r->title&&s->manager==r->manager&&s->player==r->player&&
    s->old_context==old&&s->ticket==ticket&&s->accepted_visit==visit&&s->accepted_from_popup==r->from_popup&&
    s->accepted_raw.scan_epoch==r->scan&&s->last_scan>=r->scan&&
    r->player->id==r->player_id&&r->player->controller==r->controller_id&&r->player->save==r->save_id&&
    r->title->join_token==r->join_token&&marvel_product_native_title_input_owns_process_row(r->title,r->manager,r->player);
}
