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
typedef struct MarvelNativeFontSourceAuthority {
 void *ctx;
 /* Actual immutable source ContentManager/file owner, retained source key
  * and accepted decoded/raw SHA identity. Must not simply echo hash input.
  * Allows verified temporary source buffers to be freed rather than hold
  * all original decoded fonts and raw texture pages in 64MiB memory. */
 bool (*still_owns)(void *,const char *exact_source_key,const uint8_t sha[32],bool decoded,uint64_t generation);
} MarvelNativeFontSourceAuthority;
typedef struct MarvelCompactFontGlyph {
 uint16_t code;
 int16_t fields[17];
} MarvelCompactFontGlyph;
enum {MARVEL_FONT_PACKED_BLOCK_ROWS=128};
typedef struct MarvelPackedFontBlock {
 uint32_t byte_offset;
 int32_t minima[18];
 uint16_t row_bits;
 uint8_t widths[18];
} MarvelPackedFontBlock;
typedef struct MarvelNativePagedFont {
 MarvelCookedBytes font_list_source,font_source;
 MarvelOriginalFontList font_list;
 MarvelCookedBytes *font_paths;
 MarvelOriginalGameFont source;
 MarvelOriginalFontGlyph *glyphs;
 MarvelCompactFontGlyph *compact;
 int32_t *glyph_index;
 char *font_key,*owned_texture_prefix;
 uint8_t list_sha[32],font_sha[32];
 const MarvelNativeFontSourceAuthority *source_authority;
 MarvelNativeFontPage *pages;
 MarvelOriginalFontPage *source_pages;
 MarvelNativeFontTile *tiles;
 size_t font_index,page_count,tile_count,resident_bytes,cache_budget;
 uint64_t source_generation,resource,lease,clock;
 bool prepared,source_init_complete,frame_open,source_geometry_qualified,streamed;
 /* Lossless, ordinal-preserving packed source glyphs. Every field is
  * represented by exact source-derived minimum + unsigned delta bits.
  * Packed source access never subsets or substitutes glyph geometry. */
 uint8_t *packed_glyphs;
 uint16_t *packed_index; /* exact dense fallback for highly unsorted source */
 uint32_t *glyph_run_starts; /* source-order monotonic runs, terminal glyph_count */
 size_t glyph_run_count;
 int32_t packed_min[18];
 uint8_t packed_width[18];
 int8_t packed_predictor[18]; /* -1 absolute, otherwise earlier exact source field */
 MarvelPackedFontBlock *packed_blocks;
 size_t packed_block_count;
 size_t packed_stride,packed_bytes; /* fixed byte stride or variable exact block bit rows */
} MarvelNativePagedFont;
/* Exact original source FontList row and actual full typed font
 * glyphs. Generated private manifest binds original page hashes and all
 * verified native slices. No stock TFNT substitution or glyph subset. */
/* Original explicit Renderer.LoadFonts -> AddGameFont DebugSettings; not a FontList row. */
bool marvel_native_paged_font_prepare_debug(MarvelNativePagedFont *,MarvelCookedBytes,MarvelCookedBytes,MarvelCookedBytes,uint64_t,size_t);
bool marvel_native_paged_font_prepare(MarvelNativePagedFont *,MarvelCookedBytes manifest,
    MarvelCookedBytes decoded_font_list,MarvelCookedBytes decoded_font,uint64_t actual_source_generation,size_t cache_budget);
/* Actual original page source bytes from user content resolver (raw
 * compressed zxnb, source SHA from independently accepted converter). */
/* Before releasing caller-owned decoded font source buffer, authenticate
 * immutable original source owner and switch to streamed page registration.
 * FontList small original source remains retained by actual manager. */
bool marvel_native_paged_font_enable_streamed(MarvelNativePagedFont *,const MarvelNativeFontSourceAuthority *);
bool marvel_native_paged_font_register_page_streamed(MarvelNativePagedFont *,size_t page,MarvelCookedBytes temporary_raw_original_page);
bool marvel_native_paged_font_compact_source(MarvelNativePagedFont *);
bool marvel_native_paged_font_register_page(MarvelNativePagedFont *,size_t page,MarvelCookedBytes raw_original_page);
/* Source page closure only; does not qualify native residency/Init. */
bool marvel_native_paged_font_source_closure(MarvelNativePagedFont *);
/* Validate every immutable actual native texture file SHA/extent and full
 * source page/rect closure before original Init admission. GPU slices
 * load lazily from this complete source-backed native owner. */
bool marvel_native_paged_font_init(MarvelNativePagedFont *);
bool marvel_native_paged_font_live(const MarvelNativePagedFont *);
/* Value form supports compact source backing without a mutable global
 * scratch pointer. Legacy pointer lookup exists only while expanded. */
/* Exact ordinal source metadata with no GPU readiness claim. */
bool marvel_native_paged_font_source_glyph_at(const MarvelNativePagedFont *,size_t ordinal,MarvelOriginalFontGlyph *);
bool marvel_native_paged_font_glyph_read(const MarvelNativePagedFont *,int32_t source_code,MarvelOriginalFontGlyph *);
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
/* Actual GPU frame must have completed before trimming. Keep complete
 * original immutable font/page metadata and native backing proof, retire
 * only unpinned native texture cache slices. Next use verifies and reloads
 * the exact same source-derived native artifact. */
bool marvel_native_paged_font_trim_after_frame(MarvelNativePagedFont *,size_t target_resident_bytes);
bool marvel_native_paged_font_release_unloaded(MarvelNativePagedFont *);
void marvel_native_paged_font_release(MarvelNativePagedFont *);
#endif
