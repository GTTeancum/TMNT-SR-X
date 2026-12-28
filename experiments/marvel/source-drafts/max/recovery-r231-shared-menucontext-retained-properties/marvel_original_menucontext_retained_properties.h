#ifndef MARVEL_ORIGINAL_MENUCONTEXT_RETAINED_PROPERTIES_H
#define MARVEL_ORIGINAL_MENUCONTEXT_RETAINED_PROPERTIES_H
#include "marvel_original_menucontext_projection_metadata.h"

/* Exact original logical metadata field identities. Actual refs may be
 * null; never create/query a controller, sound or texture resource. */
typedef enum MarvelOriginalMenuContextRefField {
    MARVEL_MENU_CONTEXT_CONFIRM_SOUND_ID,
    MARVEL_MENU_CONTEXT_CANCEL_SOUND_ID,
    MARVEL_MENU_CONTEXT_CONTROLLER,
    MARVEL_MENU_CONTEXT_ALPHA_MASK_TEXTURE
} MarvelOriginalMenuContextRefField;
typedef enum MarvelOriginalMenuContextValueField {
    MARVEL_MENU_CONTEXT_RENDER_VIEWPORT,      /* XNA Viewport value */
    MARVEL_MENU_CONTEXT_ALPHA_MASK_REGION     /* XNA Rectangle value */
} MarvelOriginalMenuContextValueField;
typedef struct MarvelOriginalMenuContextRetainedOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*read_ref)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextRefField,MarvelOriginalAnimatorRef *);
    bool (*store_ref)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextRefField,MarvelOriginalAnimatorRef);
    bool (*read_value)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextValueField,MarvelOriginalRepresentativeRef *);
    bool (*store_value)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextValueField,MarvelOriginalRepresentativeRef);
    bool (*read_invert)(void *,const MarvelOriginalAnimatedObjectCall *,bool *);
    bool (*store_invert)(void *,const MarvelOriginalAnimatedObjectCall *,bool);
} MarvelOriginalMenuContextRetainedOps;
bool marvel_original_menu_context_get_base_is_popup(const MarvelOriginalMenuContextRetainedOps *,const MarvelOriginalAnimatedObjectCall *,bool *);
bool marvel_original_popup_get_is_popup(const MarvelOriginalMenuContextRetainedOps *,const MarvelOriginalAnimatedObjectCall *,bool *);
bool marvel_original_menu_context_get_retained_ref(const MarvelOriginalMenuContextRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextRefField,MarvelOriginalAnimatorRef *);
bool marvel_original_menu_context_set_retained_ref(const MarvelOriginalMenuContextRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextRefField,MarvelOriginalAnimatorRef);
bool marvel_original_menu_context_get_retained_value(const MarvelOriginalMenuContextRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextValueField,MarvelOriginalRepresentativeRef *);
bool marvel_original_menu_context_set_retained_value(const MarvelOriginalMenuContextRetainedOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalMenuContextValueField,MarvelOriginalRepresentativeRef);
bool marvel_original_menu_context_get_alpha_mask_invert(const MarvelOriginalMenuContextRetainedOps *,const MarvelOriginalAnimatedObjectCall *,bool *);
bool marvel_original_menu_context_set_alpha_mask_invert(const MarvelOriginalMenuContextRetainedOps *,const MarvelOriginalAnimatedObjectCall *,bool);
/* Separate class-static original #13897/98; no actual render target. */
typedef struct MarvelOriginalMenuContextRenderTargetOps {
    void *ctx;
    bool (*owns_static_method)(void *,uint64_t,unsigned);
    bool (*render_target_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef *);
    bool (*store_render_target_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef);
} MarvelOriginalMenuContextRenderTargetOps;
bool marvel_original_menu_context_get_render_target(const MarvelOriginalMenuContextRenderTargetOps *,uint64_t,MarvelOriginalAnimatorRef *);
bool marvel_original_menu_context_set_render_target(const MarvelOriginalMenuContextRenderTargetOps *,uint64_t,MarvelOriginalAnimatorRef);
#endif
