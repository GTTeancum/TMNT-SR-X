#ifndef MARVEL_BOOT_GLOBAL_TEXTURE2D_H
#define MARVEL_BOOT_GLOBAL_TEXTURE2D_H
#include "marvel_product_frontend_disc_provider.h"
#include "marvel_product_boot_render_registration.h"
#include "marvel_prologue_scene_content_load.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef enum MarvelBootPixelPhase {
 MBP_IDLE=0,MBP_SELECT,MBP_LOOKUP,MBP_REPLACE,MBP_NOTICE,MBP_CACHE,
 MBP_BINARY,MBP_RAW_NULL,MBP_JSON,MBP_XNB,MBP_PUBLISH,MBP_DONE_NOTICE,MBP_RETURN
} MarvelBootPixelPhase;
typedef struct MarvelBootGlobalTexture2D {
 MarvelProductContentContext manager;
 const MarvelNativeBootTexture*physical;
 MarvelCookedBytes original;
 uint64_t identity,generation,resource,lease;
 unsigned width,height;
 bool initialized;
} MarvelBootGlobalTexture2D;
typedef struct MarvelBootGlobalTexture2DOwner MarvelBootGlobalTexture2DOwner;
typedef struct MarvelBootGlobalTexture2DOps {
 void*ctx;
 /* Independently prove complete actual typed global manager dictionary
    AND original retained loadingStack history at precise source visit.
    Exact physical/native raw prefix alone cannot authorize publication or
    choose a synthetic Parent ObjectCacheItem. */
 bool(*owns_prior_cache)(void*,const MarvelBootGlobalTexture2DOwner*,const MarvelSourceObjectCache*);
 bool(*owns_scene_cache)(void*,const MarvelBootGlobalTexture2DOwner*,const MarvelPrologueSceneContentLoad*,const MarvelSourceObjectCache*);
 /* Actual first #13895 Popup MenuContext source occurrence after earlier
    original GameMenu.Load/field store. Root must authenticate real same
    actual native MenuContext, not merely the renderer's raw owner. */
 bool(*owns_first_menu)(void*,const MarvelBootGlobalTexture2DOwner*,uint64_t);
 /* Actual source noneditor/AssetPack null/no replacement, actual
    Debug.LogOutput disabled branch, exact original default raw/DLC null
    and compressed JSON cache null. No generic source success stubs. */
 bool(*owns_route)(void*,const MarvelBootGlobalTexture2DOwner*,MarvelBootPixelPhase);
 /* Actual same process #9795 manifest owner and #20075 asset.load
    backing. This owner is intentionally not a second manifest/logger. */
 bool(*manifest_probe)(void*,const MarvelBootGlobalTexture2DOwner*,const char*,bool*);
 bool(*asset_notice)(void*,const MarvelBootGlobalTexture2DOwner*,bool complete);
} MarvelBootGlobalTexture2DOps;
struct MarvelBootGlobalTexture2DOwner {
 const MarvelBootGlobalTexture2DOps*ops;
 MarvelProductProcessCtor*process;
 MarvelProductFrontendDiscProvider*disc;
 MarvelProductBootRenderRegistration*render;
 MarvelSourceObjectCache*cache;
 MarvelSourceObjectCacheItem*item;
 const MarvelSourceObjectCacheItem*prior_parent;
 MarvelBootGlobalTexture2D texture;
 const MarvelBootGlobalTexture2D*menu_static; /* original distinct _emptyPixelTxt */
 uint64_t source_context,manager,generation;
 size_t prior_stack,prior_loaded;
 MarvelBootPixelPhase phase;
 unsigned names_reads,global_loaded_reads,current_manager_reads,global_manager_reads,cache_lookups,manifest_reads,menu_loads,scene_loads;
 bool prepared,locked,input_started,failed;
};
/* Registration only, before the true first MenuContext texture call.
    Missing actual prior typed cache authority prevents real source load. */
bool marvel_boot_global_texture_prepare(MarvelBootGlobalTexture2DOwner*,const MarvelBootGlobalTexture2DOps*,MarvelProductProcessCtor*,MarvelProductFrontendDiscProvider*,MarvelProductBootRenderRegistration*);
bool marvel_boot_global_texture_menu_load(MarvelBootGlobalTexture2DOwner*,uint64_t actual_menu_context);
bool marvel_boot_global_texture_owns(const MarvelBootGlobalTexture2DOwner*);
bool marvel_boot_global_texture_owns_manifest(const MarvelBootGlobalTexture2DOwner*,const MarvelProductProcessCtor*,uint64_t manager,const char*path);
bool marvel_boot_global_texture_owns_notice(const MarvelBootGlobalTexture2DOwner*,const MarvelProductProcessCtor*,bool complete);
/* Exact original Scene2d constructor later calls same explicit (true,false)
    object key; returns original actual global cache hit, not new lease. */
bool marvel_boot_global_texture_scene_hit(MarvelBootGlobalTexture2DOwner*,const MarvelPrologueSceneContentLoad*,MarvelCookedBytes,bool,bool,const MarvelBootGlobalTexture2D**,uint64_t*);
#endif
#endif
