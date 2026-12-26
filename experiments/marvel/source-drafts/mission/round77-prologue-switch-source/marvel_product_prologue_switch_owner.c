#include "marvel_product_prologue_switch_owner.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
static const char cutscene_type[]="Paris.Engine.Cutscenes.CutsceneContext, ParisEngine, Version=1.0.0.0, Culture=neutral, PublicKeyToken=null";
static const char stage_type[]="Paris.Engine.Stages.Stage, ParisEngine, Version=1.0.0.0, Culture=neutral, PublicKeyToken=null";
static bool fail(MarvelProductPrologueSwitchOwner*o){if(o)o->failed=true;return false;}
static bool live(const MarvelProductPrologueSwitchOwner*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->story&&o->story->prepared&&!o->story->failed&&
 o->story->binding&&o->story->binding->bound&&!o->story->binding->main_only&&
 o->lookup&&o->lookup->prepared&&o->lookup->switch_owner==o->story&&o->lookup->stage_list==o->story->store->runtime;
}
static bool source(const MarvelProductPrologueSwitchOwner*o){
 if(!live(o)||!o->phase||!o->stage||!o->save||!o->context||!o->visit||
 !o->story->from_popup||o->story->raw_result!=32||o->story->visit!=o->visit||o->story->context!=o->context||
 o->story->prologue!=o->stage||o->lookup->last!=o->stage||o->lookup->last_visit!=o->visit||
 !marvel_product_main_story_switch_owns_occurrence(o->story,MARVEL_MAIN_STORY_PROMPT_YES_SWITCH))return false;
 const MarvelNYNativeContextOwner*c=o->story->flow->contexts;
 if(o->requested)return o->ticket&&c->pending&&c->pending_ticket==o->ticket&&
 c->pending_target==MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE&&!c->loader_worker;
 return !c->pending&&!c->loader_worker;
}
bool marvel_product_prologue_switch_owns_phase(const MarvelProductPrologueSwitchOwner*o,MarvelPrologueSwitchPhase p){return o&&o->phase==p&&source(o);}
bool marvel_product_prologue_switch_owns_stage_store(const MarvelProductPrologueSwitchOwner*o,MarvelProductStageStoreKind kind,const MarvelStageDataObject*d,uint64_t v){
 return kind==MARVEL_STAGE_STORE_PROLOGUE_SWITCH&&o&&d==o->stage&&v==o->visit&&marvel_product_prologue_switch_owns_phase(o,MARVEL_PROLOGUE_SWITCH_STORE_STAGE);
}
bool marvel_product_prologue_switch_prepare(MarvelProductPrologueSwitchOwner*o,MarvelProductMainStorySwitch*s,const MarvelProductMainPrologueStageLookup*l,const MarvelProductPrologueSwitchOps*h){
 if(!o||o->prepared||!s||!s->binding||!s->binding->app||s->binding->app->handed_off||!h||!h->ctx||
 !h->preflight||!h->unique_player_save||!h->set_last_stage||!h->set_save_disabled||!h->set_request_save||
 !h->read_intro||!h->set_cutscene_list||!h->set_next_type||!h->read_actual_statics||!h->read_is_prologue||!h->remove_local_guests||!h->disconnect)return false;
 MarvelProductPrologueSwitchOwner q={.ops=h,.story=s,.lookup=l,.prepared=true};
 if(!live(&q))return false;*o=q;return true;
}
bool marvel_product_prologue_switch_visit(void*u,const MarvelProductMainStorySwitch*s,const MarvelStageDataObject*d,bool intro,bool reset_arcade){
 MarvelProductPrologueSwitchOwner*o=u;
 if(!live(o)||s!=o->story||o->phase||o->complete||o->requested||!intro||reset_arcade||!d||d!=s->prologue||
 !s->from_popup||s->raw_result!=32||!s->visit||!s->context||
 !marvel_product_main_story_switch_owns_occurrence(s,MARVEL_MAIN_STORY_PROMPT_YES_SWITCH)||
 o->lookup->last!=d||o->lookup->last_visit!=s->visit)return false;
 const MarvelProductStageDataRuntimeRow*r=marvel_product_stage_data_runtime_find(s->store->runtime,d);
 MarvelSourcePlayerManager*m=s->flow->players;
 const MarvelSourcePlayer*p=s->title->player;const MarvelSourceSaveGame*save=NULL;
 if(!r||!r->is_prologue||!m||m->count!=1||p!=m->rows||!p->live||!p->local||p->initial_platform_player||
 !o->ops->preflight(o->ops->ctx,o,p,d,&save)||!save||save->id!=p->save||
 !marvel_product_main_story_switch_owns_occurrence(s,MARVEL_MAIN_STORY_PROMPT_YES_SWITCH))return false;
 o->context=s->context;o->visit=s->visit;o->stage=d;o->save=save;o->phase=MARVEL_PROLOGUE_SWITCH_UNIQUE_SAVES;
 const MarvelSourceSaveGame*unique=NULL;
 if(!source(o)||!o->ops->unique_player_save(o->ops->ctx,o,m,&unique)||unique!=save)return fail(o);
 o->phase=MARVEL_PROLOGUE_SWITCH_LAST_STAGE;
 if(!source(o)||!o->ops->set_last_stage(o->ops->ctx,o,save,d))return fail(o);
 o->phase=MARVEL_PROLOGUE_SWITCH_ENABLE_SAVE;
 if(!source(o)||!o->ops->set_save_disabled(o->ops->ctx,o,save,false))return fail(o);
 o->phase=MARVEL_PROLOGUE_SWITCH_REQUEST_SAVE;
 if(!source(o)||!o->ops->set_request_save(o->ops->ctx,o,save,true))return fail(o);
 o->phase=MARVEL_PROLOGUE_SWITCH_STORE_STAGE;
 if(!source(o)||!marvel_product_stage_selection_store_write(s->store,MARVEL_STAGE_STORE_PROLOGUE_SWITCH,d,o->visit))return fail(o);
 o->phase=MARVEL_PROLOGUE_SWITCH_INTRO_CHECK;
 MarvelCookedBytes first={0},path={0};
 if(!source(o)||!o->ops->read_intro(o->ops->ctx,o,d,&first)||!first.data||!first.size||
 first.data!=d->occurrence.row.intro.data||first.size!=d->occurrence.row.intro.size)return fail(o);
 o->phase=MARVEL_PROLOGUE_SWITCH_CUTSCENE_LIST;
 if(!source(o)||!o->ops->read_intro(o->ops->ctx,o,d,&path)||path.data!=first.data||path.size!=first.size||
 !o->ops->set_cutscene_list(o->ops->ctx,o,path))return fail(o);
 o->phase=MARVEL_PROLOGUE_SWITCH_NEXT_TYPE;
 MarvelCookedBytes next={(const uint8_t*)stage_type,sizeof stage_type-1};
 MarvelPrologueCutsceneStatics q={0};
 if(!source(o)||!o->ops->set_next_type(o->ops->ctx,o,next)||!o->ops->read_actual_statics(o->ops->ctx,o,&q)||
 !q.actual_owner||!q.actual_list||q.count!=1||q.actual_list[0].data!=path.data||q.actual_list[0].size!=path.size||
 !marvel_cooked_string_equals(q.next_context,stage_type))return fail(o);
 o->static_owner=q.actual_owner;o->list=q.actual_list;
 o->phase=MARVEL_PROLOGUE_SWITCH_REQUEST;
 MarvelFrontendFlow*f=s->flow;
 if(!source(o)||f->request_live)return fail(o);
 o->path=(MarvelCookedBytes){(const uint8_t*)cutscene_type,sizeof cutscene_type-1};
 f->requested=(MarvelNYNativeFrontendSwitch){.target=MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE,.source_context=o->context,.source_visit=o->visit,.duration=1.f,.rgba={0,0,0,255},.transition_flag=false,.fade_out_music=true};
 f->request_live=true;f->requested_ticket=0;
 if(!marvel_ny_native_context_request_frontend(f->contexts,&f->requested,&f->requested_ticket)||!f->requested_ticket)return fail(o);
 o->ticket=f->requested_ticket;o->requested=true;
 o->phase=MARVEL_PROLOGUE_SWITCH_IS_PROLOGUE;
 bool prologue=false;
 if(!source(o)||!o->ops->read_is_prologue(o->ops->ctx,o,d,&prologue)||!prologue)return fail(o);
 o->phase=MARVEL_PROLOGUE_SWITCH_REMOVE_GUESTS;
 if(!source(o)||!o->ops->remove_local_guests(o->ops->ctx,o))return fail(o);
 o->phase=MARVEL_PROLOGUE_SWITCH_DISCONNECT;
 if(!source(o)||!o->ops->disconnect(o->ops->ctx,o,false))return fail(o);
 o->phase=0;o->complete=true;return true;
}
bool marvel_product_prologue_switch_owns_switch(void*u,const MarvelNYNativeCurrentContext*old,const MarvelNYNativeFrontendSwitch*s,uint64_t ticket){
 MarvelProductPrologueSwitchOwner*o=u;
 if(!live(o)||!old||!s||old->kind!=MARVEL_NY_NATIVE_MAIN_MENU||old->actual_context!=o->context||
 s->target!=MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE||s->source_visit!=o->visit||!s->fade_out_music||
 !o->static_owner||!o->list||!marvel_frontend_flow_owns_switch(o->story->flow,old,s,ticket))return false;
 if(!ticket)return !o->requested&&marvel_product_prologue_switch_owns_phase(o,MARVEL_PROLOGUE_SWITCH_REQUEST);
 return o->requested&&o->complete&&!o->phase&&ticket==o->ticket;
}
bool marvel_product_prologue_switch_read_path(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t w,MarvelCookedBytes*out){
 MarvelProductPrologueSwitchOwner*o=u;
 if(!out||!live(o)||!o->requested||!o->complete||k!=MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE||t!=o->ticket||!w||
 !marvel_cooked_string_equals(o->path,cutscene_type))return false;
 MarvelProductPostbootLoader*l=&o->story->binding->loader;
 if(l->target!=k||l->old.kind!=MARVEL_NY_NATIVE_MAIN_MENU||l->old.actual_context!=o->context||
 SDL_AtomicGet(&l->diagnostic_phase)!=22||!marvel_product_postboot_loader_owns_worker(l,t,w))return false;
 *out=o->path;return true;
}
bool marvel_product_prologue_switch_owns_request(void*u,uint64_t ticket,uint64_t worker,MarvelCookedBytes path){
 MarvelCookedBytes actual={0};
 return marvel_product_prologue_switch_read_path(u,MARVEL_NY_NATIVE_PROLOGUE_CUTSCENE,ticket,worker,&actual)&&
 path.data==actual.data&&path.size==actual.size;
}
#endif
