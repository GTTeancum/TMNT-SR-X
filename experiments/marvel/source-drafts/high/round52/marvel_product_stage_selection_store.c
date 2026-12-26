#include "marvel_product_stage_selection_store.h"
#include <limits.h>
static bool fail(MarvelProductStageSelectionStore*o){if(o)o->failed=true;return false;}
static bool live(const MarvelProductStageSelectionStore*o)
{
 return o&&o->prepared&&!o->failed&&o->source&&o->source->owns_actual_source_store&&o->globals&&o->globals->constructed&&!o->globals->failed&&
   o->globals->data&&o->singletons&&o->globals->source_singletons==o->singletons&&o->singletons->globals==o->globals&&
   marvel_product_source_game_info_owns(o->singletons,o->singletons->game_info)&&o->runtime&&o->globals->stage_data_runtime==o->runtime&&
   o->runtime->globals==o->globals&&o->contexts&&o->flow&&o->flow->contexts==o->contexts&&
   o->flow->players==&o->globals->data->players&&o->flow->stages==&o->globals->data->stage_catalog;
}
static bool current(const MarvelProductStageSelectionStore*o,MarvelProductStageStoreKind kind,uint64_t*id)
{
 if(!live(o)||!id||kind>=MARVEL_STAGE_STORE_COUNT||!o->contexts->live||o->contexts->failed||
    o->contexts->story!=o->globals->data->story||!o->contexts->story||o->contexts->story->phase!=MARVEL_NY_STORY_READY||
    !o->contexts->ops||!o->contexts->ops->read_active)return false;
 MarvelNYNativeCurrentContext c={0};
 if(!o->contexts->ops->read_active(o->contexts->ops->ctx,&c)||!c.actual_context||
   c.actual_context!=o->contexts->current.actual_context||c.kind!=o->contexts->current.kind)return false;
 if(kind==MARVEL_STAGE_STORE_CHARACTER_RESET){
    if(c.kind!=MARVEL_NY_NATIVE_CHARACTER_SELECT||
       !marvel_ny_native_context_loader_current(o->contexts,c.kind,o->contexts->entered_ticket,c.actual_context))return false;
 }else if(o->contexts->loader_worker||o->contexts->pending||
    c.kind!=(kind==MARVEL_STAGE_STORE_MAIN_NO_PROLOGUE?MARVEL_NY_NATIVE_MAIN_MENU:MARVEL_NY_NATIVE_MISSION_SELECT))return false;
 *id=c.actual_context;return true;
}
static bool scope(const MarvelProductStageSelectionStore*o)
{
 uint64_t id=0;return o&&o->phase&&o->visit&&current(o,(MarvelProductStageStoreKind)o->kind,&id)&&id==o->context&&
   o->source->owns_actual_source_store(o->source->ctx,(MarvelProductStageStoreKind)o->kind,o->target,o->visit);
}
bool marvel_product_stage_selection_store_prepare(MarvelProductStageSelectionStore*o,const MarvelProductStageSelectionStoreOps*h,MarvelProductGlobalServices*g,MarvelProductSourceSingletons*s,MarvelProductStageDataRuntime*r,MarvelNYNativeContextOwner*c,MarvelFrontendFlow*f)
{
 if(!o||o->prepared||o->failed||!h||!h->ctx||!h->owns_actual_source_store||!g||!s||!r||!c||!f||
   g->source_singletons!=s||s->globals!=g||!g->data||g->data->current_stage||g->stage_data_runtime!=r||
   !marvel_product_stage_data_runtime_owns_loaded(r)||!marvel_stage01_product_global_ready(g->data)||
   f->contexts!=c||f->players!=&g->data->players||f->stages!=&g->data->stage_catalog)return false;
 *o=(MarvelProductStageSelectionStore){.source=h,.globals=g,.singletons=s,.runtime=r,.contexts=c,.flow=f,.prepared=true};
 return live(o)||fail(o);
}
bool marvel_product_stage_selection_store_owns_gameinfo_getter(const MarvelProductStageSelectionStore*o)
{return scope(o)&&o->phase==1&&o->globals->data->current_stage==o->previous;}
static bool owns_previous(void*u,const MarvelStageDataObject*d,uint64_t v)
{
 MarvelProductStageSelectionStore*o=u;
 return scope(o)&&o->phase==2&&!o->previous_done&&d&&d==o->previous&&v==o->visit&&
    o->globals->data->current_stage==d&&
    (!o->runtime->phase||(o->runtime->phase==3&&o->runtime->current==d&&o->runtime->current_visit==v));
}
bool marvel_product_stage_selection_store_owns_write(const MarvelProductStageSelectionStore*o,const MarvelStageDataObject*d)
{
 if(!scope(o)||o->phase!=3||d!=o->target||o->globals->data->current_stage!=o->previous||!o->previous_done)return false;
 if(!o->previous)return true;
 const MarvelProductStageDataRuntimeRow*r=marvel_product_stage_data_runtime_find(o->runtime,o->previous);
 return r&&o->previous_uninits<UINT_MAX&&r->uninit_visits==o->previous_uninits+1;
}
bool marvel_product_stage_selection_store_write(MarvelProductStageSelectionStore*o,MarvelProductStageStoreKind kind,const MarvelStageDataObject*d,uint64_t v)
{
 uint64_t id=0;
 if(!live(o)||o->phase||kind>=MARVEL_STAGE_STORE_COUNT||!v||!current(o,kind,&id)||
   (o->last_context[kind]==id&&v<=o->last_visit[kind])||
   (kind==MARVEL_STAGE_STORE_MAIN_NO_PROLOGUE?d!=NULL:d==NULL)||
   (d&&!marvel_product_stage_data_runtime_find(o->runtime,d))||
   !marvel_product_stage_data_runtime_owns_loaded(o->runtime)||
   !o->source->owns_actual_source_store(o->source->ctx,kind,d,v))return false;
 const MarvelStageDataObject*previous=o->globals->data->current_stage;
 const MarvelProductStageDataRuntimeRow*row=previous?marvel_product_stage_data_runtime_find(o->runtime,previous):NULL;
 if(previous&&(!row||row->uninit_visits==UINT_MAX))return false;
 /* Actual selected Character Reset re-stores genuine current selected
    StageData, including virtual prior.Uninit even when same pointer. */
 if(kind==MARVEL_STAGE_STORE_CHARACTER_RESET&&previous!=d)return false;
 o->kind=kind;o->context=id;o->visit=v;o->previous=previous;o->target=d;o->previous_done=false;
 o->previous_uninits=row?row->uninit_visits:0;o->phase=1;
 uint64_t actual=0;bool ok=marvel_product_source_game_info_get(o->singletons,&actual)&&actual==o->singletons->game_info&&scope(o);
 if(ok){o->phase=2;ok=!previous||marvel_product_stage_data_runtime_uninit_for_store(o->runtime,previous,v,o,owns_previous);}
 if(ok){o->previous_done=true;o->phase=3;
    ok=d?marvel_stage01_product_global_set_current_stage(o->globals->data,d):marvel_stage01_product_global_clear_current_stage(o->globals->data);}
 if(ok)ok=o->globals->data->current_stage==d&&scope(o)&&marvel_product_stage_data_runtime_owns_loaded(o->runtime);
 o->phase=0;o->context=0;o->visit=0;o->previous=NULL;o->target=NULL;o->previous_done=false;
 if(!ok||o->stores==UINT_MAX)return fail(o);
 ++o->stores;o->last_context[kind]=id;o->last_visit[kind]=v;return true;
}
