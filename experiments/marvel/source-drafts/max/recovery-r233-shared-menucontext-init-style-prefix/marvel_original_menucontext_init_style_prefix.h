#ifndef MARVEL_ORIGINAL_MENUCONTEXT_INIT_STYLE_PREFIX_H
#define MARVEL_ORIGINAL_MENUCONTEXT_INIT_STYLE_PREFIX_H
#include "marvel_original_menucontext_button_metadata.h"
#include "marvel_original_button_style_font_composition.h"

/* Original #19966 Context.Init literal ret, same actual base source
 * occurrence, not a virtual replacement or complete derived Init. */
typedef struct MarvelOriginalContextBaseInitOps {
    void *ctx;
    bool (*owns_base_init)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
} MarvelOriginalContextBaseInitOps;
bool marvel_original_context_base_init(const MarvelOriginalContextBaseInitOps *,const MarvelOriginalAnimatedObjectCall *);

/* Original MenuContext.Init [0000,0016). No UI, resources, input or
 * activation; actual same retained source visits/providers mandatory. */
typedef struct MarvelOriginalMenuContextInitStylePrefixOps {
    void *ctx;
    const MarvelOriginalContextBaseInitOps *base;
    const MarvelOriginalMenuContextButtonMetadataOps *menu;
    const MarvelOriginalButtonStyleFontCompositionOps *style;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*base_init_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
    bool (*button_display_getter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
    /* Original static #13868 GetButtonDisplayStyle, genuine complete
     * source callback (lazy typed metadata constructor on null cache).
     * No invented style object, font resource or actual asset lookup. */
    bool (*get_button_display_style)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *,uint64_t *);
    bool (*setup_style_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,uint64_t,MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
} MarvelOriginalMenuContextInitStylePrefixOps;
bool marvel_original_menu_context_init_style_prefix(const MarvelOriginalMenuContextInitStylePrefixOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
