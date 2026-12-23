#include "marvel_stage01_product_attack_join.h"

static bool join(const MarvelStageDataCatalogOwner *catalog,
    const MarvelNativeAttackOwner *attack,const GameRunProductLaunchView *view)
{
    MarvelStageDataLiveSelection selection={0};
    if (!catalog || !catalog->story || !attack || !view ||
        !marvel_stage_data_read_live_selection(catalog,&selection) ||
        !selection.original_story_handoff || selection.stage_data!=view->stage_data ||
        selection.catalog_generation!=view->catalog_generation ||
        selection.stage_context!=view->context || selection.stage_ticket!=view->ticket ||
        !view->settings_generation || attack->source_generation!=view->settings_generation ||
        !marvel_native_attack_owner_still_live(attack) ||
        !attack->list.attacks || attack->list.count<=0 ||
        attack->catalog.count!=(size_t)attack->list.count)
        return false;
    const MarvelNYStoryStartup *s=catalog->story;
    const MarvelCookedBytes source=s->globals.game_source;
    return source.data && source.size &&
        source.data==s->buffers->game.data && source.size<=s->buffers->game.size &&
        source.data==attack->settings_source.data && source.size==attack->settings_source.size;
}
bool marvel_stage01_product_attack_attach(const MarvelStageDataCatalogOwner *catalog,
    const MarvelNativeAttackOwner *attack,GameRunProductLaunchView *view)
{
    if (!view || view->attack_generation || view->attacks.attacks || view->attacks.count ||
        !join(catalog,attack,view))
        return false;
    view->attacks=attack->list;
    view->attack_generation=attack->source_generation;
    return true;
}
bool marvel_stage01_product_attack_still_owned(const MarvelStageDataCatalogOwner *catalog,
    const MarvelNativeAttackOwner *attack,const GameRunProductLaunchView *view)
{
    return join(catalog,attack,view) && view->attack_generation==attack->source_generation &&
        view->attacks.attacks==attack->list.attacks && view->attacks.count==attack->list.count;
}
