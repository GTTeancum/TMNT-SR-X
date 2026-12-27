#ifndef MARVEL_ORIGINAL_TRIBUTE_ANIMATOR_SOURCE_H
#define MARVEL_ORIGINAL_TRIBUTE_ANIMATOR_SOURCE_H
#include "cooked_animation_read.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelTributeSourceFrame {
 uint64_t identity,lists[4],dicts[3];
 MarvelCookedFrame source;
 bool read;
} MarvelTributeSourceFrame;
typedef struct MarvelTributeSourceAnimator {
 uint64_t identity,collections[5],clip_identity,frame_list;
 MarvelCookedBytes decoded,filename,path;
 MarvelCookedAnimatorMeta meta;
 MarvelCookedClip clip;
 MarvelTributeSourceFrame frames[21];
 unsigned frame_ctor,frame_count,texture_count;
 const void*textures[1];
 bool shader_palette_enabled,clip_read,read,initialized,failed;
} MarvelTributeSourceAnimator;
/* Exact first authored source data constructor/read leaf. An explicit
   host fixture may supply test object IDs; the actual root wrapper below
   requires real original Logo source reader/cache/worker scope. */
bool marvel_tribute_source_animator_read_fields(MarvelTributeSourceAnimator*,MarvelCookedBytes,void*,bool(*)(void*,uint64_t*));
#endif
#if defined(TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT) && defined(TMNX_MARVEL_BINARY_READER_SOURCE)
#include "marvel_original_binary_readers.h"
typedef struct MarvelOriginalTributeAnimatorSource MarvelOriginalTributeAnimatorSource;
typedef struct MarvelOriginalTributeAnimatorOps {
 void*ctx;
 /* True first source #1834 current Logo source and #10502 Binary
    ContentManager.Read in actual local typed cache. Independent source
    raw file SHA/EOF/decoder + complete preceding source cache and
    exact actual #10505 reader occurrence; not the native ANM metadata. */
 bool(*owns_actual_read)(void*,const MarvelOriginalTributeAnimatorSource*,MarvelCookedBytes);
} MarvelOriginalTributeAnimatorOps;
struct MarvelOriginalTributeAnimatorSource {
 const MarvelOriginalTributeAnimatorOps*ops;
 MarvelProductProcessCtor*process;
 MarvelProductFrontendDiscProvider*disc;
 MarvelOriginalBinaryReaders*binary;
 const MarvelOriginalBinaryReader*reader;
 MarvelProductContentContext manager;
 MarvelSourceObjectCache*cache;
 MarvelSourceObjectCacheItem*item;
 MarvelTributeSourceAnimator data;
 uint64_t context,ticket,worker;
 SDL_threadID thread;
 bool entered,read,failed;
};
/* Original #1997 first true read while retained exact source item is
   still unpublished. Returns actual retained typed object, not cooked
   bytes/atlas. Original caller publishes only after #10502 EndRead. */
bool marvel_original_tribute_animator_read(MarvelOriginalTributeAnimatorSource*,const MarvelOriginalTributeAnimatorOps*,MarvelProductProcessCtor*,MarvelProductFrontendDiscProvider*,MarvelOriginalBinaryReaders*,const MarvelOriginalBinaryReader*,MarvelProductContentContext,MarvelSourceObjectCacheItem*,MarvelCookedBytes);
bool marvel_original_tribute_animator_owns_read(const MarvelOriginalTributeAnimatorSource*,const void*,uint64_t,MarvelCookedBytes);
#endif
#endif
