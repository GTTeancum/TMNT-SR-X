#ifndef MARVEL_ORIGINAL_MENUCONTEXT_RESOURCE_REQUEST_H
#define MARVEL_ORIGINAL_MENUCONTEXT_RESOURCE_REQUEST_H
#include "marvel_original_animator_play_request.h"

/* Original MenuContext ctor [0027,0060), logical source requests only.
 * Typed opaque refs are actual external owners; no asset loader or
 * cache is implemented here. Completion of prefix R219 is required. */
typedef enum MarvelOriginalMenuContextResourceLiteral {
    MARVEL_MENU_CONTEXT_EMPTY_STRING,
    MARVEL_MENU_CONTEXT_TRANSPARENT_PIXEL
} MarvelOriginalMenuContextResourceLiteral;
typedef struct MarvelOriginalMenuContextResourceRequestOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*completed_constructor_prefix)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*context_manager)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Literal source tokens: actual empty System.String and exact
     * Global\\transparentpixel System.String (one backslash). */
    bool (*source_literal)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextResourceLiteral,MarvelOriginalAnimatorRef *);
    bool (*source_string_inequality)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool *);
    /* Actual typed #20057 LoadContent<GameMenu>(path), MethodSpec 952;
     * nullable argument/result. Source dispatch/execution is external. */
    bool (*load_menu_result)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*store_menu_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*empty_pixel_static_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Actual typed #20055 LoadContent<Texture2D>(path,true,false),
     * MethodSpec 964, nullable result. No physical asset/texture load. */
    bool (*load_texture_result)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,bool,bool,MarvelOriginalAnimatorRef *);
    bool (*store_empty_pixel_static_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
} MarvelOriginalMenuContextResourceRequestOps;
bool marvel_original_menu_context_resource_request(const MarvelOriginalMenuContextResourceRequestOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef menu_path);
#endif
