#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_ICONS_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_ICONS_H
#include "marvel_original_button_display_style.h"
#include "marvel_original_animation_constructors.h"

/* Shared exact #14574 direct Origin backing setter, no renderer. */
typedef struct MarvelOriginalButtonDisplayOriginOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*store_origin)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2);
} MarvelOriginalButtonDisplayOriginOps;
bool marvel_original_button_display_set_origin(const MarvelOriginalButtonDisplayOriginOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2);

/* Original #14581 [00d4,00ec), requires genuine prior constructor
 * defaults receipt, direct R186 animator, Object base and Origin setter. */
typedef struct MarvelOriginalButtonDisplayCtorIconsOps {
    void *ctx;
    const MarvelOriginalAnimatorConstructorOps *animator;
    const MarvelOriginalButtonDisplayOriginOps *origin;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*completed_constructor_defaults)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*reserve_icons_animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorCall *);
    bool (*owns_icons_ctor_occurrence)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalAnimatorCall *,const MarvelOriginalAnimatorConstructorOps *);
    bool (*store_icons_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*system_object_ctor)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*origin_setter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
} MarvelOriginalButtonDisplayCtorIconsOps;
bool marvel_original_button_display_constructor_icons(const MarvelOriginalButtonDisplayCtorIconsOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonStyleVec2 supplied_origin);
#endif
