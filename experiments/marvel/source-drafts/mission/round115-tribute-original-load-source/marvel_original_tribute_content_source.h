#ifndef MARVEL_ORIGINAL_TRIBUTE_CONTENT_SOURCE_H
#define MARVEL_ORIGINAL_TRIBUTE_CONTENT_SOURCE_H
#include "marvel_original_tribute_texture_source.h"
#if defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_TEXTURE_SOURCE)
typedef struct MarvelOriginalTributeContentSource MarvelOriginalTributeContentSource;
typedef enum MarvelTributeContentPhase {
 MTC_SELECT=1,MTC_REPLACEMENT,MTC_NOTICE,MTC_DLC,MTC_BINARY,MTC_RAW,MTC_READER,MTC_END_READ,MTC_PUBLISH,MTC_TEXTURES,MTC_COMPLETE
} MarvelTributeContentPhase;
typedef struct MarvelOriginalTributeContentOps {
 void*ctx;
 /* Actual #1834 first Logo source call entered before existing legacy
    asset lock. Original Animator2d.SetAnimationSetPath false/first
    LoadAnimationData, actual worker/renderer source, original static
    Monitor and complete relevant prior source cache/manifest history.
    Pure root ownership, not a substitute typed read/native backing. */
 bool(*owns_actual_call)(void*,const MarvelOriginalTributeContentSource*,MarvelTributeContentPhase);
 bool(*owns_actual_cache_history)(void*,const MarvelOriginalTributeContentSource*,MarvelProductContentContext,const MarvelSourceObjectCache*);
 /* Source texture exact later phase/root validation and actual native
    physical owner. No art/request invented by this source owner. */
 bool(*owns_actual_texture_phase)(void*,const MarvelOriginalTributeTextureSource*,MarvelTributeTexturePhase);
 bool(*owns_actual_native_input)(void*,const MarvelOriginalTributeTextureSource*);
 bool(*allocate_actual_texture)(void*,MarvelOriginalTributeTextureSource*);
 bool(*upload_actual_texture)(void*,MarvelOriginalTributeTextureSource*,MarvelCookedBytes);
 bool(*owns_actual_texture)(void*,const MarvelOriginalTributeTextureSource*,bool);
} MarvelOriginalTributeContentOps;
struct MarvelOriginalTributeContentSource {
 const MarvelOriginalTributeContentOps*ops;
 MarvelProductFrontendDiscProvider*disc;
 MarvelProductProcessCtor*process;
 MarvelOriginalBinaryReaders*binary;
 const struct MarvelProductBootRenderer*renderer;
 SDL_mutex*monitor;
 MarvelProductContentContext manager;
 MarvelSourceObjectCache*cache;
 MarvelSourceObjectCacheItem*item;
 const MarvelOriginalBinaryReader*reader;
 MarvelOriginalTributeAnimatorSource animator;
 MarvelOriginalTributeAnimatorOps animator_ops;
 MarvelOriginalTributeTextureSource texture;
 MarvelOriginalTributeTextureOps texture_ops;
 uint8_t raw[274],decoded[1062];
 MarvelCookedBytes decoded_source;
 uint64_t context,ticket,worker;
 SDL_threadID thread;
 unsigned phase;
 bool entered,locked,raw_verified,failed,complete;
};
/* True first Logo typed source outer path. Caller must own actual
   #1834 source invocation; no native visual entry or source state advance. */
bool marvel_original_tribute_content_load(MarvelOriginalTributeContentSource*,const MarvelOriginalTributeContentOps*,MarvelProductFrontendDiscProvider*,MarvelOriginalBinaryReaders*,const struct MarvelProductBootRenderer*);
bool marvel_original_tribute_content_owns_route(const MarvelOriginalTributeContentSource*,MarvelTributeContentPhase);
/* Borrow existing exact source bytes only after actual full typed and
   plain source load, not a second legacy local_content_read. */
bool marvel_original_tribute_content_owns_source(const MarvelOriginalTributeContentSource*,MarvelCookedBytes*);
#endif
#endif
