#ifndef MARVEL_ORIGINAL_TRIBUTE_TEXTURE_SOURCE_H
#define MARVEL_ORIGINAL_TRIBUTE_TEXTURE_SOURCE_H
#include "marvel_original_tribute_animator_source.h"
#include "marvel_source_graphics_resources.h"
#include "anim.h"
#if defined(TMNX_MARVEL_TRIBUTE_TEXTURE_SOURCE) && defined(TMNX_MARVEL_FNA_CONTEXT_SOURCE) && defined(TMNX_MARVEL_FNA_DEVICE_SERVICE_SOURCE)
typedef struct MarvelOriginalTributeTextureSource MarvelOriginalTributeTextureSource;
typedef enum MarvelTributeTexturePhase {
 MTT_SELECT=1,MTT_REPLACEMENT,MTT_NOTICE,MTT_DLC,MTT_BINARY_MISS,MTT_RAW_MISS,MTT_JSON_MISS,MTT_XNB,
 MTT_DEVICE,MTT_CONSTRUCT,MTT_UPLOAD,MTT_NAME,MTT_DONE
} MarvelTributeTexturePhase;
typedef struct MarvelTributeTextureObject {
 uint64_t identity,weak_identity,resource,lease;
 MarvelCookedBytes raw,decoded,pixels,name;
 MarvelSourceGraphicsResourceLink graphics_resource;
 C3D_Tex native;
 unsigned width,height,format,level_count;
 bool registered,constructed,uploaded,disposed;
} MarvelTributeTextureObject;
typedef struct MarvelOriginalTributeTextureOps {
 void*ctx;
 /* Actual EndRead #10503 and #10502 restore scope3, same first source
    Monitor retained, exact earlier #9777 notice and actual source
    backing. Pure ownership, no duplicate source publish/dispatch. */
 bool(*owns_actual_anim_return)(void*,const MarvelOriginalTributeAnimatorSource*);
 /* Actual source occurrence and complete relevant prior source
    history, especially global typed, local derived/FNA, DisplayMessage,
    DLC, two ContextManager getter calls, same real worker/Monitor.
    Pure ownership, direct named source visits are dispatched internally. */
 bool(*owns_actual_phase)(void*,const MarvelOriginalTributeTextureSource*,MarvelTributeTexturePhase);
 /* Genuine physical backing for sole named TributeTexture, not native
    Animator sheet, no inferred source asset from an unrelated native
    C3D pointer. Exact source pixel receipt required. No artifact now. */
 bool(*owns_actual_native_input)(void*,const MarvelOriginalTributeTextureSource*);
 /* Original Texture2D #3762 actual physical create, and #4397 sole
    SetData mip0. Native adapter may use independently qualified
    retained native plain Texture2D source backing, not generic atlas.
    Callbacks obtain actual native resource/lease, verify exact raster. */
 bool(*allocate_actual_texture)(void*,MarvelOriginalTributeTextureSource*);
 bool(*upload_actual_texture)(void*,MarvelOriginalTributeTextureSource*,MarvelCookedBytes);
 bool(*owns_actual_texture)(void*,const MarvelOriginalTributeTextureSource*,bool uploaded);
} MarvelOriginalTributeTextureOps;
struct MarvelOriginalTributeTextureSource {
 const MarvelOriginalTributeTextureOps*ops;
 MarvelOriginalTributeAnimatorSource*animation;
 MarvelProductProcessCtor*process;
 MarvelProductFrontendDiscProvider*disc;
 const struct MarvelProductBootRenderer*renderer;
 MarvelProductContentContext manager;
 MarvelSourceObjectCache*typed;
 MarvelSourceObjectCacheItem*item;
 MarvelSourceFnaManager*fna;
 MarvelSourceFnaCache*fna_cache;
 MarvelSourceGraphicsResources*graphics;
 MarvelTributeTextureObject texture;
 char source_key[192];
 unsigned context_reads,phase;
 SDL_threadID thread;
 bool entered,locked,failed,complete;
};
/* Original #9777 successful Animator2dData return, before #16992
   LoadTextures. Only actual EndRead/restore and source raw scope. */
bool marvel_original_tribute_animator_publish(MarvelOriginalTributeAnimatorSource*,const MarvelOriginalTributeTextureOps*);
/* Source #16991 second Singleton.Serializing false -> #16992 exact
   Path/TextureFilenames source load, no new native art request alone. */
bool marvel_original_tribute_texture_load(MarvelOriginalTributeTextureSource*,MarvelOriginalTributeAnimatorSource*,const MarvelOriginalTributeTextureOps*,const struct MarvelProductBootRenderer*);
bool marvel_original_tribute_texture_owns_route(const MarvelOriginalTributeTextureSource*,MarvelTributeTexturePhase);
bool marvel_original_tribute_texture_owns_loaded(const MarvelOriginalTributeTextureSource*);
#endif
#endif
