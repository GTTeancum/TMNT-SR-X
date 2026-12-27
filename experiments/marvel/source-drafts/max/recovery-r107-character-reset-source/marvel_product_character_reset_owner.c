#include "marvel_product_character_reset_owner.h"
#include <math.h>
#include <stdio.h>
static bool fail(MarvelProductCharacterResetOwner*r){if(r)r->failed=true;return false;}
static MarvelProductGlobalServices*global(const MarvelProductCharacterResetOwner*r){return r->init->frontend->menu.globals;}
static bool live(const MarvelProductCharacterResetOwner*r)
{
 if(!r||!r->prepared||r->failed||!r->init||!r->ops||!r->save_worker||!r->save_worker->system||
    !r->save_worker->system->lock||!marvel_product_character_init_owns_completed(r->init))return false;
 const MarvelProductMissionCharacterReceipt*c=r->init->receipt;const MarvelProductGlobalServices*g=global(r);
 return c->runtime&&c->runtime->save==r->save_worker&&g&&g->data&&r->save_worker->system->globals==g&&
    r->save_worker->players==g->data->player_saves&&r->ops->owns_actual_owner(r->ops->ctx,r);
}
static bool reset_scope(const MarvelProductCharacterResetOwner*r)
{
 if(!live(r)||r->reset_complete)return false;
 const MarvelProductPostbootFrontend*f=r->init->frontend;const MarvelProductMissionCharacterReceipt*c=r->init->receipt;
 return f->phase==7&&f->info&&f->info->context!=c->old_context&&f->info->ticket==c->ticket&&
    f->info->base_init==1&&f->info->base_reset==1&&f->menu.reset_visits==1&&
    marvel_product_postboot_loader_owns_worker(&f->binding->loader,c->ticket,c->worker)&&
    marvel_product_postboot_registry_owns_entering(&f->binding->registry,f->info)&&
    marvel_product_postboot_frontend_owns_menu_context((void*)f,&f->menu);
}
bool marvel_product_character_reset_owns_occurrence(const MarvelProductCharacterResetOwner*r,MarvelCharacterResetOccurrence o)
{return reset_scope(r)&&o&&r->occurrence==o;}
bool marvel_product_character_reset_prepare(MarvelProductCharacterResetOwner*r,MarvelProductCharacterInitOwner*i,MarvelProductLateSaveWorker*w,const MarvelProductCharacterResetOps*h)
{
 if(!r||r->prepared||!i||!w||!h||!h->ctx||!h->owns_actual_owner||!h->owns_actual_persistence_route||!h->owns_actual_persisted_host||
    !h->set_actual_max_players||!h->reset_actual_container||!h->owns_actual_reset_container||!h->read_actual_modifier_unlocked||
    !h->set_actual_option_disabled||!h->read_actual_option_value||!h->set_actual_current_stage||!h->set_actual_dash_visible||
    !h->read_actual_music_matches||!h->play_actual_map_music||!h->set_actual_fsm_state||!h->set_actual_presence||!h->set_actual_bg)return false;
 *r=(MarvelProductCharacterResetOwner){.ops=h,.init=i,.save_worker=w,.prepared=true};return live(r)||fail(r);
}
static bool gameinfo(MarvelProductCharacterResetOwner*r,MarvelCharacterResetOccurrence o,MarvelProductSourceSingletons**out)
{
 MarvelProductSourceSingletons*s=global(r)->source_singletons;uint64_t id=0;
 if(r->occurrence||!out)return false;r->occurrence=o;
 bool ok=s&&marvel_product_source_game_info_get(s,&id)&&id==s->game_info;r->occurrence=0;
 if(ok)*out=s;return ok;
}
static bool local_host(MarvelProductCharacterResetOwner*r,MarvelCharacterResetOccurrence o,const MarvelSourcePlayer**out)
{
 MarvelProductGlobalServices*g=global(r);const MarvelProductMissionCharacterReceipt*c=r->init->receipt;
 if(!out||r->occurrence)return false;r->occurrence=o;
 bool ok=marvel_product_global_services_player_singleton(g);r->occurrence=0;
 if(!ok||c->manager!=&g->data->players||!c->manager->source_player_lock||SDL_LockMutex(c->manager->source_player_lock))return false;
 /* #10301 LocalHostPlayer actual first IsLocalPlayer row. Our
    supported initial route demands same real one local source player. */
 const MarvelSourcePlayer*p=NULL;
 for(size_t i=0;i<c->manager->count;i++)if(c->manager->rows[i].local){p=c->manager->rows+i;break;}
 ok=p&&p==c->player&&marvel_product_native_title_input_owns_process_row(c->title,c->manager,p);
 if(SDL_UnlockMutex(c->manager->source_player_lock))ok=false;
 if(ok)*out=p;return ok;
}
static bool save_locked(const MarvelProductCharacterResetOwner*r,bool idle)
{
 const MarvelProductMissionCharacterReceipt*c=r->init->receipt;const MarvelProductLateSaveWorker*w=r->save_worker;
 const MarvelSourceSaveOwner*p=r->profile;if(!p||!r->host||r->host!=c->player)return false;
 const MarvelSourceSaveGame*s=&p->save;
 if(w->system->player_rows[0]!=s||s->id!=c->save||s->owner!=c->player_id||s->id!=r->host->save||
    !s->accepted_eula||!s->loaded||!s->is_local||!s->used||s->request_load||s->request_merge||s->request_delete||
    !p->source_product_ctor||!p->source_ctor_complete||!p->source_load_complete||p->pending_source_load||p->visual_readonly)return false;
 return !idle||(!s->request_save&&!w->save_thread&&!w->write_current&&!SDL_AtomicGet((SDL_atomic_t*)&w->save_state)&&
    w->save_visits==w->save_joined_visits&&w->save_completed==w->save_visits);
}
static bool save_request(MarvelProductCharacterResetOwner*r)
{
 const MarvelProductCharacterResetOps*h=r->ops;MarvelProductSourceSingletons*g=NULL;
 if(r->request_issued||!r->profile||!r->stage||!r->stage->occurrence.row.name.data||!r->stage->occurrence.row.name.size)return false;
 r->occurrence=MARVEL_CHARACTER_RESET_SAVE_ACCEPTED;
 bool ok=h->owns_actual_persisted_host(h->ctx,r,r->host,r->profile)&&h->owns_actual_persistence_route(h->ctx,r,r->init->receipt);
 r->occurrence=0;
 if(!ok||SDL_LockMutex(r->save_worker->system->lock))return false;
 /* Original #419 first actual base #13362 writes LastStagePlayed from
    the retained StageData.Name. Source lock keeps native readers coherent. */
 ok=save_locked(r,true);
 if(ok)r->profile->save.last_stage=r->stage->occurrence.row.name;
 if(SDL_UnlockMutex(r->save_worker->system->lock))ok=false;
 if(!ok||!gameinfo(r,MARVEL_CHARACTER_RESET_SAVE_MODE,&g)||g->game_mode!=0||
    SDL_LockMutex(r->save_worker->system->lock))return false;
 /* #419 Story only: set LastStoryStagePlayed. Then original #1638
    actual SaveDisabled=false and RequestSave=true; #13385 checks
    SaveDisabled. This is the source request, NOT a successful write. */
 ok=save_locked(r,true);
 if(ok){r->profile->save.last_story_stage=r->stage->occurrence.row.name;r->profile->save.save_disabled=false;
    if(!r->profile->save.save_disabled){r->profile->save.request_save=true;r->request_issued=true;}}
 if(SDL_UnlockMutex(r->save_worker->system->lock))ok=false;
 return ok&&r->request_issued;
}
static bool modifiers(MarvelProductCharacterResetOwner*r)
{
 const MarvelSourcePlayer*p=NULL;const MarvelProductCharacterResetOps*h=r->ops;
 if(!local_host(r,MARVEL_CHARACTER_RESET_MODIFIER_HOST,&p)||p!=r->host)return false;
 for(unsigned i=0;i<11;i++){
    const void*v=r->init->options[i];bool unlocked=false,value=false;
    r->modifier_index=i;r->occurrence=MARVEL_CHARACTER_RESET_MODIFIER;
    bool ok=h->read_actual_modifier_unlocked(h->ctx,r,&r->profile->save,i,&unlocked)&&h->set_actual_option_disabled(h->ctx,r,v,!unlocked);
    /* #1643 locked+true reaches actual switch and CheatProfile.SetValue.
       This initial source route supports actual false only; no fake
       reset, reward or extra modifier implementation. */
    if(ok&&!unlocked)ok=h->read_actual_option_value(h->ctx,r,v,&value)&&!value;
    r->occurrence=0;if(!ok)return false;
 }
 return true;
}
static bool unlock_none(MarvelProductCharacterResetOwner*r)
{
 const MarvelSourcePlayer*p=NULL;
 if(!local_host(r,MARVEL_CHARACTER_RESET_UNLOCK_HOST,&p)||p!=r->host||SDL_LockMutex(r->save_worker->system->lock))return false;
 bool ok=save_locked(r,false)&&r->profile->save.hero_count==15;
 /* #1640 actual scan for lock state2. True branch requires actual
    one-time unlock UI/state mutation; never infer fresh or clear it. */
 for(size_t i=0;ok&&i<r->profile->save.hero_count;i++)if(r->profile->save.heroes[i].lock_state==2)ok=false;
 return SDL_UnlockMutex(r->save_worker->system->lock)==0&&ok;
}
bool marvel_product_character_reset_story(MarvelProductCharacterResetOwner*r,MarvelProductPostbootFrontend*f)
{
 if(!reset_scope(r)||f!=r->init->frontend||r->occurrence||r->stage||r->host||r->profile||r->request_issued||
    !marvel_product_postboot_character_panels_owns(r->init->panels,true,true))return fail(r);
 const MarvelProductCharacterResetOps*h=r->ops;MarvelProductGlobalServices*g=global(r);MarvelProductSourceSingletons*s=NULL;
 /* Support preflight is a separate read-only actual capability, not an
    original getter/Save write nor authorization to accept legal terms. */
 r->occurrence=MARVEL_CHARACTER_RESET_PERSISTENCE_ROUTE;
 bool ok=r->save_worker->write_ops&&h->owns_actual_persistence_route(h->ctx,r,r->init->receipt);r->occurrence=0;if(!ok)return fail(r);
#define STEP(n,call) do{r->occurrence=MARVEL_CHARACTER_RESET_##n;ok=(call);r->occurrence=0;if(!ok)return fail(r);}while(0)
 if(!g->data->settings_ready||g->data->engine.max_players!=4)return fail(r);
 STEP(CONTAINER_MAX,h->set_actual_max_players(h->ctx,r,r->init->container,(unsigned)g->data->engine.max_players));
 STEP(CONTAINER_RESET,h->reset_actual_container(h->ctx,r,r->init->container)&&h->owns_actual_reset_container(h->ctx,r,r->init->container));
 /* #1638 first actual CurrentStageData test, independent second getter.
    A genuine supported Mission receipt is nonnull/non-Prologue; do not
    invent FirstStageName fallback or an absent Stage. */
 if(!gameinfo(r,MARVEL_CHARACTER_RESET_STAGE_FIRST,&s)||!g->data->current_stage||
    !gameinfo(r,MARVEL_CHARACTER_RESET_STAGE_SECOND,&s)||g->data->current_stage!=r->init->receipt->stage)return fail(r);
 r->stage=g->data->current_stage;
 if(!r->stage->occurrence.row.game_stage||r->stage->occurrence.row.index<=0)return fail(r);
 const MarvelSourcePlayer*p=NULL;
 if(!local_host(r,MARVEL_CHARACTER_RESET_HOST_FIRST,&p)||!p||!local_host(r,MARVEL_CHARACTER_RESET_HOST_SECOND,&r->host)||p!=r->host)return fail(r);
 r->profile=marvel_product_player_saves_find(g->data->player_saves,r->host->save);
 if(!r->profile||r->profile!=&g->data->save||!save_request(r)||!modifiers(r))return fail(r);
 if(!gameinfo(r,MARVEL_CHARACTER_RESET_STAGE_SET_GETTER,&s)||g->data->current_stage!=r->stage)return fail(r);
 STEP(STAGE_SET,h->set_actual_current_stage(h->ctx,r,r->stage)&&g->data->current_stage==r->stage);
 STEP(DASH_VISIBLE,h->set_actual_dash_visible(h->ctx,r,true));
 if(!gameinfo(r,MARVEL_CHARACTER_RESET_VISIBILITY_MODE,&s)||s->game_mode!=0||
    !marvel_product_menu_context_set_visible(&f->menu,r->init->custom_group,s->game_mode==1))return fail(r);
 bool host=false;
 if(!g->local||!g->local->network||!marvel_product_local_network_read_is_host(g->local->network,&host)||!host||
    !marvel_product_menu_context_set_visible(&f->menu,r->init->custom_button,host))return fail(r);
 const float pos[3]={r->init->custom_width,0.0f,0.0f};
 STEP(BG_POSITION,r->init->ops->set_actual_position(r->init->ops->ctx,r->init->custom_bg,pos));
 bool music=false;
 STEP(MUSIC,h->read_actual_music_matches(h->ctx,r,&music)&&(music||h->play_actual_map_music(h->ctx,r)));
 /* Actual FSM.SetState(0) including #1655 Enter, dt0, ActiveButtons33. */
 STEP(FSM,h->set_actual_fsm_state(h->ctx,r,0)&&f->menu.state==0&&f->menu.button.active==33);
 if(!unlock_none(r)||!gameinfo(r,MARVEL_CHARACTER_RESET_PRESENCE_FIRST,&s)||
    !gameinfo(r,MARVEL_CHARACTER_RESET_PRESENCE_STAGE,&s)||g->data->current_stage!=r->stage)return fail(r);
 STEP(PRESENCE,h->set_actual_presence(h->ctx,r,0,r->stage->occurrence.row.index,0.0f));
 if(!gameinfo(r,MARVEL_CHARACTER_RESET_BG_STAGE,&s)||g->data->current_stage!=r->stage)return fail(r);
 char key[24];int n=snprintf(key,sizeof key,"BGLevel%02ld",(long)r->stage->occurrence.row.index);
 if(n<=0||(size_t)n>=sizeof key||!marvel_cooked_string_equals(f->tree.node[1].source->base.name,"MainBG"))return fail(r);
 STEP(BG_ANIM,h->set_actual_bg(h->ctx,r,f->tree.node+1,key));
#undef STEP
 r->reset_complete=true;return marvel_product_character_reset_owns_completed(r)||fail(r);
}
bool marvel_product_character_reset_owns_completed(const MarvelProductCharacterResetOwner*r)
{return live(r)&&r->reset_complete&&!r->occurrence&&r->request_issued&&r->stage==r->init->receipt->stage&&
    r->host==r->init->receipt->player&&r->profile&&r->profile->save.id==r->init->receipt->save&&r->ops->owns_actual_reset_container(r->ops->ctx,r,r->init->container);}
