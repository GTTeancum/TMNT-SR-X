#include "marvel_stage01_repeat_common_active.h"
bool marvel_stage01_product_common_repeat_reset_active(MarvelStage01ProductCommonOwner*o,MarvelStage01RoomOwner*r,uint64_t visit,
 void*ctx,bool(*owns)(void*,const MarvelStage01RoomOwner*,uint64_t))
{
    MarvelCommonContext c;
    /* First Init stores Active once, first Scene.Reset second store.
     * Repeat ordinal2 therefore reaches third actual Active write.
     * Never require source physical count==authored: original repeat
     * begins before non-saveable pooled/transient actor removal. */
    if(!o||!r||o->failed||o->pre_context||o->room!=r||o->active!=r->scene||visit<2||
       visit==UINT64_MAX||o->active_scene_stores!=visit||
       o->collision_invalidation_disabled||!owns||!owns(ctx,r,visit)||
       !marvel_stage01_product_common_read_context(o,&c)||c.active_scene!=r->scene||c.room_generation!=r->room_generation||
       c.editor||c.network_connected)return false;
    o->messages_disabled=false;
    o->active=r->scene;++o->active_scene_stores;
    return marvel_stage01_product_common_read_context(o,&c)&&c.active_scene==r->scene&&c.room_generation==r->room_generation&&
        !c.scene_messages_disabled&&owns(ctx,r,visit);
}
