#include "marvel_product_main_story_switch.h"
#include "marvel_main_story_occurrence_guard.h"
#include <string.h>

static const char mission_path[]="Paris.Game.Menu.MissionSelect, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null";
static bool fail(MarvelProductMainStorySwitch*o){if(o)o->failed=true;return false;}
static bool live(const MarvelProductMainStorySwitch*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->binding&&o->binding->bound&&!o->binding->failed&&!o->binding->main_only&&
   o->binding->app&&!o->binding->app->failed&&!o->binding->app->main_only&&o->binding->main&&
   o->flow&&o->binding->main->flow==o->flow&&!o->flow->failed&&o->title&&o->title->prepared&&!o->title->failed&&
   o->title->main&&o->title->main->main==o->binding->main&&o->store&&o->store->prepared&&!o->store->failed&&
   o->store->flow==o->flow&&o->store->contexts==o->binding->app->contexts&&
   o->store->globals==o->binding->app->globals&&o->singletons&&o->store->singletons==o->singletons&&
   o->singletons==o->binding->app->globals->source_singletons&&
   marvel_product_source_game_info_owns(o->singletons,o->singletons->game_info);
}
/* Popup result happens at original ContextManager.Popup.Tick BEFORE
 * current Main Tick, so its actual fixed visit must not be inferred from
 * Flow.visit or from a synthetic Main Tick. Continue is a current Main
 * virtual Accept and has already entered that current dispatch. */
