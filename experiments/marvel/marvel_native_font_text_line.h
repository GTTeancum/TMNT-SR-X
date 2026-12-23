#ifndef MARVEL_NATIVE_FONT_TEXT_LINE_H
#define MARVEL_NATIVE_FONT_TEXT_LINE_H
#include "marvel_native_paged_font_draw.h"
/* Original ordinary (no special markup) single source line. Caller passes
 * actual source case-transformed text, source line break/box/alignment,
 * and whether another UTF-16 source character follows this slice. */
typedef struct MarvelNativeFontLineMeasure {float width,height;} MarvelNativeFontLineMeasure;
bool marvel_native_font_measure_line(MarvelNativePagedFont*,MarvelCookedBytes source_line,bool next_char,bool from_baseline,MarvelNativeFontLineMeasure*);
bool marvel_native_font_draw_line(MarvelNativePagedFont*,MarvelCookedBytes source_line,bool next_char,const MarvelNativeFontDrawStyle*,float *advance);
#endif
