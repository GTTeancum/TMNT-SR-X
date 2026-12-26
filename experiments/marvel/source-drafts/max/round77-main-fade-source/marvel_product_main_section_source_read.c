#include "marvel_product_main_section_source_read.h"
static bool current(const MarvelProductNativeTitleInput*t,const MarvelProductPostbootRootBinding*b,const MarvelProductEulaPopupRuntime*e,MarvelMainSectionSourceReadPhase phase,uint64_t v){
 if(!t||!t->prepared||t->failed||!b||!b->bound||b->failed||b->main_only||t->postboot!=b||
    !t->main||!t->main->router||!t->main->router->outer||!e||!e->prepared||e->failed||
    e->request.title!=t||t->eula_popup!=&e->request||e->request.queued||e->request.visible||
    !e->native.root||e->native.root->popup_queue_count||!v||!b->app||b->app->main_only||b->app->failed||
    b->app!=t->main->router->app||!b->app->globals||!b->app->globals->data||!b->app->handed_off||
    !b->app->in_context_visit||b->app->last_context!=v||b->app->last_dispatch!=v||
    !b->loader.source_inflight||b->loader.popup_gate_live||b->loader.last_visit!=v)return false;
 const MarvelProductMainBootOwner*m=b->main;
 const MarvelProductNativeOuterFrame*f=t->main->router->outer;
 const MarvelProductPostbootRegistry*r=&b->registry;
 MarvelProductPostbootRegistrySnapshot x={0};
 if(!m||m!=t->main->main||!m->flow||m->flow->failed||m->flow->visit!=v||
    m->flow->eula_prompt||m->flow->popup||m->menu.controller!=t->controller.id||
    t->main->last_tick!=v||f->paris->next_fixed!=v||
    b->loader.main_thread!=SDL_ThreadID()||!marvel_product_native_outer_owns_fixed((void*)f,v,f->fixed_dt)||
    !marvel_product_paris_tick_owns_source_visit(f->paris,MARVEL_PARIS_CONTEXT_TICK,f->outer,v,f->fixed_dt)||
    !marvel_stage01_native_boot_registry_owns_tick(m->registry,m->context,v,f->fixed_dt)||
    !marvel_product_postboot_registry_read(r,&x)||!x.loaded||x.kind!=MARVEL_NY_NATIVE_MAIN_MENU||
    x.source.actual_source_object!=m||x.source.context!=m->context||x.source.ticket!=m->ticket||
    x.source.generation!=b->app->globals->generation||!x.source.handed_off||x.source.loading_state!=5||
    x.source.loading||x.source.worker||x.source.worker_alive||x.source.just_done||x.source.exiting||
    !marvel_product_native_title_input_owns_player(t,&b->app->globals->data->players,t->player)||
    m->flow->participant!=t->player->id||m->flow->controller!=t->player->controller||m->flow->save!=t->player->save)return false;
 if(phase==MARVEL_MAIN_SECTION_ALREADY_ACCEPTED_GOTO)
    return m->menu.state==MARVEL_MAIN_WAIT_SAVE&&m->flow->main_state==MARVEL_MAIN_WAIT_SAVE&&
       t->frame_live&&t->source_frame==v&&t->controller.frame_active&&
       t->wait_ready&&t->wait_ready_eula&&t->wait_ready_visit==v&&t->wait_getter_visit==v&&
       t->wait_getter_visits==3&&!t->wait_getter_phase&&t->wait_ready_save==t->player->save;
 if(phase==MARVEL_MAIN_SECTION_FADE_TICK)
    return m->menu.state==MARVEL_MAIN_FADE_TO_SECTION&&m->flow->main_state==MARVEL_MAIN_FADE_TO_SECTION;
 return false;
}
static const MarvelSourceSaveGame* accepted_row(const MarvelProductNativeTitleInput*t,const MarvelProductPostbootRootBinding*b){
 MarvelStage01ProductGlobalData*d=b->app->globals->data;
 const MarvelSourcePlayer*p=t->player;MarvelSourceSaveOwner*s=&d->save;
 if(!t->starter||!t->starter->core||!t->starter->core->saves||!t->starter->core->saves->lock||
    SDL_LockMutex(t->starter->core->saves->lock))return NULL;
 const MarvelSourceSaveGame*x=&s->save;
 bool ok=s->source_product_ctor&&s->source_ctor_complete&&s->source_load_complete&&
    s->live&&!s->failed&&!s->visual_readonly&&p->save==x->id&&x->owner==p->id&&x->used&&x->is_local&&
    x->loaded&&x->accepted_eula&&!x->request_load&&!x->request_save&&!x->request_merge&&!x->request_delete&&
    marvel_product_player_saves_find(t->starter->saves,x->id)==s;
 return !SDL_UnlockMutex(t->starter->core->saves->lock)&&ok?x:NULL;
}
bool marvel_product_main_section_source_read_authorize(const MarvelProductNativeTitleInput*t,const MarvelProductPostbootRootBinding*b,const MarvelProductEulaPopupRuntime*e,const MarvelMainSectionSourceReadOps*o,MarvelMainSectionSourceReadPhase phase,uint64_t v){
 if(!o||!o->owns_actual_source_occurrence||!o->owns_actual_persisted_accepted_save||
    !current(t,b,e,phase,v)||!o->owns_actual_source_occurrence(o->ctx,t,b,phase,v))return false;
 const MarvelSourceSaveGame*x=accepted_row(t,b);
 /* Independent actual persisted proof must be for this exact accepted row;
  * existing unaccepted write owners cannot qualify. No source mutation. */
 return x&&o->owns_actual_persisted_accepted_save(o->ctx,x)&&current(t,b,e,phase,v)&&
    accepted_row(t,b)==x&&o->owns_actual_source_occurrence(o->ctx,t,b,phase,v);
}
