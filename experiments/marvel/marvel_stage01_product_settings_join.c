#include "marvel_stage01_product_settings_join.h"
#include <string.h>
static bool source_join(const MarvelStageDataCatalogOwner *catalog,const GameRunProductLaunchView *view,
    const MarvelStage01ProductSettingsOps *ops,MarvelCookedBytes *engine,MarvelCookedBytes *game)
{
    MarvelStageDataLiveSelection stage={0};
    if(!catalog || !catalog->story || !view || !ops || !ops->owns_global_source ||
        !ops->read_admitted_runtime_profile || !ops->owns_runtime_dispositions || !ops->owns_reached_consumers || !view->settings_generation ||
        !marvel_stage_data_read_live_selection(catalog,&stage) || !stage.original_story_handoff ||
        stage.stage_data!=view->stage_data || stage.catalog_generation!=view->catalog_generation ||
        stage.stage_context!=view->context || stage.stage_ticket!=view->ticket)
        return false;
    const MarvelNYStoryStartup *story=catalog->story;
    *engine=story->globals.engine_source;*game=story->globals.game_source;
    return story->buffers && engine->data && engine->data==story->buffers->engine.data &&
        engine->size && engine->size<=story->buffers->engine.size &&
        game->data && game->data==story->buffers->game.data && game->size &&
        game->size<=story->buffers->game.size &&
        ops->owns_global_source(ops->ctx,*engine,*game,view->settings_generation);
}
static bool table(const void *base,size_t size,const void *ptr,size_t offset,size_t count,size_t stride)
{
    const uintptr_t b=(uintptr_t)base,p=(uintptr_t)ptr;
    return base && ptr && size && size-1<=UINTPTR_MAX-b && p>=b && (size_t)(p-b)==offset &&
        offset<=size && count<=(size-offset)/stride;
}
static bool profile_join(const void *level,size_t extent,const MarvelProductLevelView *v)
{
    if(!level || extent<sizeof(LvlHeader) || !v || v->header!=level ||
        v->header->version!=LVL_VERSION_MARVEL || v->header->settingsOffset ||
        v->header->playerClassCount || !v->header->stringsOffset ||
        !table(level,extent,v->trailer,v->header->stringsOffset,1,sizeof *v->trailer))
        return false;
    const MarvelProductTrailer *t=v->trailer;
    const size_t at=v->header->stringsOffset;
    if(t->magic!=MARVEL_PRODUCT_TRAILER_MAGIC||t->version!=MARVEL_PRODUCT_TRAILER_VERSION||
        t->extent!=extent-at||t->metadata_only!=1||t->setting_count!=92||
        t->source_count!=MARVEL_PRODUCT_SOURCE_COUNT||
        t->sources_offset>extent-at||t->settings_offset>extent-at)
        return false;
    return table(level,extent,v->sources,at+t->sources_offset,t->source_count,sizeof *v->sources) &&
        table(level,extent,v->settings,at+t->settings_offset,t->setting_count,sizeof *v->settings);
}
static bool same_view(const MarvelProductLevelView *a,const MarvelProductLevelView *b)
{
    return a->header==b->header&&a->trailer==b->trailer&&a->sources==b->sources&&a->settings==b->settings&&
        a->sections==b->sections&&a->joins==b->joins&&a->attack_pools==b->attack_pools;
}
bool marvel_stage01_product_settings_attach(MarvelStage01ProductSettingsOwner *o,
    const MarvelStageDataCatalogOwner *catalog,const MarvelStage01ProductSettingsOps *ops,
    const GameRunProductLaunchView *view,const void *level,size_t extent,const LvlSettings **out)
{
    MarvelCookedBytes engine={0},game={0};
    if(!o||o->admitted||o->ops||!out||
        !source_join(catalog,view,ops,&engine,&game) ||
        !ops->read_admitted_runtime_profile(ops->ctx,level,extent,&o->profile) ||
        !profile_join(level,extent,&o->profile) ||
        !ops->owns_runtime_dispositions(ops->ctx,&o->profile) ||
        !marvel_stage01_combined_settings_match(&o->profile,game,engine,&o->combined))
        return false;
    const MarvelCombinedSettingsOps native={ops->ctx,ops->owns_reached_consumers};
    if(!marvel_stage01_combined_settings_materialize(&o->combined,&native,&o->projection))return false;
    o->catalog=catalog;o->ops=ops;o->level=level;o->extent=extent;o->generation=view->settings_generation;
    o->admitted=true;*out=&o->projection;return true;
}
bool marvel_stage01_product_settings_still_owned(const MarvelStage01ProductSettingsOwner *o,
    const GameRunProductLaunchView *view)
{
    MarvelCookedBytes engine={0},game={0};
    MarvelProductLevelView current={0};
    MarvelProductCombinedSettings combined={0};
    return o&&o->admitted&&view&&view->settings_generation==o->generation&&
        source_join(o->catalog,view,o->ops,&engine,&game)&&
        o->ops->read_admitted_runtime_profile(o->ops->ctx,o->level,o->extent,&current)&&
        profile_join(o->level,o->extent,&current)&&o->ops->owns_runtime_dispositions(o->ops->ctx,&current)&&same_view(&o->profile,&current)&&
        engine.data==o->combined.engine.data&&engine.size==o->combined.engine.size&&
        game.data==o->combined.game.data&&game.size==o->combined.game.size&&
        marvel_stage01_combined_settings_match(&current,game,engine,&combined)&&
        o->ops->owns_reached_consumers(o->ops->ctx,&combined);
}
void marvel_stage01_product_settings_retire(MarvelStage01ProductSettingsOwner *o)
{
    if(o)memset(o,0,sizeof *o);
}
