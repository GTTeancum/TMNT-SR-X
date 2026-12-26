#include "marvel_product_main_prologue_stage_lookup.h"
static bool root(const MarvelProductMainPrologueStageLookup*r){
 if(!r||!r->prepared||!r->switch_owner||!r->stage_list||!r->stage_list->globals)return false;
 const MarvelProductMainStorySwitch*o=r->switch_owner;
 const MarvelProductStageDataRuntime*l=r->stage_list;
 const MarvelProductGlobalServices*g=l->globals;
 return o->prepared&&!o->failed&&o->binding&&o->binding->bound&&!o->binding->main_only&&
    o->binding->app&&!o->binding->app->main_only&&o->binding->app->globals==g&&
    o->store&&o->store->prepared&&!o->store->failed&&o->store->globals==g&&o->store->runtime==l&&
    o->store->contexts==o->binding->app->contexts&&g->stage_data_runtime==l&&
    g->stage_challenges==l->children&&g->data&&g->data->stage_loaded&&
    g->data->stage_catalog.generation==r->stage_generation&&l->catalog_generation==r->stage_generation&&
    g->receipt[MARVEL_GLOBAL_STAGE_LIST]==r->stage_generation&&
    marvel_product_stage_data_runtime_owns_loaded(l);
}
bool marvel_product_main_prologue_stage_lookup_prepare(MarvelProductMainPrologueStageLookup*r,
 const MarvelProductMainStorySwitch*o,const MarvelProductStageDataRuntime*l){
 if(!r||r->prepared||!o||!o->binding||!o->binding->app||o->binding->app->handed_off||!l||!l->catalog_generation)return false;
 MarvelProductMainPrologueStageLookup q={.switch_owner=o,.stage_list=l,.stage_generation=l->catalog_generation,.prepared=true};
 if(!root(&q))return false;*r=q;return true;
}
bool marvel_product_main_prologue_stage_lookup_read(void*u,const MarvelProductMainStorySwitch*o,const MarvelStageDataObject**out){
 MarvelProductMainPrologueStageLookup*r=u;
 if(!out||!root(r)||o!=r->switch_owner||!o->from_popup||!o->prompt_live||o->raw_result!=32||
    !o->visit||o->visit<=r->last_visit||r->last||r->getter_visits||r->find_visits||
    !marvel_product_main_story_switch_owns_occurrence(o,MARVEL_MAIN_STORY_PROMPT_YES_STAGE))return false;
 /* Original ParisEngine #10753 non-null actual StageList.Singleton
  * returns same previously loaded source StageList, no Load/recreation.
  * #10754 get_Items returns its actual ordered list; #10762 List.Find
  * first original name equality, not authored Index or fabricated ID. */
 const MarvelProductStageDataRuntime*l=r->stage_list;
 const MarvelStageDataCatalogOwner*c=&l->globals->data->stage_catalog;
 if(l->count!=c->count||!l->count)return false;
 ++r->getter_visits;
 const MarvelStageDataObject*d=NULL;
 size_t visited=0;
 for(size_t i=0;i<l->count;i++){
    const MarvelProductStageDataRuntimeRow*q=l->rows+i;
    const MarvelStageDataObject*a=marvel_stage_data_catalog_at(c,i);
    if(!a||q->actual!=a||!a->handle||q->init_visits!=1||q->setup_visits!=1)return false;
    ++visited;
    if(marvel_cooked_string_equals(a->occurrence.row.name,"Prologue")){if(!q->is_prologue)return false;d=a;break;}
 }
 if(!d||!marvel_product_main_story_switch_owns_occurrence(o,MARVEL_MAIN_STORY_PROMPT_YES_STAGE))return false;
 r->last=d;r->last_visit=o->visit;r->visited_rows=visited;++r->find_visits;
 *out=d;return true;
}
