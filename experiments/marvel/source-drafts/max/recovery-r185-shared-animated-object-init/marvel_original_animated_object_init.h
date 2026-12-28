#ifndef MARVEL_ORIGINAL_ANIMATED_OBJECT_INIT_H
#define MARVEL_ORIGINAL_ANIMATED_OBJECT_INIT_H
#include "marvel_original_animation_metadata_registration.h"
#include "marvel_original_animation_id.h"

/* Exact source-level AnimatedGameObject/BasicAnimatedGameObject
 * lifecycle. External actual base object, event and typed loader
 * providers only; no actual actor/render/dispatch/asset access. */
typedef struct MarvelOriginalAnimatedObjectInitOps {
    void *ctx;
    const MarvelOriginalAnimatorInitOps *animator_init; /* R183 */
    const MarvelOriginalAnimatorPathOps *animator_path; /* R184 */
    const MarvelOriginalAnimationIDOps *id; /* R175 */
    bool (*owns_body)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*base_game_object_init)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*base_game_object_uninit)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*animator)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*animator_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimatorCall *);
    bool (*animation_set)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    /* Exact original bound event accessor occurrence on retained Animator.
     * Actual handler target is same supplied object (not a new delegate
     * substitute); method is exact source ldftn MethodDef row. */
    bool (*add_string_message_handler)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,unsigned);
    bool (*add_custom_message_handler)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef,unsigned);
    bool (*animation_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*animation_texture_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*id_visit)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef,unsigned,MarvelOriginalAnimationIDCall *);
} MarvelOriginalAnimatedObjectInitOps;
bool marvel_original_animated_object_init(const MarvelOriginalAnimatedObjectInitOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_basic_animated_object_init(const MarvelOriginalAnimatedObjectInitOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_animated_object_uninit(const MarvelOriginalAnimatedObjectInitOps *,const MarvelOriginalAnimatedObjectCall *);
bool marvel_original_basic_animated_object_uninit(const MarvelOriginalAnimatedObjectInitOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
