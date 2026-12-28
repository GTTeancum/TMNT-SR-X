#ifndef MARVEL_ORIGINAL_MENUCONTEXT_BUTTON_CONSTRUCTION_H
#define MARVEL_ORIGINAL_MENUCONTEXT_BUTTON_CONSTRUCTION_H
#include "marvel_original_menucontext_button_metadata.h"
#include "marvel_original_button_display_style.h"

/* Original MenuContext ctor [0060,0095). No actual menu, input,
 * rendering, font/icon resource, asset or live allocation. */
typedef struct MarvelOriginalMenuContextButtonConstructionOps {
    void *ctx;
    const MarvelOriginalButtonDisplayMetadataOps *display; /* exact R215 #14611 */
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*completed_resource_request)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*engine_settings)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*game_resolution)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalButtonStyleVec2 *);
    /* Exact XNA Vector2 constructor and operator addition, source owner. */
    bool (*vector2_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,float,float,MarvelOriginalButtonStyleVec2 *);
    bool (*vector2_add)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2,MarvelOriginalButtonStyleVec2,MarvelOriginalButtonStyleVec2 *);
    /* Genuine complete actual ButtonDisplay #14581 newobj source result.
     * Independent source completion is required; no fabricated empty child. */
    bool (*new_button_display)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2,MarvelOriginalAnimatedObjectCall *);
    bool (*store_button_display)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*button_display_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*display_setter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatedObjectCall *);
} MarvelOriginalMenuContextButtonConstructionOps;
bool marvel_original_menu_context_button_construction(const MarvelOriginalMenuContextButtonConstructionOps *,const MarvelOriginalAnimatedObjectCall *,int32_t active_buttons);
#endif
