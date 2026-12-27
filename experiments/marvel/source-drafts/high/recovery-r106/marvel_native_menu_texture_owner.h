#ifndef MARVEL_NATIVE_MENU_TEXTURE_OWNER_H
#define MARVEL_NATIVE_MENU_TEXTURE_OWNER_H
#include "marvel_native_controller_owner.h"
/* Actual exact original native menu TexturePath resources. Source content
 * identity independent of actual typed control Init; renderer uses genuine
 * source pixel dimensions, never padded native allocation size. */
typedef struct MarvelNativeMenuTextureOwner {
 MarvelNativeControllerTexture entries[4];
 uint64_t generation;
 size_t loaded_count;
 bool prepared;
} MarvelNativeMenuTextureOwner;
bool marvel_native_menu_texture_prepare(MarvelNativeMenuTextureOwner*,MarvelCookedBytes manifest,uint64_t source_generation);
const MarvelNativeControllerTexture *marvel_native_menu_texture_find(const MarvelNativeMenuTextureOwner*,MarvelCookedBytes exact_key);
bool marvel_native_menu_texture_load(MarvelNativeMenuTextureOwner*,const MarvelControllerOriginalContent*,MarvelCookedBytes exact_key,const MarvelNativeControllerTexture **);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
/* Actual original Warning #15273 source Texture2D raw already retained
 * through genuine process file occurrence; exact first MMTX import only. */
bool marvel_native_menu_texture_load_retained_warning(MarvelNativeMenuTextureOwner*,const MarvelControllerOriginalContent*,MarvelCookedBytes,uint64_t,const MarvelNativeControllerTexture**);
bool marvel_native_menu_texture_load_retained_info(MarvelNativeMenuTextureOwner*,const MarvelControllerOriginalContent*,MarvelCookedBytes,uint64_t,const MarvelNativeControllerTexture**);
#endif
bool marvel_native_menu_texture_owns(const MarvelNativeMenuTextureOwner*,const MarvelControllerOriginalContent*,const MarvelNativeControllerTexture*);
bool marvel_native_menu_texture_release_unloaded(MarvelNativeMenuTextureOwner*);
void marvel_native_menu_texture_release(MarvelNativeMenuTextureOwner*);
typedef struct MarvelNativeMenuRect {float x,y,w,h;} MarvelNativeMenuRect;
bool marvel_native_menu_texture_draw_rect(const MarvelNativeMenuTextureOwner*,const MarvelControllerOriginalContent*,const MarvelNativeControllerTexture*,
 size_t source_x,size_t source_y,size_t source_w,size_t source_h,MarvelNativeMenuRect dest,float depth,uint32_t color);
#endif
