#ifndef MARVEL_PRODUCT_COLLISION_FLAGS_H
#define MARVEL_PRODUCT_COLLISION_FLAGS_H
#include "marvel_stage01_product_global_services.h"
#include "marvel_original_global_pool_runtime.h"
#include <SDL_atomic.h>
/* One actual original CollisionManager static backing field in the
 * process. Source #13516/#13517 are direct static load/store; CLR false.
 * Shared before actor CommonOwner exists; no per-worker shadow flag. */
typedef struct MarvelProductCollisionFlagOwner {
    MarvelProductGlobalServices *globals;
    MarvelOriginalGlobalPoolRuntime *pools;
    SDL_atomic_t disabled;
    uint64_t generation;
    bool prepared;
} MarvelProductCollisionFlagOwner;
bool marvel_product_collision_flags_prepare(MarvelProductCollisionFlagOwner*,MarvelProductGlobalServices*,MarvelOriginalGlobalPoolRuntime*);
bool marvel_product_collision_flags_read(void*,bool*);
bool marvel_product_collision_flags_set(void*,bool);
/* Independent current actual source dictionary recursive ownership.
 * Acquires native recursive lock to inspect the logical lock scope
 * without unsynchronized cross-thread reads. No extra logical AddPool. */
bool marvel_product_collision_flags_owns_pool_scope(const MarvelProductCollisionFlagOwner*);
#endif
