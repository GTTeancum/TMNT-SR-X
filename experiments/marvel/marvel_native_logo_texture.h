#ifndef MARVEL_NATIVE_LOGO_TEXTURE_H
#define MARVEL_NATIVE_LOGO_TEXTURE_H
#include "marvel_native_controller_owner.h"
#include "marvel_native_menu_texture_owner.h"
#define MARVEL_ORIGINAL_FMOD_LOGO_KEY "Global\\Logos\\fmod-logo"
#define MARVEL_NATIVE_FMOD_LOGO_KEY "ui/Global/Logos/fmod-logo.t3x"
typedef struct MarvelNativeLogoTextureOwner {
 const MarvelControllerOriginalContent *source;
 MarvelCookedBytes original;
 uint8_t source_sha[32],native_sha[32];
 size_t width,height,native_width,native_height,format,decoded_bytes,file_bytes;
 C3D_Tex texture;
 uint64_t generation,resource,lease;
 bool prepared,live;
} MarvelNativeLogoTextureOwner;
/* Exact source artwork owner only. Caller actual LogoScreen source Context
 * provides the independent retained original content file and display rect,
 * actual HD projection/source clocks/navigation remain upstream. */
bool marvel_native_logo_texture_prepare(MarvelNativeLogoTextureOwner *,MarvelCookedBytes actual_manifest,uint64_t source_generation);
bool marvel_native_logo_texture_load(MarvelNativeLogoTextureOwner *,const MarvelControllerOriginalContent *,uint64_t *durable_serial);
bool marvel_native_logo_texture_live(const MarvelNativeLogoTextureOwner *);
bool marvel_native_logo_texture_draw(const MarvelNativeLogoTextureOwner *,MarvelNativeMenuRect actual_dest,float original_depth,uint32_t original_color);
bool marvel_native_logo_texture_release_unloaded(MarvelNativeLogoTextureOwner *);
/* Independent actual Context/renderer retirement and completed frame proof,
 * no released source content or active renderer reference. */
bool marvel_native_logo_texture_retire(MarvelNativeLogoTextureOwner *,void*,uint64_t completed_frame,
 bool (*owns_retired)(void *,const MarvelNativeLogoTextureOwner *,uint64_t));
#endif
