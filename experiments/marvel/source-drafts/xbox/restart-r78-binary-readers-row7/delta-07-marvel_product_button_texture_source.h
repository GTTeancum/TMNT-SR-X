#ifndef MARVEL_PRODUCT_BUTTON_TEXTURE_SOURCE_H
#define MARVEL_PRODUCT_BUTTON_TEXTURE_SOURCE_H
#include "marvel_product_process_ctor.h"
#include "marvel_product_frontend_content_owner.h"
#include "marvel_stage01_product_boot_renderer.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelProductButtonTextureSource MarvelProductButtonTextureSource;
typedef struct {
 void*ctx;
 bool(*owns_visit)(void*,const MarvelProductButtonTextureSource*,bool log_phase);
} MarvelProductButtonTextureSourceOps;
typedef struct {
 const MarvelNativeControllerTexture*physical;
 MarvelSourceObjectCacheItem*item;
 MarvelCookedBytes raw;
 uint64_t identity,generation,resource,lease;
 unsigned width,height;
} MarvelProductButtonTexture;
typedef enum {MBT_IDLE,MBT_LOOKUP,MBT_BINARY,MBT_JSON,MBT_XNB,MBT_HIT,MBT_DONE} MarvelButtonTexturePhase;
struct MarvelProductButtonTextureSource {
 const MarvelProductButtonTextureSourceOps*ops;
 MarvelProductProcessCtor*process;
 MarvelProductFrontendContentOwner*frontend;
 const MarvelProductBootRenderer*renderer;
 MarvelNativeControllerSourceLoadOps native_ops;
 MarvelProductContentContext manager;
 const char*expected[480];
 bool expected_normal[480];
 const MarvelProductButtonTexture *returns[480];
 MarvelProductButtonTexture objects[260];
 const MarvelNativeControllerTexture*pending;
 MarvelSourceObjectCacheItem*pending_item;
 MarvelProductButtonTexture*pending_object;
 SDL_mutex*lock;
 uint32_t started;
 size_t expected_count,visited,normal_count,misses,hits;
 unsigned manifest_bits;
 MarvelButtonTexturePhase phase;
 char key[192],binary_path[256],json_path[256];
 bool prepared,locked,complete,failed;
};
bool marvel_product_button_texture_prepare(MarvelProductButtonTextureSource*,const MarvelProductButtonTextureSourceOps*,MarvelProductProcessCtor*,MarvelProductFrontendContentOwner*,const MarvelProductBootRenderer*);
bool marvel_product_button_texture_owns_manifest(const MarvelProductButtonTextureSource*,const MarvelProductProcessCtor*,uint64_t manager,const char*path);
bool marvel_product_button_texture_owns_notice(const MarvelProductButtonTextureSource*,const MarvelProductProcessCtor*,bool complete,const char*basename);
bool marvel_product_button_texture_owns_complete(const MarvelProductButtonTextureSource*);
bool marvel_product_button_texture_reprove(const MarvelProductButtonTextureSource*);
#endif
#endif
