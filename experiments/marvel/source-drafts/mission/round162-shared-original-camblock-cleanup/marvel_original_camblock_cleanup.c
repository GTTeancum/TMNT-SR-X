#include "marvel_original_camblock_cleanup.h"
#include <stddef.h>
static bool content(const MarvelOriginalCamBlockCleanupOps *ops, void *ctx, const MarvelOriginalCamBlock *self, MarvelOriginalWaveContent **out)
{
    *out=NULL;
    return ops->get_wave_content && ops->get_wave_content(ctx,self,out) && *out;
}
bool marvel_original_camblock_cleanup_wave(const MarvelOriginalCamBlockCleanupOps *ops, void *ctx, const MarvelOriginalCamBlock *self)
{
    MarvelOriginalWaveContent *list=NULL;
    int32_t count;
    if (!ops || !self || !content(ops,ctx,self,&list) || !ops->get_count || !ops->get_count(ctx,list,&count) || count<0) return false;
    for (int32_t i=count-1;i>=0;--i) {
        const MarvelOriginalGameObject2d *obj=NULL;
        bool keep;
        if (!content(ops,ctx,self,&list) || !ops->get_item || !ops->get_item(ctx,list,i,&obj) ||
            !marvel_original_camblock_should_count_wave_object(&ops->wave_object,ctx,obj,&keep)) return false;
        if (!keep && (!content(ops,ctx,self,&list) || !ops->remove_at || !ops->remove_at(ctx,list,i))) return false;
    }
    return ops->set_force_delay_next_wave && ops->set_force_delay_next_wave(ctx,self,false);
}
