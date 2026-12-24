#ifndef MARVEL_BOOT_RAW_TEXTURE_CONTENT_H
#define MARVEL_BOOT_RAW_TEXTURE_CONTENT_H
#include "marvel_native_boot_texture_owner.h"
/* Exact source raw boot texture keys, separate actual ContentManager
 * authority per source scope (Renderer global or initial Options context). */
typedef struct MarvelBootRawTextureContent {
 const MarvelNativeBootTextureOwner *native;
 const char *root;
 void *ctx;
 bool (*owns_source_manager)(void*,const char*,uint64_t);
 uint64_t generation;
 unsigned mask;
 MarvelCookedBytes retained[MARVEL_BOOT_TEXTURE_COUNT];
 MarvelControllerOriginalContent content;
 bool ready;
} MarvelBootRawTextureContent;
bool marvel_boot_raw_texture_prepare(MarvelBootRawTextureContent*,const MarvelNativeBootTextureOwner*,const char*,uint64_t,unsigned,void*,bool(*)(void*,const char*,uint64_t));
bool marvel_boot_raw_texture_read(void*,const char*,MarvelCookedBytes*,uint64_t*);
bool marvel_boot_raw_texture_owns(void*,const char*,MarvelCookedBytes,uint64_t);
bool marvel_boot_raw_texture_release(MarvelBootRawTextureContent*,void*,bool(*)(void*,const MarvelBootRawTextureContent*));
#endif
