#include "marvel_product_mission_launch.h"
#include <string.h>
static const char character_path[]="Paris.Game.Menu.CharacterSelect, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null";
static bool fail(MarvelProductMissionLaunch*l){if(l)l->failed=true;return false;}
static bool root(const MarvelProductMissionLaunch*l){
 return l&&l->prepared&&!l->failed&&l->frontend&&l->frontend->prepared&&!l->frontend->failed&&
    l->frontend->kind==MARVEL_NY_NATIVE_MISSION_SELECT&&l->frontend->binding&&l->frontend->binding->bound&&
    l->flow&&l->flow->actual_mission_launch_ctx==l&&!l->flow->failed&&l->stage_data&&
    l->stage_data==l->frontend->binding->app->globals->stage_data_runtime&&marvel_product_stage_data_runtime_owns_loaded(l->stage_data)&&l->ops;
}
static bool source_fixed(const MarvelProductMissionLaunch*l){
 if(!root(l)||!l->in_accept||!l->context||!l->visit||l->flow->current.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||
    l->flow->current.actual_context!=l->context||l->flow->visit!=l->visit||l->flow->tree!=&l->frontend->tree||
    l->flow->controller!=l->sample.controller||l->sample.visit!=l->visit||!l->sample.connected||!l->sample.scan_epoch||
    !l->sample.attachment_generation||!l->ops->owns_actual_fixed_accept(l->ops->ctx,l,&l->sample))return false;
 const MarvelProductPostbootRootBinding*b=l->frontend->binding;
 MarvelProductPostbootRegistrySnapshot s={0};
 return b->app->handed_off&&b->app->in_context_visit&&b->app->last_dispatch==l->visit&&b->loader.source_inflight&&
   b->loader.last_visit==l->visit&&b->loader.main_thread==SDL_ThreadID()&&
   marvel_product_postboot_registry_read(&b->registry,&s)&&s.loaded&&s.kind==MARVEL_NY_NATIVE_MISSION_SELECT&&
   s.source.handed_off&&!s.source.worker&&s.source.context==l->context&&s.source.actual_source_object==l->frontend;
}
bool marvel_product_mission_launch_owns_occurrence(const MarvelProductMissionLaunch*l,MarvelProductMissionOccurrence p){
 return l&&l->occurrence==p&&p>=MARVEL_MISSION_ACCEPT_MODE&&p<=MARVEL_MISSION_PACKET_WRITE&&source_fixed(l);
}
bool marvel_product_mission_launch_owns_gameinfo_getter(const MarvelProductMissionLaunch*l,MarvelProductMissionOccurrence p){
 return (p==MARVEL_MISSION_ACCEPT_MODE||p==MARVEL_MISSION_LAUNCH_MODE||p==MARVEL_MISSION_LAUNCH_STAGE_STORE||
    p==MARVEL_MISSION_START_MODE||p==MARVEL_MISSION_START_CURRENT_STAGE||p==MARVEL_MISSION_PACKET_MODE)&&
    marvel_product_mission_launch_owns_occurrence(l,p);
}
bool marvel_product_mission_launch_owns_stage_store(const MarvelProductMissionLaunch*l,const MarvelStageDataObject*s,uint64_t visit){
 return l&&s&&l->selected&&s==l->selected->stage&&s==l->stage&&visit==l->visit&&
    marvel_product_mission_launch_owns_occurrence(l,MARVEL_MISSION_LAUNCH_STAGE_STORE);
}
static bool mode(MarvelProductMissionLaunch*l,MarvelProductMissionOccurrence p,unsigned*out){
 l->occurrence=p;return l->ops->read_actual_game_mode(l->ops->ctx,p,out)&&source_fixed(l);
}
static bool launch(void*u,MarvelFrontendFlow*f,const MarvelFrontendMissionItem*i,const MarvelSourceMenuButtonSample*s,
 bool(*sound)(MarvelFrontendFlow*,const char*,bool),bool(*request)(MarvelFrontendFlow*,MarvelNYNativeContextKind,bool)){
 MarvelProductMissionLaunch*l=u;
 if(!root(l)||f!=l->flow||!s||!i||!sound||!request||l->in_accept||l->requested||l->complete||l->visit>=s->visit||
    f->selected>=f->item_count||i!=f->items+f->selected||!marvel_product_postboot_frontend_owns_object(l->frontend,l->frontend->info))return fail(l);
 l->in_accept=true;l->context=f->current.actual_context;l->visit=s->visit;l->sample=*s;l->selected=i;l->stage=NULL;
 unsigned m=UINT32_MAX,state=UINT32_MAX;bool locked=true,host=false;const MarvelFrontendMissionItem*actual=NULL;
 if(!source_fixed(l)||!mode(l,MARVEL_MISSION_ACCEPT_MODE,&m))return fail(l);
 /* #1892 mode1 returns false. This supported Story path is mode0 only. */
 if(m==1)goto refused;if(m!=0)return fail(l);
 l->occurrence=MARVEL_MISSION_ACCEPT_FSM;
 if(!l->ops->read_actual_fsm_state(l->ops->ctx,&state)||state!=l->frontend->menu.state)return fail(l);
 /* State!=0 dispatches base Accept. Not silently replaced by launch. */
 if(state!=0)return fail(l);
 l->occurrence=MARVEL_MISSION_ACCEPT_SELECTION;
 if(!l->ops->read_actual_selected_item(l->ops->ctx,&actual,&locked))return fail(l);
 if(!actual)goto refused;if(actual!=i||locked!=i->locked||!i->live||!i->item||!i->stage)return fail(l);if(locked)goto refused;
 l->occurrence=MARVEL_MISSION_ACCEPT_HOST;
 if(!l->ops->read_actual_is_host(l->ops->ctx,&host))return fail(l);if(!host)goto refused;
 /* Source scope supports genuine one local player, original Story nonprologue
    Stage01 only; unsupported modes cannot be converted into our Stage. */
 const MarvelSourcePlayerManager*p=f->players;
 if(!p||p->class_empty_only||p->count!=1||!p->rows[0].live||!p->rows[0].local||p->rows[0].initial_platform_player||
    p->rows[0].id!=f->participant||p->rows[0].controller!=f->controller||p->rows[0].save!=f->save)return fail(l);
 const MarvelProductStageDataRuntimeRow*row=marvel_product_stage_data_runtime_find(l->stage_data,i->stage);
 if(!row||row->actual!=i->stage||row->is_prologue||row->is_debug_only||!marvel_cooked_string_equals(i->stage->occurrence.row.name,"Stage01"))return fail(l);
 l->stage=i->stage;
 l->occurrence=MARVEL_MISSION_ACCEPT_SOUND;
 if(!sound(f,"MenuConfirmSound",false)||!mode(l,MARVEL_MISSION_LAUNCH_MODE,&m)||m!=0)return fail(l);
 l->occurrence=MARVEL_MISSION_LAUNCH_STAGE_STORE;
 if(!l->ops->store_actual_current_stage(l->ops->ctx,l->stage,l->visit)||
    l->stage_data->globals->data->current_stage!=l->stage)return fail(l);
 if(!mode(l,MARVEL_MISSION_START_MODE,&m)||m!=0)return fail(l);
 l->occurrence=MARVEL_MISSION_START_CURRENT_STAGE;const MarvelStageDataObject*current=NULL;
 if(!l->ops->read_actual_current_stage(l->ops->ctx,l->occurrence,&current)||current!=l->stage)return fail(l);
 /* #1894 nonprologue source typeof CharacterSelect AssemblyQualifiedName,
    duration1, black, transition false and fadeOutMusic false. This exact
    original request string is captured before source switch, never guessed
    later from an enum on the loader. */
 l->occurrence=MARVEL_MISSION_START_SWITCH;
 l->requested_path=(MarvelCookedBytes){(const uint8_t*)character_path,sizeof character_path-1};
 f->chosen_stage=l->stage;
 if(!request(f,MARVEL_NY_NATIVE_CHARACTER_SELECT,false)||!f->requested_ticket)return fail(l);
 l->ticket=f->requested_ticket;l->requested=true;
 l->occurrence=MARVEL_MISSION_PACKET_CONTAINER;
 if(!l->ops->create_actual_context_message(l->ops->ctx,l->context,1,&l->container)||!l->container||
    !mode(l,MARVEL_MISSION_PACKET_MODE,&m)||m!=0)return fail(l);
 l->occurrence=MARVEL_MISSION_PACKET_WRITE;
 if(!l->ops->write_actual_context_message(l->ops->ctx,l->container,l->stage->occurrence.row.name)||
    !l->ops->send_actual_packet14(l->ops->ctx,l->container,l->visit))return fail(l);
 l->complete=true;l->occurrence=0;l->in_accept=false;return true;
refused:
 l->occurrence=0;l->in_accept=false;l->selected=NULL;return true;
}
bool marvel_product_mission_launch_prepare(MarvelProductMissionLaunch*l,MarvelProductPostbootFrontend*f,MarvelFrontendFlow*flow,MarvelProductStageDataRuntime*d,const MarvelProductMissionLaunchOps*o){
 if(!l||l->prepared||l->failed||!f||!f->prepared||f->kind!=MARVEL_NY_NATIVE_MISSION_SELECT||f->constructed||
    !flow||flow->actual_mission_launch||flow->actual_mission_launch_ctx||!d||!marvel_product_stage_data_runtime_owns_loaded(d)||
    d!=f->binding->app->globals->stage_data_runtime||!o||!o->owns_actual_fixed_accept||!o->read_actual_game_mode||
    !o->read_actual_fsm_state||!o->read_actual_selected_item||!o->read_actual_is_host||!o->store_actual_current_stage||
    !o->read_actual_current_stage||!o->create_actual_context_message||!o->write_actual_context_message||!o->send_actual_packet14)return false;
 *l=(MarvelProductMissionLaunch){.frontend=f,.flow=flow,.stage_data=d,.ops=o,.prepared=true};
 flow->actual_mission_launch_ctx=l;flow->actual_mission_launch=launch;return root(l)||fail(l);
}
bool marvel_product_mission_launch_owns_switch(void*u,const MarvelNYNativeCurrentContext*old,const MarvelNYNativeFrontendSwitch*s,uint64_t ticket){
 MarvelProductMissionLaunch*l=u;
 if(!root(l)||!old||!s||!l->stage||l->stage_data->globals->data->current_stage!=l->stage||
    l->flow->chosen_stage!=l->stage||!l->requested_path.data||old->kind!=MARVEL_NY_NATIVE_MISSION_SELECT||
    old->actual_context!=l->context||s->source_visit!=l->visit||s->target!=MARVEL_NY_NATIVE_CHARACTER_SELECT||
    !marvel_frontend_flow_owns_switch(l->flow,old,s,ticket))return false;
 if(!ticket)return l->occurrence==MARVEL_MISSION_START_SWITCH&&source_fixed(l)&&!l->requested;
 return l->requested&&l->complete&&!l->in_accept&&ticket==l->ticket;
}
bool marvel_product_mission_launch_read_request_path(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t w,MarvelCookedBytes*out){
 MarvelProductMissionLaunch*l=u;if(!root(l)||!out||k!=MARVEL_NY_NATIVE_CHARACTER_SELECT||!l->complete||!l->requested||
   t!=l->ticket||!w||l->stage_data->globals->data->current_stage!=l->stage)return false;
 MarvelProductPostbootLoader*loader=&l->frontend->binding->loader;
 if(loader->target!=k||loader->old.kind!=MARVEL_NY_NATIVE_MISSION_SELECT||loader->old.actual_context!=l->context||
    SDL_AtomicGet(&loader->diagnostic_phase)!=22||!marvel_product_postboot_loader_owns_worker(loader,t,w)||
    !marvel_cooked_string_equals(l->requested_path,character_path))return false;
 *out=l->requested_path;return true;
}
