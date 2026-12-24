#ifndef MARVEL_STAGE01_LOGICAL_INVALIDATION_OWNER_H
#define MARVEL_STAGE01_LOGICAL_INVALIDATION_OWNER_H
#include "marvel_stage01_class_local_scope.h"
#include "marvel_source_gameobject_collision_cache.h"
#ifndef TMNX_MARVEL_ORIGINAL_INVALIDATION
#error Original native Scene invalidation hook is required
#endif
/* Retained actual source CollisionManager GameObject cache. Install before
 * any source class constructors, never on a stock scene. Query ops must
 * prove original virtual source role, body, and attack/defender geometry. */
typedef struct MarvelStage01LogicalInvalidationOwner {
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01SourceRegistry *registry;
    SceneOriginalInvalidationOps native;
    MarvelSourceGameObjectCollisionCache cache;
    uint64_t room_generation,physical_visits,texture_visits;
    bool prepared,failed;
} MarvelStage01LogicalInvalidationOwner;
bool marvel_stage01_logical_invalidation_prepare(MarvelStage01LogicalInvalidationOwner*,
    MarvelStage01ProductCommonOwner*,MarvelStage01SourceRegistry*,const MarvelSourceGameObjectCacheOps*,size_t);
bool marvel_stage01_logical_invalidation_prepare_reset_only(MarvelStage01LogicalInvalidationOwner*,
    MarvelStage01ProductCommonOwner*,MarvelStage01SourceRegistry*,const MarvelSourceGameObjectCacheOps*,size_t);
bool marvel_stage01_logical_invalidation_texture(void*,const MarvelStage01ClassLocalScope*,size_t);
bool marvel_stage01_logical_invalidation_texture_original(MarvelStage01LogicalInvalidationOwner*,size_t);
bool marvel_stage01_logical_invalidation_reset_lists(MarvelStage01LogicalInvalidationOwner*);
/* Actual owner teardown only after native Scene membership is empty and
 * original source object retirement completed; this is not a source Reset. */
bool marvel_stage01_logical_invalidation_release(MarvelStage01LogicalInvalidationOwner*,Scene*);
#endif
