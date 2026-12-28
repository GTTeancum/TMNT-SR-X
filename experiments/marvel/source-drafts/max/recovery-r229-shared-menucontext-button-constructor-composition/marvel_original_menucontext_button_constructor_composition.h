#ifndef MARVEL_ORIGINAL_MENUCONTEXT_BUTTON_CONSTRUCTOR_COMPOSITION_H
#define MARVEL_ORIGINAL_MENUCONTEXT_BUTTON_CONSTRUCTOR_COMPOSITION_H
#include "marvel_original_menucontext_button_construction.h"
#include "marvel_original_button_display_constructor_composition.h"

/* Optional direct canonical #13895 -> #14581 source child composition.
 * Only newobj provider adapted; original R221 otherwise unchanged.
 * No actual allocations/menu/graphics or native integration. */
typedef struct MarvelOriginalMenuContextButtonCtorCompositionOps {
    void *ctx;
    const MarvelOriginalMenuContextButtonConstructionOps *menu;
    const MarvelOriginalButtonDisplayCtorCompositionOps *button;
    /* Reserve genuine newobj child allocation and distinct constructor
     * occurrence; reservation is not a source-completed child. */
    bool (*reserve_button_display)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2,MarvelOriginalAnimatedObjectCall *);
    bool (*owns_child_constructor)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalButtonDisplayCtorCompositionOps *);
    /* Actual successful #14581 completion receipt must belong to exact
     * parent #13895 newobj and same retained actual child allocation. */
    bool (*owns_completed_child)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalButtonDisplayCtorCompositionOps *,const MarvelOriginalButtonDisplayCtorReceipt *);
} MarvelOriginalMenuContextButtonCtorCompositionOps;
bool marvel_original_menu_context_button_construct_with_shared_ctor(const MarvelOriginalMenuContextButtonCtorCompositionOps *,const MarvelOriginalAnimatedObjectCall *,int32_t);
#endif
