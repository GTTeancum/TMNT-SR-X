#ifndef MARVEL_ORIGINAL_MENUCONTEXT_INIT_DEFAULT_STYLE_COMPOSITION_H
#define MARVEL_ORIGINAL_MENUCONTEXT_INIT_DEFAULT_STYLE_COMPOSITION_H
#include "marvel_original_menucontext_init_style_prefix.h"
#include "marvel_original_menuhelper_default_style.h"

/* Direct original #13924 [0000,0016) R233 with static #13868 R234
 * source provider adapted only. No fake completed static source or
 * actual MenuContext Init, resources, renderer, input or activation. */
typedef struct MarvelOriginalMenuContextInitDefaultStyleOps {
    void *ctx;
    const MarvelOriginalMenuContextInitStylePrefixOps *menu;
    const MarvelOriginalMenuHelperDefaultStyleOps *helper;
    bool (*claim_style_getter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalMenuHelperDefaultStyleOps *,uint64_t *);
    /* Genuine actual static source completion receipt for same
     * parent call, same static occurrence, and exact returned ref
     * from original final read (nullable). No local phase flags. */
    bool (*owns_completed_style_getter)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalMenuHelperDefaultStyleOps *,uint64_t,MarvelOriginalAnimatorRef);
} MarvelOriginalMenuContextInitDefaultStyleOps;
bool marvel_original_menu_context_init_style_with_default_helper(const MarvelOriginalMenuContextInitDefaultStyleOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