static bool fixed(const MarvelProductMainStorySwitch*o){
 if(!live(o)||!o->in_visit||!o->context||!o->visit)return false;
 const MarvelProductPostbootRootBinding*b=o->binding;
 const MarvelStage01ProductApplicationOwner*a=b->app;
 const MarvelFrontendFlow*f=o->flow;
 const MarvelProductNativeTitleInput*t=o->title;
 MarvelProductPostbootRegistrySnapshot s={0};
 if(!a->handed_off||!a->in_context_visit||!a->contexts||a->contexts->main_only||
    a->contexts->loader_worker||a->last_context!=o->visit||!b->loader.source_inflight||
    b->loader.last_visit!=o->visit||b->loader.main_thread!=SDL_ThreadID()||
    !f->boot_main_handed_off||f->current.kind!=MARVEL_NY_NATIVE_MAIN_MENU||
    f->current.actual_context!=o->context||f->tree!=&b->main->tree||
    !t->joined||!t->player||!marvel_product_native_title_input_owns_player(t,f->players,t->player)||
    f->participant!=t->player->id||f->controller!=t->controller.id||f->save!=t->player->save||
    !marvel_product_postboot_registry_read(&b->registry,&s)||!s.loaded||s.kind!=MARVEL_NY_NATIVE_MAIN_MENU||
    !s.source.handed_off||s.source.worker||s.source.context!=o->context||s.source.ticket!=b->main->ticket||
    s.source.actual_source_object!=b->main)return false;
 if(!marvel_main_story_occurrence_visit(o->from_popup,b->loader.popup_gate_live,o->visit,a->last_dispatch,f->visit))return false;
 if(o->from_popup)return o->prompt_live&&o->popup&&o->ops->owns_actual_prologue_result(o->ops->ctx,o,o->popup,o->visit,o->raw_result);
 return o->sample.visit==o->visit&&o->sample.controller==f->controller&&o->sample.connected&&o->sample.scan_epoch&&
   o->sample.attachment_generation&&o->ops->owns_actual_continue(o->ops->ctx,o,&o->sample);
}
bool marvel_product_main_story_switch_owns_occurrence(const MarvelProductMainStorySwitch*o,MarvelProductMainStoryOccurrence p){
 return p>=MARVEL_MAIN_STORY_CONTINUE_PROGRESS&&p<=MARVEL_MAIN_STORY_PROMPT_NO_SWITCH&&o&&o->occurrence==p&&fixed(o);
}
static bool mode_phase(MarvelProductMainStoryOccurrence p){
 return p==MARVEL_MAIN_STORY_CONTINUE_MODE||p==MARVEL_MAIN_STORY_PROMPT_MODE||p==MARVEL_MAIN_STORY_PROMPT_YES_MODE;
}
bool marvel_product_main_story_switch_owns_gameinfo_getter(const MarvelProductMainStorySwitch*o){
 return o&&o->getter_live&&!o->mutation_live&&mode_phase(o->occurrence)&&fixed(o);
}
bool marvel_product_main_story_switch_owns_mode_mutation(const MarvelProductMainStorySwitch*o,unsigned property,unsigned value){
 return o&&o->mutation_live&&!o->getter_live&&property==0&&value==0&&mode_phase(o->occurrence)&&fixed(o);
}
bool marvel_product_main_story_switch_owns_stage_store(const MarvelProductMainStorySwitch*o,MarvelProductStageStoreKind kind,const MarvelStageDataObject*d,uint64_t v){
 return o&&o->from_popup&&o->raw_result==1&&kind==MARVEL_STAGE_STORE_MAIN_NO_PROLOGUE&&!d&&v==o->visit&&
   marvel_product_main_story_switch_owns_occurrence(o,MARVEL_MAIN_STORY_PROMPT_NO_CLEAR);
}
static bool set_mode(MarvelProductMainStorySwitch*o,MarvelProductMainStoryOccurrence p){
 if(!mode_phase(p)||!fixed(o)||o->getter_live||o->mutation_live)return false;
 o->occurrence=p;uint64_t id=0;
 o->getter_live=true;
 bool ok=marvel_product_source_game_info_get(o->singletons,&id)&&id==o->singletons->game_info;
 o->getter_live=false;if(!ok)return false;
 o->mutation_live=true;
 ok=marvel_product_source_game_info_set(o->singletons,0,0);
 o->mutation_live=false;
 return ok&&o->singletons->game_mode==0&&fixed(o);
}
static bool request(MarvelProductMainStorySwitch*o,MarvelProductMainStoryOccurrence p){
 if(!fixed(o)||o->requested||o->ticket||o->flow->request_live||
   (p!=MARVEL_MAIN_STORY_CONTINUE_SWITCH&&p!=MARVEL_MAIN_STORY_PROMPT_NO_SWITCH))return false;
 MarvelFrontendFlow*f=o->flow;o->occurrence=p;
 o->path=(MarvelCookedBytes){(const uint8_t*)mission_path,sizeof mission_path-1};
 /* Keep the real source request with the existing frontend flow; the new
    ContextInfo.Path is read from this same accepted request at loader22. */
 f->requested=(MarvelNYNativeFrontendSwitch){.target=MARVEL_NY_NATIVE_MISSION_SELECT,
   .source_context=o->context,.source_visit=o->visit,.duration=1.f,.rgba={0,0,0,255},.transition_flag=false,.fade_out_music=true};
 f->request_live=true;f->requested_ticket=0;
 if(!marvel_ny_native_context_request_frontend(f->contexts,&f->requested,&f->requested_ticket)||!f->requested_ticket)return false;
 o->ticket=f->requested_ticket;o->requested=true;return true;
}
static bool finish(MarvelProductMainStorySwitch*o,bool terminal){
 o->last_visit=o->visit;o->in_visit=false;o->occurrence=0;
 if(o->from_popup)o->prompt_live=false;
 o->complete=terminal;return true;
}
bool marvel_product_main_story_switch_prepare(MarvelProductMainStorySwitch*o,MarvelProductPostbootRootBinding*b,MarvelProductNativeTitleInput*t,MarvelProductStageSelectionStore*s,const MarvelProductMainStorySwitchOps*h){
 if(!o||o->prepared||o->failed||!b||!b->bound||b->main_only||!b->app||b->app->main_only||b->app->handed_off||
   !b->main||!b->main->flow||!t||!t->prepared||!s||!s->prepared||!h||!h->ctx||
   !h->owns_actual_continue||!h->read_actual_story_progression||!h->read_actual_story_selection||!h->show_actual_prologue_prompt||
   !h->owns_actual_prologue_result||!h->restore_actual_story_state||
   !h->play_actual_confirm||!h->read_actual_prologue_stage||!h->visit_actual_prologue)return false;
 *o=(MarvelProductMainStorySwitch){.ops=h,.binding=b,.title=t,.store=s,.singletons=s->singletons,.flow=b->main->flow,.prepared=true};
 return live(o)||fail(o);
}
static bool begin(MarvelProductMainStorySwitch*o,uint64_t v,bool popup){
 if(!live(o)||o->in_visit||o->requested||o->complete||!v||v<=o->last_visit||o->flow->request_live||
   o->binding->app->contexts->pending||o->binding->app->contexts->loader_worker)return false;
 MarvelProductPostbootRegistrySnapshot s={0};
 if(!marvel_product_postboot_registry_read(&o->binding->registry,&s)||!s.loaded||s.kind!=MARVEL_NY_NATIVE_MAIN_MENU||
    s.source.loading_state!=5||s.source.worker||!s.source.context||s.source.actual_source_object!=o->binding->main)return false;
 o->visit=v;o->context=s.source.context;o->from_popup=popup;o->in_visit=true;return true;
}
bool marvel_product_main_story_switch_continue(MarvelProductMainStorySwitch*o,const MarvelSourceMenuButtonSample*s){
 if(!o||!s||!live(o)||o->prompt_live||o->flow->main_state!=MARVEL_MAIN_STORY||o->binding->main->menu.state!=MARVEL_MAIN_STORY||
    !begin(o,s->visit,false))return false;
 o->sample=*s;o->popup=0;o->raw_result=0;
 o->occurrence=MARVEL_MAIN_STORY_CONTINUE_PROGRESS;
 bool progress=false;
 if(!fixed(o)||!o->ops->read_actual_story_progression(o->ops->ctx,o,&progress))return fail(o);
 if(!progress){
    /* #1849 HasStoryProgression false branches to ShowProloguePrompt,
       before get_StorySelection. Both actual fresh-save rows share it. */
    o->occurrence=MARVEL_MAIN_STORY_PROMPT_SHOW;
    if(!fixed(o)||!o->ops->show_actual_prologue_prompt(o->ops->ctx,o)||
       !o->flow->popup||o->flow->main_state!=MARVEL_MAIN_POPUP||o->binding->main->menu.state!=MARVEL_MAIN_POPUP)return fail(o);
    o->popup=o->flow->popup;o->prompt_live=true;return finish(o,false);
 }
 o->occurrence=MARVEL_MAIN_STORY_CONTINUE_SELECTION;unsigned selected=UINT32_MAX;
 if(!fixed(o)||!o->ops->read_actual_story_selection(o->ops->ctx,o,&selected)||selected!=o->flow->story_index||
    selected!=0)return fail(o); /* progressed NewGame reset-confirm not supported */
 if(!set_mode(o,MARVEL_MAIN_STORY_CONTINUE_MODE)||!request(o,MARVEL_MAIN_STORY_CONTINUE_SWITCH))return fail(o);
 o->occurrence=MARVEL_MAIN_STORY_CONTINUE_CONFIRM;
 if(!fixed(o)||!o->ops->play_actual_confirm(o->ops->ctx,o))return fail(o);
 return finish(o,true);
}
bool marvel_product_main_story_switch_prologue_result(MarvelProductMainStorySwitch*o,uint64_t v,uint64_t popup,unsigned result){
 if(!o||!live(o)||!o->prompt_live||!o->last_visit||!popup||o->popup!=popup||o->flow->popup!=popup||o->flow->main_state!=MARVEL_MAIN_POPUP||
    o->binding->main->menu.state!=MARVEL_MAIN_POPUP||!marvel_main_story_supported_result(result)||!begin(o,v,true))return false;
 o->popup=popup;o->raw_result=result;
 /* #1856 first GameInfo mode write is unconditional, even Cancel. */
 if(!fixed(o)||!set_mode(o,MARVEL_MAIN_STORY_PROMPT_MODE))return fail(o);
 if(result==32){
    if(!set_mode(o,MARVEL_MAIN_STORY_PROMPT_YES_MODE))return fail(o);
    o->occurrence=MARVEL_MAIN_STORY_PROMPT_YES_STAGE;
    const MarvelStageDataObject*d=NULL;
    if(!o->ops->read_actual_prologue_stage(o->ops->ctx,o,&d)||!d||
       !marvel_cooked_string_equals(d->occurrence.row.name,"Prologue"))return fail(o);
    const MarvelProductStageDataRuntimeRow*r=marvel_product_stage_data_runtime_find(o->store->runtime,d);
    if(!r||r->actual!=d||!r->is_prologue)return fail(o);
    o->prologue=d;o->occurrence=MARVEL_MAIN_STORY_PROMPT_YES_SWITCH;
    if(!fixed(o)||!o->ops->visit_actual_prologue(o->ops->ctx,o,d,true,false))return fail(o);
    return finish(o,true);
 }
 if(result==8){
    o->occurrence=MARVEL_MAIN_STORY_PROMPT_CANCEL_STATE;
    if(!fixed(o)||!o->ops->restore_actual_story_state(o->ops->ctx,o)||
       o->flow->main_state!=MARVEL_MAIN_STORY||o->binding->main->menu.state!=MARVEL_MAIN_STORY)return fail(o);
    return finish(o,false);
 }
 o->occurrence=MARVEL_MAIN_STORY_PROMPT_NO_CLEAR;
 if(!marvel_product_stage_selection_store_write(o->store,MARVEL_STAGE_STORE_MAIN_NO_PROLOGUE,NULL,v)||
    o->store->globals->data->current_stage!=NULL||!request(o,MARVEL_MAIN_STORY_PROMPT_NO_SWITCH))return fail(o);
 return finish(o,true);
}
bool marvel_product_main_story_switch_owns_switch(void*u,const MarvelNYNativeCurrentContext*old,const MarvelNYNativeFrontendSwitch*s,uint64_t t){
 MarvelProductMainStorySwitch*o=u;
 if(!live(o)||!old||!s||old->kind!=MARVEL_NY_NATIVE_MAIN_MENU||old->actual_context!=o->context||
    s->target!=MARVEL_NY_NATIVE_MISSION_SELECT||s->source_visit!=o->visit||!s->fade_out_music||!o->path.data||
    !marvel_frontend_flow_owns_switch(o->flow,old,s,t))return false;
 if(!t)return !o->requested&&(o->occurrence==MARVEL_MAIN_STORY_CONTINUE_SWITCH||o->occurrence==MARVEL_MAIN_STORY_PROMPT_NO_SWITCH)&&fixed(o);
 return o->requested&&o->complete&&!o->in_visit&&t==o->ticket;
}
bool marvel_product_main_story_switch_read_request_path(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t w,MarvelCookedBytes*out){
 MarvelProductMainStorySwitch*o=u;
 if(!live(o)||!out||k!=MARVEL_NY_NATIVE_MISSION_SELECT||!o->requested||!o->complete||t!=o->ticket||!w||
    !marvel_cooked_string_equals(o->path,mission_path))return false;
 MarvelProductPostbootLoader*l=&o->binding->loader;
 if(l->target!=k||l->old.kind!=MARVEL_NY_NATIVE_MAIN_MENU||l->old.actual_context!=o->context||
   SDL_AtomicGet(&l->diagnostic_phase)!=22||!marvel_product_postboot_loader_owns_worker(l,t,w))return false;
 *out=o->path;return true;
}
