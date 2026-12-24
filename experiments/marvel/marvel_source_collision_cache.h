#ifndef MARVEL_SOURCE_COLLISION_CACHE_H
#define MARVEL_SOURCE_COLLISION_CACHE_H
#include "scene.h"
/* Original CollisionManager.Init enum Contains NONE, eleven single bit
 * types, ALL. UpdateBodiesCache enumerates those single-bit keys. */
enum {MARVEL_SOURCE_COLLISION_TYPE_BITS=11};
typedef struct MarvelSourceCollisionBodyRef {
    void *actual_body; /* actual source native physical backing owner */
    SceneObject *object;
    uint64_t allocation;
} MarvelSourceCollisionBodyRef;
typedef struct MarvelSourceCollisionBodyState {
    const Scene *owner_scene;
    uint16_t mask,type;
    bool enabled,link_with_collided_objects;
} MarvelSourceCollisionBodyState;
typedef struct MarvelSourceCollisionCacheOps {
    void *ctx;
    /* Actual retained physical body allocation and its source owner
     * state, even when disabled/withdrawn from active Scene. */
    bool (*read)(void *,const MarvelSourceCollisionBodyRef *,MarvelSourceCollisionBodyState *);
    bool (*cleanup_linked_children)(void *,const MarvelSourceCollisionBodyRef *);
} MarvelSourceCollisionCacheOps;
typedef struct MarvelSourceCollisionList {
    MarvelSourceCollisionBodyRef *rows;
    size_t count,capacity;
} MarvelSourceCollisionList;
typedef struct MarvelSourceCollisionCache {
    const Scene *active_scene;
    uint64_t scene_generation,update_visits,reset_visits;
    /* Original CollisionManager.Reset timing and TestBodyCollisions
     * counters. Reset is distinct from Tick and pending invalidations. */
    double collision_peak_time,total_collision_time;
    int32_t total_collision_count;
    uint32_t body_collision_tests,body_collision_count;
    const MarvelSourceCollisionCacheOps *ops;
    MarvelSourceCollisionList invalidated,active,need_test,type[MARVEL_SOURCE_COLLISION_TYPE_BITS];
    MarvelSourceCollisionBodyRef *storage;
    size_t capacity;
    bool prepared,failed,updating;
} MarvelSourceCollisionCache;
/* Real original ordered lifetime body cache; caller retains all referenced
 * source allocation records even for disabled need-test entries until
 * actual source cache reset. No cast of native pointer as source ID. */
bool marvel_source_collision_cache_prepare(MarvelSourceCollisionCache *,const Scene *,uint64_t,
    const MarvelSourceCollisionCacheOps *,size_t capacity);
bool marvel_source_collision_cache_invalidate(MarvelSourceCollisionCache *,MarvelSourceCollisionBodyRef,bool source_disable_invalidate);
/* Original first two list clears, then separate timing reset after
 * source attack/defender/enemy/friendly list reset. Pending invalidations
 * and _cacheNeedTest are deliberately retained. */
bool marvel_source_collision_cache_reset_body_lists(MarvelSourceCollisionCache*,const Scene*,uint64_t);
bool marvel_source_collision_cache_reset_timing(MarvelSourceCollisionCache*,const Scene*,uint64_t);
bool marvel_source_collision_cache_update(MarvelSourceCollisionCache *,const Scene *,uint64_t);
bool marvel_source_collision_cache_read(MarvelSourceCollisionCache *,const MarvelSourceCollisionBodyRef *,MarvelSourceCollisionBodyState *);
void marvel_source_collision_cache_release(MarvelSourceCollisionCache *);
#endif
