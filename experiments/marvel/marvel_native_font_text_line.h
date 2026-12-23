#ifndef MARVEL_NATIVE_FONT_TEXT_LINE_H
#define MARVEL_NATIVE_FONT_TEXT_LINE_H
#include "marvel_native_paged_font_draw.h"
/* Original ordinary (no special markup) single source line. Caller passes
 * actual source case-transformed text, source line break/box/alignment,
 * and whether another UTF-16 source character follows this slice. */
typedef struct MarvelNativeFontLineMeasure {float width,height;} MarvelNativeFontLineMeasure;
bool marvel_native_font_measure_line(MarvelNativePagedFont*,MarvelCookedBytes source_line,bool next_char,bool from_baseline,MarvelNativeFontLineMeasure*);
typedef struct MarvelNativeFontAlignedLine {
 MarvelNativeFontDrawStyle style;
 unsigned alignment; /* original 0 left,1 right,2 centered */
 bool keep_safe_frame;
 float game_width;
 bool shadow_enabled,shadow_outline_matches_main;
 float shadow_x,shadow_y;
 uint32_t shadow_color;
 bool forced_color;
 uint32_t actual_forced_color;
} MarvelNativeFontAlignedLine;
/* Actual Renderer.DrawTextAligned and DropShadow ordinary source path.
 * Source width measured before scale; round source aligned baseline,
 * source safe frame and actual resolved colors, no stock layout. */
bool marvel_native_font_draw_aligned_line(MarvelNativePagedFont*,MarvelCookedBytes source_line,bool next_char,const MarvelNativeFontAlignedLine*);
/* Exact mixed source text continuation: previous original UTF16 code unit
 * matters for translucent outline first column. */
bool marvel_native_font_draw_line_continued(MarvelNativePagedFont*,MarvelCookedBytes,bool next_char,int32_t previous,bool has_previous,const MarvelNativeFontDrawStyle*,float *advance);
bool marvel_native_font_draw_line(MarvelNativePagedFont*,MarvelCookedBytes source_line,bool next_char,const MarvelNativeFontDrawStyle*,float *advance);
#endif
