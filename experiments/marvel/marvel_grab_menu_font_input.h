#ifndef MARVEL_GRAB_MENU_FONT_INPUT_H
#define MARVEL_GRAB_MENU_FONT_INPUT_H
#include "cooked_scene_read.h"

typedef struct MarvelOriginalFontList {
    MarvelCookedBytes source;
    MarvelCookedBytes *paths;size_t count;
} MarvelOriginalFontList;
/* Original FontList reader preserves declaration order for FontManager
 * LoadFonts/AddFont. Empty FontID.GetFontIndex returns 0, not a guessed font. */
bool marvel_original_font_list_read(MarvelCookedBytes,MarvelCookedBytes *staging,
     size_t cap,MarvelOriginalFontList *);

typedef struct MarvelOriginalFontGlyph {
    int32_t code,gradient_texture,gradient_zone[4],kerning,main_texture,offset_y,
        outline_texture,outline_zone[4],zone[4];
} MarvelOriginalFontGlyph;
typedef struct MarvelOriginalGameFont {
    MarvelCookedBytes source,texture_prefix;
    MarvelOriginalFontGlyph *glyphs;size_t glyph_count,texture_count;
    int32_t spacing,font_size,space_size;
} MarvelOriginalGameFont;
/* Full GameFontReadWriter #2039 typed default font parser; exact EOF,
 * rejects unsupported glyph code range rather than silently dropping rows.
 * seen must be zeroable 8192-byte caller scratch (actual char keys are
 * in BMP); preserve declared order, not sorted native row order. */
bool marvel_original_game_font_read(MarvelCookedBytes,
    MarvelOriginalFontGlyph *staging,size_t cap,uint8_t seen[8192],MarvelOriginalGameFont *);

/* GameFont.Init #16174 resolves every numbered texture through actual
 * original content context. Positive dimensions and all actual authored
 * glyph rectangles validated against returned physical source pages. */
typedef struct MarvelOriginalFontPage {
    uint64_t source_resource,retained_lease;
    int32_t width,height;
} MarvelOriginalFontPage;
typedef bool (*MarvelOriginalFontPageFn)(void *,MarvelCookedBytes texture_prefix,
    size_t page_index,MarvelOriginalFontPage *);
bool marvel_original_game_font_page_closure(const MarvelOriginalGameFont *,
    MarvelOriginalFontPageFn,void *,MarvelOriginalFontPage *staging,size_t cap);
#endif
