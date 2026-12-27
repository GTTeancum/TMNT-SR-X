#ifndef MARVEL_NATIVE_CONTROLLER_OWNER_H
#define MARVEL_NATIVE_CONTROLLER_OWNER_H
#include "marvel_controller_source_paths.h"
#include "cooked_scene_read.h"
#include <citro3d.h>
typedef struct MarvelNativeControllerTexture {
 char *source_key,*native_key;
 uint8_t source_sha[32],native_sha[32];
 size_t width,height,native_width,native_height,format,decoded_bytes,file_bytes;
 MarvelCookedBytes source_raw;
 C3D_Tex texture;
 uint64_t source_generation,resource,lease;
 bool live;
} MarvelNativeControllerTexture;
typedef struct MarvelNativeControllerOwner {
 MarvelNativeControllerTexture *entries;
 size_t count,visit_count,live_count,max_button_width;
 uint64_t source_generation;
 bool prepared,initialized;
} MarvelNativeControllerOwner;
typedef struct MarvelControllerOriginalContent {
 void *ctx;
 /* Original global content resolver exact full canonical key, raw compressed
  * source texture, stable retained raw occurrence with actual generation. */
 bool (*read)(void *,const char*,MarvelCookedBytes*,uint64_t*);
 bool (*owns)(void *,const char*,MarvelCookedBytes,uint64_t);
} MarvelControllerOriginalContent;
bool marvel_native_controller_prepare(MarvelNativeControllerOwner*,MarvelCookedBytes manifest,uint64_t source_generation);
const MarvelNativeControllerTexture *marvel_native_controller_find(const MarvelNativeControllerOwner*,const char* exact_key);
bool marvel_native_controller_manifest_closure(MarvelNativeControllerOwner*,size_t *visits,size_t *unique);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelNativeControllerSourceLoadOps {
 void*ctx;uint64_t*serial;
 bool(*begin)(void*,MarvelNativeControllerOwner*,MarvelNativeControllerTexture*,const char*,bool,MarvelCookedBytes*,uint64_t*,bool*);
 bool(*end)(void*,MarvelNativeControllerOwner*,MarvelNativeControllerTexture*,bool hit,bool completed);
 bool(*finish)(void*,const MarvelNativeControllerOwner*);
} MarvelNativeControllerSourceLoadOps;
bool marvel_native_controller_init_source(MarvelNativeControllerOwner*,const MarvelControllerOriginalContent*,const MarvelNativeControllerSourceLoadOps*);
#endif
bool marvel_native_controller_init(MarvelNativeControllerOwner*,const MarvelControllerOriginalContent*);
bool marvel_native_controller_live(const MarvelNativeControllerOwner*,const MarvelControllerOriginalContent*);
const MarvelNativeControllerTexture *marvel_native_controller_button(const MarvelNativeControllerOwner*,const MarvelControllerOriginalContent*,int original_button,int effective_family,bool flashing);
bool marvel_native_controller_release_unloaded(MarvelNativeControllerOwner*);
void marvel_native_controller_release(MarvelNativeControllerOwner*);
#endif
