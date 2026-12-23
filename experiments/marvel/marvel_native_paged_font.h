#ifndef MARVEL_NATIVE_PAGED_FONT_H
#define MARVEL_NATIVE_PAGED_FONT_H
#include "marvel_paged_font_geometry.h"
#include <citro3d.h>
typedef struct MarvelNativeFontTile {
 char *key;
 uint8_t sha[32];
 size_t page,x,y,source_width,source_height,width,height,format,decoded_bytes,file_bytes;
 C3D_Tex texture;
 uint64_t last_use;
 bool live,pinned;
} MarvelNativeFontTile;
typedef struct MarvelNativeFontPage {
 char *source_key;
 uint8_t source_sha[32];
 MarvelCookedBytes source_raw;
 MarvelOriginalFontPage extent;
 size_t first_tile,tile_count;
 bool source_registered;
} MarvelNativeFontPage;
typedef struct MarvelNativePagedFont {
 MarvelCookedBytes font_list_source,font_source;
 MarvelOriginalFontList font_list;
 MarvelCookedBytes *font_paths;
 MarvelOriginalGameFont source;
 MarvelOriginalFontGlyph *glyphs;
 int32_t *glyph_index;
 char *font_key;
 MarvelNativeFontPage *pages;
 MarvelOriginalFontPage *source_pages;
 MarvelNativeFontTile *tiles;
 size_t font_index,page_count,tile_count,resident_bytes,cache_budget;
 uint64_t source_generation,resource,lease,clock;
 bool prepared,source_init_complete,frame_open;
} MarvelNativePagedFont;
/* Exact original source FontList row and actual full typed font
 * glyphs. Generated private manifest binds original page hashes and all
 * verified native slices. No stock TFNT substitution or glyph subset. */
bool marvel_native_paged_font_prepare(MarvelNativePagedFont *,MarvelCookedBytes manifest,
    MarvelCookedBytes decoded_font_list,MarvelCookedBytes decoded_font,uint64_t actual_source_generation,size_t cache_budget);
/* Actual original page source bytes from user content resolver (raw
 * compressed zxnb, source SHA from independently accepted converter). */
bool marvel_native_paged_font_register_page(MarvelNativePagedFont *,size_t page,MarvelCookedBytes raw_original_page);
/* Source page closure only; does not qualify native residency/Init. */
bool marvel_native_paged_font_source_closure(MarvelNativePagedFont *);
/* Validate every immutable actual native texture file SHA/extent and full
 * source page/rect closure before original Init admission. GPU slices
 * load lazily from this complete source-backed native owner. */
bool marvel_native_paged_font_init(MarvelNativePagedFont *);
bool marvel_native_paged_font_live(const MarvelNativePagedFont *);
const MarvelOriginalFontGlyph *marvel_native_paged_font_glyph(const MarvelNativePagedFont *,int32_t source_code);
/* Source MeasureString single-glyph geometry; caller supplies actual
 * source from-baseline option. No fabricated controller draw width. */
bool marvel_native_paged_font_measure_glyph(const MarvelNativePagedFont *,int32_t source_code,bool from_baseline,
    float *width,float *height);
/* Real frame cache owner; begin before renderer visits, end only after
 * actual GPU frame completion. No mid-frame release of pinned slices. */
bool marvel_native_paged_font_frame_begin(MarvelNativePagedFont *);
bool marvel_native_paged_font_frame_end(MarvelNativePagedFont *);
bool marvel_native_paged_font_acquire_piece(MarvelNativePagedFont *,const MarvelPagedFontPiece *,const C3D_Tex **);
bool marvel_native_paged_font_acquire_glyph(MarvelNativePagedFont *,int32_t source_code,MarvelOriginalGlyphLayer);
bool marvel_native_paged_font_release_unloaded(MarvelNativePagedFont *);
void marvel_native_paged_font_release(MarvelNativePagedFont *);
#endif
