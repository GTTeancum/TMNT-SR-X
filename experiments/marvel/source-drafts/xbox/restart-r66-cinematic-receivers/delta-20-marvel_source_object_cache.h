#ifndef MARVEL_SOURCE_OBJECT_CACHE_H
#define MARVEL_SOURCE_OBJECT_CACHE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
/* Source ParisContentManager #9766 retained typed object dictionary +
 * loadingStack. No raw document or atlas pointer can stand in for Obj.
 * Actual source owner supplies manager identity and a verified object.
 * Callers serialize with the original process static Monitor. */
typedef struct MarvelSourceObjectCacheItem MarvelSourceObjectCacheItem;
typedef struct MarvelSourceObjectCacheList {
 MarvelSourceObjectCacheItem **rows;
 size_t count,capacity;
} MarvelSourceObjectCacheList;
struct MarvelSourceObjectCacheItem {
 char key[192],name[192];
 MarvelSourceObjectCacheList children;
 MarvelSourceObjectCacheItem *parent; /* borrowed source weak-reference target */
 const void*object;
 uint64_t object_identity,started_ms,elapsed_ms;
};
typedef struct MarvelSourceObjectCache {
 uint64_t manager,generation;
 MarvelSourceObjectCacheList loaded,stack;
 bool initialized,failed;
} MarvelSourceObjectCache;
/* Original manager .ctor creates dictionary and stack, not a postload
 * synthetic empty lookup. Restricted append/publish only; true Unload
 * and actual weak-reference collection semantics remain separate. */
bool marvel_source_object_cache_construct(MarvelSourceObjectCache*,uint64_t,uint64_t);
/* #9777 lowercase normalized path then literal "Reloadable" suffix
 * only for ReloadableTexture. Do not normalize the literal suffix. */
bool marvel_source_object_cache_reloadable_key(const char*,char out[192]);
bool marvel_source_object_cache_lookup(const MarvelSourceObjectCache*,const char*,const MarvelSourceObjectCacheItem**);
bool marvel_source_object_cache_owns_item(const MarvelSourceObjectCache*,const MarvelSourceObjectCacheItem*);
bool marvel_source_object_cache_begin(MarvelSourceObjectCache*,const char*,const char*,uint64_t,MarvelSourceObjectCacheItem**);
bool marvel_source_object_cache_publish(MarvelSourceObjectCache*,MarvelSourceObjectCacheItem*,const void*,uint64_t,uint64_t);
#endif
