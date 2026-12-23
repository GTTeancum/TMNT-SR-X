#ifndef MARVEL_NATIVE_ORIGINAL_UI_BLEND_H
#define MARVEL_NATIVE_ORIGINAL_UI_BLEND_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelNativeUiBlendState {
 int eq_rgb,eq_a,src_rgb,dst_rgb,src_a,dst_a;
} MarvelNativeUiBlendState;
typedef struct MarvelNativeUiBlendScope {
 MarvelNativeUiBlendState previous;
 bool active;
} MarvelNativeUiBlendScope;
/* Caller supplies actual previously active native renderer state, not
 * guessed. Original ordinary Renderer.Begin uses FNA AlphaBlend:
 * premultiplied source RGB/alpha, native ONE / ONE_MINUS_SRC_ALPHA. */
bool marvel_native_original_ui_blend_begin(MarvelNativeUiBlendScope*,MarvelNativeUiBlendState actual_previous);
bool marvel_native_original_ui_blend_end(MarvelNativeUiBlendScope*);
/* Original Renderer.DrawTexture #15564/#15565 Color.op_Multiply(alpha)
 * before actual premultiplied source SpriteBatch draw. Native RGBA order. */
uint32_t marvel_native_original_ui_premult_color(uint32_t rgba);
#endif
