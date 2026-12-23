#ifndef MARVEL_NATIVE_PAGED_FONT_DRAW_H
#define MARVEL_NATIVE_PAGED_FONT_DRAW_H
#include "marvel_native_paged_font.h"
/* Actual original nonshader GameFont.Render character branch. Coordinates
 * are original renderer-space baseline after caller applies viewport/layout.
 * Colors are native RGBA8 equivalents of actual source XNA colors; source
 * glyph outline/gradient are independent authored texture zones. */
typedef struct MarvelNativeFontDrawStyle {
 float x,y,scale,depth;
 uint32_t color,outline,gradient;
 bool source_font_shader_active;
 bool source_original_alpha_blend; /* true only in actual original premultiplied scope */
} MarvelNativeFontDrawStyle;
bool marvel_native_paged_font_draw_glyph(MarvelNativePagedFont*,int32_t code,
 int32_t previous_source_char,bool has_previous,bool has_next,const MarvelNativeFontDrawStyle*,float *advance);
/* Single actual controller texture ordinary source rectangle, not padded
 * native dimensions. Caller supplies source ButtonRender origin/alignment. */
struct MarvelNativeControllerTexture;
bool marvel_native_draw_controller_texture(const struct MarvelNativeControllerTexture*,float x,float y,float depth,uint32_t color);
#endif
