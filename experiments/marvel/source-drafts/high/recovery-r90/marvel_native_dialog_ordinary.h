#ifndef MARVEL_NATIVE_DIALOG_ORDINARY_H
#define MARVEL_NATIVE_DIALOG_ORDINARY_H
#include "marvel_native_font_text_line.h"
/* Original Dialog.ParseText #18171 ordinary source BMP branch;
 * exact ASCII and UTF-8 encoded source © (case invariant). Reject other
 * source text classes rather than interpreting markup or Japanese breaks
 * as ordinary glyphs. Owns exact generated code units/line boundaries. */
enum { MARVEL_DIALOG_ORDINARY_LINES=256 };
typedef struct MarvelNativeDialogLine {size_t offset,size,code_units;float width,baseline_height,draw_height;} MarvelNativeDialogLine;
typedef struct MarvelNativeDialogOrdinary {
 MarvelNativePagedFont *font;uint8_t *text;size_t count,used,capacity;
 MarvelNativeDialogLine lines[MARVEL_DIALOG_ORDINARY_LINES];
 float width,max_width;bool ready;
} MarvelNativeDialogOrdinary;
bool marvel_native_dialog_ordinary_parse(MarvelNativeDialogOrdinary*,MarvelNativePagedFont*,MarvelCookedBytes,float width,unsigned source_case);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
/* Exact original #18171 MeasureString occurrences on the live source
   FontID. The source route supplies the actual retained font and
   validates source Renderer/FontManager/ButtonRender getter scope.
   The native internal baseline/draw metrics after line creation do
   not claim additional source MeasureString occurrences. */
typedef bool (*MarvelDialogSourceMeasure)(void*,MarvelNativeDialogOrdinary*,MarvelCookedBytes,MarvelNativeFontLineMeasure*);
bool marvel_native_dialog_ordinary_parse_bound(MarvelNativeDialogOrdinary*,MarvelCookedBytes,float width,unsigned source_case,void*,MarvelDialogSourceMeasure);
#endif
void marvel_native_dialog_ordinary_release(MarvelNativeDialogOrdinary*);
/* #18179 selection height: prior line offsets
 * (including source auto-pad increment) + last baseline height. */
bool marvel_native_dialog_ordinary_selection_height(const MarvelNativeDialogOrdinary*,float line_offset_y,bool auto_pad,float*);
typedef struct MarvelNativeDialogOrdinaryStyle {
 float x,y,depth,box_width,box_height,offset_x,offset_y,text_offset_x,text_offset_y;
 float first_line_offset_x,line_offset_x,line_offset_y,shadow_x,shadow_y;
 uint32_t color,outline,shadow;
 bool center,center_vertical,auto_pad,source_original_alpha_blend;
} MarvelNativeDialogOrdinaryStyle;
/* Actual source fully disclosed single block (Play/GoToEndOfBlock). If the
 * original box would paginate, require owning Dialog block state instead. */
bool marvel_native_dialog_ordinary_draw(const MarvelNativeDialogOrdinary*,const MarvelNativeDialogOrdinaryStyle*);
#endif
