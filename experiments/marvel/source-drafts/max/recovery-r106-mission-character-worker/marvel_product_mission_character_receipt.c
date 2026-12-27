#include "marvel_product_mission_character_receipt.h"
#include "marvel_product_boot_shared_identity.h"
#include <string.h>
static const char character_path[]="Paris.Game.Menu.CharacterSelect, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null";
static bool fail(MarvelProductMissionCharacterReceipt*r){if(r)r->failed=true;return false;}
static bool stable(const MarvelProductMissionCharacterReceipt*r)
{
 return r&&r->prepared&&!r->failed&&r->ops&&r->binding&&r->binding->bound&&!r->binding->main_only&&r->runtime&&r->runtime->app==r->binding->app&&
    r->title&&r->title->canonical_globals==r->binding->app->globals&&r->title->postboot==r->binding&&r->manager&&r->player&&r->stage&&
    r->binding->app->globals->data->current_stage==r->stage&&r->old_context&&r->old_ticket&&r->ticket&&r->visit&&r->scan&&r->path_size==sizeof character_path-1&&
    !memcmp(r->path,character_path,sizeof character_path-1);
}
bool marvel_product_mission_character_receipt_owns(const MarvelProductMissionCharacterReceipt*r)
{
 return stable(r)&&r->runtime->outer&&r->runtime->outer->thread==SDL_ThreadID()&&
    r->player->id==r->player_id&&r->player->controller==r->controller&&r->player->save==r->save&&r->title->join_token==r->join&&
    marvel_product_native_title_input_owns_process_row(r->title,r->manager,r->player)&&
    r->ops->owns_actual_persisted_player(r->ops->ctx,r->title,r->player);
}
bool marvel_product_mission_character_receipt_capture(MarvelProductMissionCharacterReceipt*r,const MarvelProductMissionCharacterReceiptOps*h,const MarvelProductMissionLateTail*late)
{
 if(!r||r->prepared||!h||!h->ctx||!h->owns_actual_completed_source||!h->owns_actual_persisted_player||
    !late||!late->controller||!marvel_product_mission_late_tail_owns_completed(late,late->visit))return false;
 const MarvelProductMissionControllerScope*s=late->controller;const MarvelProductMissionIdleOwner*i=s->idle;
 const MarvelProductMissionLaunch*l=i->launch;const MarvelProductPostbootRootBinding*b=s->binding;
 const MarvelStage01ProductApplicationOwner*a=b->app;const MarvelNYNativeContextOwner*c=a->contexts;
 const MarvelProductPostbootFrontend*f=i->map->init->frontend;
 if(!s->sample_bound||!l->complete||!l->requested||l->in_accept||l->failed||!l->stage||l->stage!=i->map->current->stage||
    !c||!c->pending||!c->pending_is_frontend||c->pending_ticket!=l->ticket||c->pending_target!=MARVEL_NY_NATIVE_CHARACTER_SELECT||
    c->pending_frontend.source_context!=s->context||c->pending_frontend.source_visit!=s->visit||!i->flow->request_live||
    !marvel_frontend_flow_owns_switch(i->flow,&c->current,&c->pending_frontend,l->ticket)||!f||!f->info||
    !marvel_cooked_string_equals(l->requested_path,character_path)||l->requested_path.size>=sizeof r->path||
    !marvel_product_context_state_owns_mission_character_fade(b->loader.state,s->context,s->ticket,l->ticket,f)||
    !h->owns_actual_completed_source(h->ctx,late)||!h->owns_actual_persisted_player(h->ctx,s->title,s->player))return false;
 *r=(MarvelProductMissionCharacterReceipt){.ops=h,.binding=b,.runtime=s->runtime,.title=s->title,.manager=s->manager,.player=(MarvelSourcePlayer*)s->player,
    .stage=l->stage,.preworker_object=f,.old_context=s->context,.old_ticket=s->ticket,.ticket=l->ticket,.visit=s->visit,.scan=s->scan,
    .player_id=s->player->id,.controller=s->player->controller,.save=s->player->save,.join=s->title->join_token,.path_size=l->requested_path.size,.prepared=true};
 memcpy(r->path,l->requested_path.data,r->path_size);
 return marvel_product_mission_character_receipt_owns(r)||fail(r);
}
static bool reset_scope(const MarvelProductMissionCharacterReceipt*r)
{
 if(!stable(r)||r->reset_complete||!r->preworker_object||!r->reset_visit||r->reset_visit<=r->visit)return false;
 const MarvelProductPostbootLoader*l=&r->binding->loader;
 const MarvelStage01ProductApplicationOwner*a=r->binding->app;const MarvelNYNativeContextOwner*c=a->contexts;
 return l->before_load_live&&l->source_inflight&&l->main_thread==SDL_ThreadID()&&!l->thread&&!l->worker&&
    !SDL_AtomicGet((SDL_atomic_t*)&l->status)&&l->before_load_ticket==r->ticket&&l->before_load_worker&&l->last_visit==r->reset_visit&&
    a->in_context_visit&&a->last_context==r->reset_visit&&a->last_dispatch<r->reset_visit&&c&&c->pending&&c->pending_is_frontend&&
    c->pending_target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&c->pending_ticket==r->ticket&&c->current.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
    c->current.actual_context==r->old_context&&c->pending_frontend.source_context==r->old_context&&c->pending_frontend.source_visit==r->visit&&
    c->loader_worker==l->before_load_worker&&c->loader_ticket==r->ticket&&c->loader_target==MARVEL_NY_NATIVE_CHARACTER_SELECT&&
    c->loader_old.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&c->loader_old.actual_context==r->old_context&&
    marvel_product_context_state_owns_mission_character_fade(l->state,r->old_context,r->old_ticket,r->ticket,r->preworker_object);
}
bool marvel_product_mission_character_owns_reset_getter(const MarvelProductMissionCharacterReceipt*r)
{return reset_scope(r)&&(r->reset_phase==1||r->reset_phase==2);}
bool marvel_product_mission_character_owns_reset_packet(const MarvelProductMissionCharacterReceipt*r,uint64_t manager,uint64_t visit,unsigned packet,const void*payload,bool reliable,const void*recipient)
{
 if(!reset_scope(r)||r->reset_phase!=3||r->reset_visit!=visit||packet!=2||payload||!reliable||recipient)return false;
 const MarvelProductGlobalServices*g=r->binding->app->globals;
 return g->local&&g->local->network&&g->local->network->manager==manager;
}
bool marvel_product_mission_character_reset_ready(MarvelProductMissionCharacterReceipt*r,const MarvelNYNativeCurrentContext*old,MarvelNYNativeContextKind target,uint64_t ticket)
{
 if(!marvel_product_mission_character_receipt_owns(r)||r->reset_phase||r->reset_complete||r->reset_visit||r->worker||!old||
    old->kind!=MARVEL_NY_NATIVE_MISSION_SELECT||old->actual_context!=r->old_context||target!=MARVEL_NY_NATIVE_CHARACTER_SELECT||ticket!=r->ticket)return fail(r);
 r->reset_visit=r->runtime->outer->fixed;
 if(!reset_scope(r)||!marvel_product_native_outer_owns_fixed(r->runtime->outer,r->reset_visit,r->runtime->outer->fixed_dt))return fail(r);
 MarvelProductGlobalServices*g=r->binding->app->globals;
 MarvelProductLocalNetwork*n=g->local?g->local->network:NULL;
 if(!n||!marvel_product_local_network_boot_ready(n)||n->engine.data!=g->data->engine_source.data||n->engine.size!=g->data->engine_source.size)return fail(r);
 /* #20091 CharacterSelect target is NOT Stage: skips StageData.Init.
    Original PlayerManager.Singleton then #10327 independent Singleton,
    actual existing local list ResetReady, actual network packet2. */
 r->reset_phase=1;if(!marvel_product_global_services_player_singleton(g))goto bad;
 r->reset_phase=2;if(!marvel_product_global_services_player_singleton(g))goto bad;
 r->reset_phase=0;
 if(r->manager->count!=1||r->manager->rows!=r->player||!r->player->source_net_info_assigned||r->player->source_net_info)goto bad;
 r->player->source_ready_context=(MarvelCookedBytes){0};
 if(n->source_online){r->reset_phase=3;if(!marvel_product_local_network_write(n,r->reset_visit,2,NULL,true,NULL))goto bad;r->reset_phase=0;}
 if(!reset_scope(r))goto bad;
 r->worker=r->binding->loader.before_load_worker;r->preworker_object=NULL;r->reset_complete=true;return true;
bad:r->reset_phase=0;return fail(r);
}
bool marvel_product_mission_character_read_request_path(void*u,MarvelNYNativeContextKind k,uint64_t ticket,uint64_t worker,MarvelCookedBytes*out)
{
 MarvelProductMissionCharacterReceipt*r=u;
 if(!stable(r)||!r->reset_complete||r->preworker_object||!out||k!=MARVEL_NY_NATIVE_CHARACTER_SELECT||ticket!=r->ticket||worker!=r->worker)return false;
 const MarvelProductPostbootLoader*l=&r->binding->loader;
 /* Actual source registry create callback while worker TLS and exact
    pending ticket still own the old->new source transition. No old UI
    or player-row dereference after prior Mission object retirement. */
 if(!l->registry_create_live||l->target!=k||l->old.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||l->old.actual_context!=r->old_context||
    !marvel_product_postboot_loader_owns_worker(l,ticket,worker))return false;
 *out=(MarvelCookedBytes){(const uint8_t*)r->path,r->path_size};return true;
}
