#ifndef MARVEL_NATIVE_BOOT_TEXTURE_OWNER_H
#define MARVEL_NATIVE_BOOT_TEXTURE_OWNER_H
#include "marvel_native_logo_texture.h"
typedef enum MarvelBootTextureId {
 MARVEL_BOOT_PIXEL, MARVEL_BOOT_CIRCLE, MARVEL_BOOT_ARROW_LEFT, MARVEL_BOOT_ARROW_RIGHT, MARVEL_BOOT_TRANSPARENT_PIXEL, MARVEL_BOOT_TEXTURE_COUNT
} MarvelBootTextureId;
/* Each texture is admitted at its actual source call site, with a source
 * ContentManager lease from that call's actual global/context owner. */
typedef struct MarvelNativeBootTexture {
 const MarvelControllerOriginalContent *source;
 MarvelCookedBytes original;
 uint8_t source_sha[32],native_sha[32];
 size_t width,height,native_width,native_height,format,decoded_bytes,file_bytes;
 C3D_Tex texture;
 uint64_t generation,resource,lease;
 bool live;
} MarvelNativeBootTexture;
typedef struct MarvelNativeBootTextureOwner {
 MarvelNativeBootTexture entries[MARVEL_BOOT_TEXTURE_COUNT];
 size_t count;
 bool prepared;
} MarvelNativeBootTextureOwner;
const char *marvel_native_boot_texture_source_key(MarvelBootTextureId);
const char *marvel_native_boot_texture_native_key(MarvelBootTextureId);
bool marvel_native_boot_texture_prepare(MarvelNativeBootTextureOwner*,MarvelCookedBytes,const uint8_t approved_sha[32]);
bool marvel_native_boot_texture_load(MarvelNativeBootTextureOwner*,MarvelBootTextureId,const MarvelControllerOriginalContent*,uint64_t *durable_serial);
bool marvel_native_boot_texture_live(const MarvelNativeBootTextureOwner*,MarvelBootTextureId);
bool marvel_native_boot_texture_draw(const MarvelNativeBootTextureOwner*,MarvelBootTextureId,MarvelNativeMenuRect,float,uint32_t);
bool marvel_native_boot_texture_release_unloaded(MarvelNativeBootTextureOwner*);
/* Only an independently source-proved owner teardown/fence may retire an
 * actual resident texture. Original metadata survives for the next context. */
bool marvel_native_boot_texture_retire(MarvelNativeBootTextureOwner*,MarvelBootTextureId,void*,uint64_t,bool(*)(void*,const MarvelNativeBootTextureOwner*,MarvelBootTextureId,uint64_t));
#endif
