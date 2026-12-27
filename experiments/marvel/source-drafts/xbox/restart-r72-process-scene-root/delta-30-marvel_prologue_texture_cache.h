#ifndef MARVEL_PROLOGUE_TEXTURE_CACHE_H
#define MARVEL_PROLOGUE_TEXTURE_CACHE_H
#include "marvel_prologue_diagnostic_reader.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueTextureCache MarvelPrologueTextureCache;
typedef struct MarvelPrologueTextureBacking {
 const void *native_texture; /* real native logical view, never sheet identity */
 uint64_t lease,generation;
 unsigned width,height;
} MarvelPrologueTextureBacking;
typedef struct MarvelPrologueTexture2D {
 MarvelProductContentContext manager;
 MarvelCookedBytes source_path;
 MarvelPrologueTextureBacking backing;
 uint64_t identity;
} MarvelPrologueTexture2D;
typedef struct MarvelPrologueWrapperProperties {
 size_t count; /* actual fresh empty instanceProperties object */
} MarvelPrologueWrapperProperties;
typedef struct MarvelPrologueReloadableTexture {
 MarvelProductContentContext manager;
 MarvelCookedBytes filename;
 MarvelPrologueTexture2D *texture;
 MarvelPrologueWrapperProperties *instance_properties;
 uint64_t identity;
 int64_t first_now,last_update;
 unsigned saved_data_scope;
 bool has_focus,initialized;
} MarvelPrologueReloadableTexture;
typedef enum MarvelPrologueTextureCacheType {MPT_RELOADABLE=1,MPT_TEXTURE2D} MarvelPrologueTextureCacheType;
typedef enum MarvelPrologueTextureCacheVisit {MPT_SELECT=1,MPT_LOOKUP_HIT,MPT_REPLACEMENT_CHECK,MPT_MISS_NOTICE,MPT_DLC_MISS,MPT_BINARY_LOOKUP,MPT_RAWDATA_MISS,MPT_JSON_LOOKUP,MPT_NATIVE_LOAD,MPT_COMPLETE_NOTICE} MarvelPrologueTextureCacheVisit;
typedef struct MarvelPrologueTextureCacheOps {
 void *ctx;
 /* Actual R81 path setter source occurrence, not simply a matching string. */
 bool(*owns_path_setter)(void*,const MarvelPrologueTextureCache*,const MarvelProloguePhysicalTexture*,MarvelCookedBytes);
 /* Mandatory genuine complete relevant prior dictionary and stack
    provenance. Current R62/R63 first global item is NOT sufficient.
    No synthetic empty current/local/Scene cache or inferred miss. */
 bool(*owns_cache_coverage)(void*,const MarvelPrologueTextureCache*,MarvelProductContentContext,const MarvelSourceObjectCache*);
 bool(*owns_scene_item)(void*,const MarvelPrologueTextureCache*,const MarvelSourceObjectCacheItem*,uint64_t);
 /* Real original default-overload select/asset pack/debug notice/DLC
    lookup/complete notice. A root cannot omit source reach. */
 bool(*visit_load)(void*,const MarvelPrologueTextureCache*,const MarvelProloguePhysicalTexture*,MarvelCookedBytes,MarvelProductContentContext,MarvelPrologueTextureCacheType,MarvelPrologueTextureCacheVisit);
 bool(*next_identity)(void*,const MarvelPrologueTextureCache*,const void*,uint64_t*);
 bool(*owns_identity)(void*,const MarvelPrologueTextureCache*,const void*,uint64_t);
 bool(*load_native_texture)(void*,const MarvelPrologueTextureCache*,const MarvelProloguePhysicalTexture*,MarvelProductContentContext,MarvelCookedBytes,uint64_t,MarvelPrologueTextureBacking*);
 bool(*owns_native_texture)(void*,const MarvelPrologueTextureCache*,const MarvelProloguePhysicalTexture*,MarvelProductContentContext,MarvelCookedBytes,uint64_t,const MarvelPrologueTextureBacking*);
} MarvelPrologueTextureCacheOps;
struct MarvelPrologueTextureCache {
 const MarvelPrologueTextureCacheOps *ops;
 MarvelPrologueSceneContentLoad *content;
 const MarvelPrologueDiagnosticReader *reader;
 const MarvelSourceObjectCacheItem *scene_item;
 MarvelPrologueTexture2D *texture2d[2];
 MarvelPrologueReloadableTexture *wrapper[2];
 const MarvelProloguePhysicalTexture *actors[2];
 unsigned count;
 const MarvelProloguePhysicalTexture *inflight_actor;
 const MarvelSourceObjectCacheItem *inflight_item;
 MarvelProductContentContext inflight_manager;
 MarvelPrologueTextureCacheType inflight_type;
 MarvelPrologueTextureCacheVisit inflight_visit;
 uint64_t inflight_identity;
 bool prepared,entered,failed;
};
/* Actual same R57 diagnostic read/Scene ObjectCacheItem, after real
   constructor. No partial root substitution or native lease creation. */
bool marvel_prologue_texture_cache_prepare(MarvelPrologueTextureCache*,const MarvelPrologueTextureCacheOps*,MarvelPrologueSceneContentLoad*,const MarvelPrologueDiagnosticReader*,const MarvelSourceObjectCacheItem*);
/* Actual pending inner Texture2D #9791/#9793 source visit BEFORE
   underlying object allocation, or real same item during native load.
   Root prior-cache/source ownership remains independently mandatory. */
bool marvel_prologue_texture_cache_owns_fallback(const MarvelPrologueTextureCache*,const MarvelProloguePhysicalTexture*,MarvelProductContentContext,MarvelCookedBytes,MarvelPrologueTextureCacheVisit);
bool marvel_prologue_texture_cache_load(MarvelPrologueTextureCache*,MarvelProloguePhysicalTexture*,MarvelCookedBytes,MarvelPrologueTextureLease*);
bool marvel_prologue_texture_cache_owns(const MarvelPrologueTextureCache*,const MarvelProloguePhysicalTexture*,const MarvelPrologueTextureLease*);
#endif
#endif
