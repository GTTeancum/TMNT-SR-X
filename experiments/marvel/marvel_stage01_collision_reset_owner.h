#ifndef MARVEL_STAGE01_COLLISION_RESET_OWNER_H
#define MARVEL_STAGE01_COLLISION_RESET_OWNER_H
#include "marvel_source_collision_frame.h"
#include "marvel_source_gameobject_collision_cache.h"
/* Actual same CollisionManager and retained source physical allocation domain
 * across Scene.Init's internal Reset and Stage.Reset's second Scene.Reset.
 * No new cache construction, registry relabel, or synthesized invalidations. */
typedef struct MarvelStage01CollisionResetReceipt {
    uint64_t visit,room_generation,body_updates_before,body_updates_after;
    size_t pending_rigid_before,pending_rigid_after,pending_objects_before,pending_objects_after;
    size_t active,need_test,type[MARVEL_SOURCE_COLLISION_TYPE_BITS];
    uint32_t tests,contacts;
    bool editor,completed;
} MarvelStage01CollisionResetReceipt;
typedef struct MarvelStage01CollisionResetOwner {
    MarvelStage01CommonRuntime *runtime;
    Scene *scene; uint64_t room_generation;
    const MarvelSourceCollisionFrameOps *frame;
    void *source_ctx;
    /* Must prove the actual current source Scene.Reset visit, subsequent
     * DamageDisplay.Reset, original active source Scene and ordinal. */
    bool (*owns_reached_reset)(void*,const Scene*,uint64_t,uint64_t);
    MarvelStage01CollisionResetReceipt first,last;
    bool prepared,failed,in_visit;
} MarvelStage01CollisionResetOwner;
/* Prepare before FIRST original CollisionManager.Reset, once caches installed.
 * The original body/cache owner must retain actual physical allocation
 * backing for pending detached/withdrawn source references. */
bool marvel_stage01_collision_reset_prepare(MarvelStage01CollisionResetOwner*,MarvelStage01CommonRuntime*,
 Scene*,uint64_t,const MarvelSourceCollisionFrameOps*,void*,bool(*)(void*,const Scene*,uint64_t,uint64_t));
bool marvel_stage01_collision_reset_visit(MarvelStage01CollisionResetOwner*,Scene*,uint64_t,uint64_t,
 MarvelStage01CollisionResetReceipt*);
#endif
