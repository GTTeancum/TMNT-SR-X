#ifndef MARVEL_PAGED_FONT_GEOMETRY_H
#define MARVEL_PAGED_FONT_GEOMETRY_H
#include "marvel_grab_menu_font_input.h"
enum { MARVEL_FONT_TILE_SIZE=512 };
typedef enum MarvelOriginalGlyphLayer {
 MARVEL_FONT_MAIN, MARVEL_FONT_OUTLINE, MARVEL_FONT_GRADIENT
} MarvelOriginalGlyphLayer;
typedef struct MarvelPagedFontPiece {
 size_t source_page,tile_x,tile_y;
 int32_t source_x,source_y,width,height;
 int32_t local_x,local_y; /* exact rectangle coordinates inside tile */
 int32_t dest_x,dest_y;  /* offset relative to original full glyph rect */
} MarvelPagedFontPiece;
typedef bool (*MarvelPagedFontPieceFn)(void *,const MarvelPagedFontPiece *);
/* Exact source page→tile subrect geometry. No clipped pixels, scaling,
 * substitution, glyph selection or GPU resource claim. Source glyph's
 * 3-layer rectangles and actual page bounds are authoritative. */
bool marvel_paged_font_glyph_pieces(const MarvelOriginalGameFont *,
 const MarvelOriginalFontGlyph *,MarvelOriginalGlyphLayer,
 const MarvelOriginalFontPage *,size_t page_count,MarvelPagedFontPieceFn,void *);
/* Real lazy native owner: all pieces must acquire authenticated resident
 * slices before any draw callback. Caller retains every acquired slice
 * until renderer frame completion and executes original layer/shader/
 * blending and palette/color semantics in draw_piece. */
typedef struct MarvelPagedFontDrawOps {
 void *ctx;
 bool (*acquire_slice)(void *,const MarvelOriginalGameFont *,const MarvelPagedFontPiece *);
 bool (*draw_piece)(void *,const MarvelOriginalGameFont *,const MarvelOriginalFontGlyph *,
                    MarvelOriginalGlyphLayer,const MarvelPagedFontPiece *);
} MarvelPagedFontDrawOps;
bool marvel_paged_font_draw_layer(const MarvelOriginalGameFont *,
 const MarvelOriginalFontGlyph *,MarvelOriginalGlyphLayer,
 const MarvelOriginalFontPage *,size_t page_count,const MarvelPagedFontDrawOps *);
#endif
