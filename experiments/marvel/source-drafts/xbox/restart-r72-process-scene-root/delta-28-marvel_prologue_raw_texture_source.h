#ifndef MARVEL_PROLOGUE_RAW_TEXTURE_SOURCE_H
#define MARVEL_PROLOGUE_RAW_TEXTURE_SOURCE_H
#include "marvel_prologue_texture_cache.h"
#include "marvel_prologue_first_static_backing.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueRawTextureSource MarvelPrologueRawTextureSource;
typedef struct MarvelPrologueRawTextureOps {
 void *ctx;
 /* True same actual application, existing R57 diagnostic call/cache and
    actual R94 physical backing root. No substitute synthetic manager. */
 bool(*owns_actual_root)(void*,const MarvelPrologueRawTextureSource*);
 /* Exact original #9777 fallback: actual DLC miss already reached,
    source RawDataMode false, #9791 ParisBinary and #9793 JSON miss via
    actual static #9795 _manifestFiles; LoadRawData default null, then
    framework ContentManager.Load<Texture2D> and #9780 first .zxnb.
    Must be actual same source manager/key/visit, not DVD-subset absence. */
 bool(*owns_original_xnb_route)(void*,const MarvelPrologueRawTextureSource*,const MarvelProloguePhysicalTexture*,MarvelProductContentContext,MarvelCookedBytes,uint64_t);
} MarvelPrologueRawTextureOps;
typedef struct MarvelPrologueRawTextureSlot {
 const MarvelProloguePhysicalTexture *actor;
 const MarvelSourceObjectCacheItem *item;
 MarvelProductContentContext manager;
 MarvelCookedBytes key,raw;
 const MarvelPrologueFirstStaticLogical *logical;
 uint64_t generation,identity;
 bool accepted;
} MarvelPrologueRawTextureSlot;
struct MarvelPrologueRawTextureSource {
 const MarvelPrologueRawTextureOps *ops;
 const MarvelPrologueTextureCache *cache;
 MarvelPrologueFirstStaticBacking *physical;
 MarvelPrologueRawTextureSlot slots[2];
 bool prepared,failed;
};
/* Bind only at the real R57 source Read, real typed source cache item and
   real already-qualified R94 backing metadata. No raw or atlas load yet. */
bool marvel_prologue_raw_texture_prepare(MarvelPrologueRawTextureSource*,const MarvelPrologueRawTextureOps*,const MarvelPrologueTextureCache*,MarvelPrologueFirstStaticBacking*);
/* Exact R64 callback signatures; actual root can forward ctx to this
   owner. Opens raw source only during real inner Texture2D occurrence. */
bool marvel_prologue_raw_texture_load(void*,const MarvelPrologueTextureCache*,const MarvelProloguePhysicalTexture*,MarvelProductContentContext,MarvelCookedBytes,uint64_t,MarvelPrologueTextureBacking*);
bool marvel_prologue_raw_texture_owns(void*,const MarvelPrologueTextureCache*,const MarvelProloguePhysicalTexture*,MarvelProductContentContext,MarvelCookedBytes,uint64_t,const MarvelPrologueTextureBacking*);
/* Exact R94 callback helpers. Root independently verifies its actual
   registration/metadata/native-file/physical-sheet and retirement.
   These helpers never call the backing's owns() recursively. */
bool marvel_prologue_raw_texture_owns_load(void*,const MarvelPrologueFirstStaticBacking*,MarvelCookedBytes,MarvelCookedBytes,uint64_t,uint64_t,uint64_t);
bool marvel_prologue_raw_texture_owns_raw(void*,const MarvelPrologueFirstStaticBacking*,MarvelCookedBytes,MarvelCookedBytes,uint64_t,uint64_t);
bool marvel_prologue_raw_texture_owns_logical(void*,const MarvelPrologueFirstStaticBacking*,const MarvelPrologueFirstStaticLogical*);
/* No raw release here: original #9786 typed cache/source disposal still
   needs actual retained disposal-list authority, including failed Reads. */
#endif
#endif
