#ifndef MARVEL_PROLOGUE_RUSHER_PLAIN_TEXTURE_H
#define MARVEL_PROLOGUE_RUSHER_PLAIN_TEXTURE_H
#include "marvel_prologue_rusher_content_source.h"
#include "marvel_source_graphics_resources.h"
#include "anim.h"
#if defined(TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT) && defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE)
typedef struct MarvelRusherPlainTextureOwner MarvelRusherPlainTextureOwner;
typedef enum {MRT_SELECT=1,MRT_REPLACE,MRT_NOTICE,MRT_DLC,MRT_BINARY_MISS,MRT_RAW_MISS,MRT_JSON_MISS,MRT_XNB,MRT_DEVICE,MRT_NATIVE,MRT_DONE} MarvelRusherTextureVisit;
typedef struct MarvelRusherPlainTextureOps {
 void*ctx;
 /* Real original route/AssetPack/debug/notice/DLC/manifest/RawData
    source visits. No fixture success or source flag inference. */
 bool(*visit)(void*,const MarvelRusherPlainTextureOwner*,MarvelRusherTextureVisit);
 /* Exact #4260 actual IServiceProvider.GetService(IGraphicsDeviceService)
    and its GraphicsDevice from same GameServiceContainer. Independently
    prove actual source registered service and renderer/device owner.
    Native C3D device presence alone is NOT this source authority. */
 bool(*read_actual_graphics_device)(void*,const MarvelRusherPlainTextureOwner*,const MarvelSourceGameServices*,const void**,uint64_t*);
} MarvelRusherPlainTextureOps;
typedef struct MarvelRusherPlainTexture {
 uint64_t identity,resource,lease;
 MarvelCookedBytes raw,decoded;
 C3D_Tex native;
 MarvelSourceGraphicsResourceLink link;
 unsigned width,height;
 bool registered,live;
} MarvelRusherPlainTexture;
struct MarvelRusherPlainTextureOwner {
 const MarvelRusherPlainTextureOps*ops;
 MarvelPrologueRusherContent*content;
 const MarvelDiagnosticRusher*rusher;
 const MarvelDiagnosticRusherRead*read;
 MarvelProductContentContext manager;
 MarvelSourceObjectCache*typed;
 MarvelSourceObjectCacheItem*item;
 MarvelSourceFnaManager*fna;
 MarvelSourceFnaCache*fna_cache;
 MarvelSourceGraphicsResources*graphics;
 MarvelRusherPlainTexture texture;
 char source_key[192];
 MarvelRusherTextureVisit phase;
 unsigned context_reads;
 bool prepared,locked,failed,complete;
};
bool marvel_prologue_rusher_plain_texture_prepare(MarvelRusherPlainTextureOwner*,const MarvelRusherPlainTextureOps*,MarvelPrologueRusherContent*);
bool marvel_prologue_rusher_plain_texture_load(MarvelRusherPlainTextureOwner*,const MarvelDiagnosticRusher*,MarvelDiagnosticRusherRead*);
#endif
#endif
