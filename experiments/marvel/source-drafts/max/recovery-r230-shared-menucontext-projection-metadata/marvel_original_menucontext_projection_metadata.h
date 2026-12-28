#ifndef MARVEL_ORIGINAL_MENUCONTEXT_PROJECTION_METADATA_H
#define MARVEL_ORIGINAL_MENUCONTEXT_PROJECTION_METADATA_H
#include "marvel_original_animator_play_request.h"
#include "marvel_original_scene_get_player.h"

/* Actual XNA Matrix copied value token, same representation used by
 * canonical Mission camera ctor. Not a render resource. */
typedef struct MarvelOriginalMenuProjectionOps {
    void *ctx;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*projection_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef *);
    bool (*store_projection_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef);
} MarvelOriginalMenuProjectionOps;
bool marvel_original_menu_context_get_render_projection(const MarvelOriginalMenuProjectionOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef *);
bool marvel_original_menu_context_set_render_projection(const MarvelOriginalMenuProjectionOps *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef);

/* Original static #13903/13904 retained SecondaryTarget ref; actual
 * class/static method occurrence, no fabricated context receiver. */
typedef struct MarvelOriginalMenuSecondaryTargetOps {
    void *ctx;
    bool (*owns_static_method)(void *,uint64_t,unsigned);
    bool (*secondary_target_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef *);
    bool (*store_secondary_target_static_field)(void *,uint64_t,MarvelOriginalAnimatorRef);
} MarvelOriginalMenuSecondaryTargetOps;
bool marvel_original_menu_context_get_secondary_target(const MarvelOriginalMenuSecondaryTargetOps *,uint64_t,MarvelOriginalAnimatorRef *);
bool marvel_original_menu_context_set_secondary_target(const MarvelOriginalMenuSecondaryTargetOps *,uint64_t,MarvelOriginalAnimatorRef);

/* Constructor bounded [0095,00a7) or original direct existing target
 * branch to ret at 00db. No renderer/target allocation here. */
typedef enum MarvelOriginalMenuContextProjectionBranch {
    MARVEL_MENU_CONTEXT_PROJECTION_UNAVAILABLE,
    MARVEL_MENU_CONTEXT_PROJECTION_NEEDS_RENDERER_AT_00A7,
    MARVEL_MENU_CONTEXT_PROJECTION_EXISTING_TARGET_RET_AT_00DB
} MarvelOriginalMenuContextProjectionBranch;
typedef struct MarvelOriginalMenuContextCtorProjectionOps {
    void *ctx;
    const MarvelOriginalMenuProjectionOps *projection;
    const MarvelOriginalMenuSecondaryTargetOps *target;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*completed_button_construction)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*matrix_identity)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalRepresentativeRef *);
    bool (*projection_setter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatedObjectCall *);
    bool (*target_getter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,uint64_t *);
} MarvelOriginalMenuContextCtorProjectionOps;
MarvelOriginalMenuContextProjectionBranch marvel_original_menu_context_constructor_projection(const MarvelOriginalMenuContextCtorProjectionOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
