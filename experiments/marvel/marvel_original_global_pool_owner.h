#ifndef MARVEL_ORIGINAL_GLOBAL_POOL_OWNER_H
#define MARVEL_ORIGINAL_GLOBAL_POOL_OWNER_H
#include "scene.h"
#include "cooked_scene_read.h"
typedef struct MarvelOriginalGlobalPoolEntry {
 const ScenePool *actual_pool;
 uint64_t generation;
 const char *exact_key;
 bool persistent;
} MarvelOriginalGlobalPoolEntry;
typedef struct MarvelOriginalGlobalPoolOps {
 void *ctx;
 /* Actual single game-thread source ownership for original reentrant
  * GameObjectPoolManager dictionary lock scope. */
 bool (*read_current_game_thread)(void*,uint64_t*);
 /* Actual detached/active physical source class owner proof for this
  * exact stable pool/member allocation. No recursive dictionary checking. */
 bool (*owns_class_pool)(void*,const ScenePool*,uint64_t generation);
} MarvelOriginalGlobalPoolOps;
typedef struct MarvelOriginalGlobalPoolOwner {
 MarvelOriginalGlobalPoolEntry entries[SCENE_MAX_POOLS];
 size_t count,scope_depth;
 uint64_t source_generation,scope_thread;
 const MarvelOriginalGlobalPoolOps *ops;
 bool initialized,failed;
} MarvelOriginalGlobalPoolOwner;
bool marvel_original_global_pool_init(MarvelOriginalGlobalPoolOwner*,uint64_t source_generation,const MarvelOriginalGlobalPoolOps*);
bool marvel_original_global_pool_begin(void*);
bool marvel_original_global_pool_end(void*);
/* Actual persistent source GameObjectPoolManager AddPoolInternal registration,
 * or adopt an already real independently registered class pool at session
 * initialization. Must run inside the actual source lock scope. */
bool marvel_original_global_pool_register(void*,ScenePool*,uint64_t);
/* Source AddPool's global bool selects ContextManager content scope.
 * SceneInstance keys independently identify the class pools removed by
 * original GameObjectPoolManager.Uninit. Ordinary existing API remains
 * persistent/global=true; this explicit mode admits only actual
 * nonpersistent SceneInstance keys when persistent=false. */
bool marvel_original_global_pool_register_mode(void*,ScenePool*,uint64_t,bool persistent);
bool marvel_original_global_pool_owns(void*,const ScenePool*,uint64_t);
const MarvelOriginalGlobalPoolEntry *marvel_original_global_pool_find(MarvelOriginalGlobalPoolOwner*,MarvelCookedBytes exact_key);
bool marvel_original_global_pool_remove(MarvelOriginalGlobalPoolOwner*,const ScenePool*,uint64_t);
/* Original RemovePoolInner visits every stored GameObject.Uninit in list
 * order before removing dictionary/max entries. Initial class proof is
 * checked before the first visit; source Uninit legitimately invalidates
 * each member and the post-visit native live validator must not be used. */
bool marvel_original_global_pool_remove_original_instance(MarvelOriginalGlobalPoolOwner*,const ScenePool*,uint64_t,
    void*,bool(*)(void*,const ScenePool*,size_t,SceneObject*));
#endif
