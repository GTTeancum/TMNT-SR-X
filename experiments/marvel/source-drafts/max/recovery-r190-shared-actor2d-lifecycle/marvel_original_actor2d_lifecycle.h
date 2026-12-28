#ifndef MARVEL_ORIGINAL_ACTOR2D_LIFECYCLE_H
#define MARVEL_ORIGINAL_ACTOR2D_LIFECYCLE_H
#include "marvel_original_game_object_lifecycle.h"

/* Generic original Actor2d lifecycle; actual typed body/FSM/derived
 * source providers remain external. No live actor/collision/renderer. */
typedef struct MarvelOriginalActor2dLifecycleOps {
    void *ctx;
    /* R185/R188 actual AnimatedGameObject nonvirtual base bodies.
     * Their base GameObject callbacks must be bound to qualified R189
     * original bodies, not a no-op/replacement. */
    const MarvelOriginalAnimatedObjectInitOps *animated_init;
    const MarvelOriginalAnimatedObjectResetOps *animated_reset;
    bool (*owns_body)(void *,const MarvelOriginalGameObjectCall *,unsigned);
    bool (*create_body)(void *,const MarvelOriginalGameObjectCall *);
    bool (*fsm)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*fsm_init)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*fsm_uninit)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*initialized)(void *,const MarvelOriginalGameObjectCall *,bool *);
    bool (*add_states)(void *,const MarvelOriginalGameObjectCall *);
    bool (*store_time_off_ground)(void *,const MarvelOriginalGameObjectCall *,float);
    bool (*face_right_on_start)(void *,const MarvelOriginalGameObjectCall *,bool *);
    bool (*set_horizontal_flipped)(void *,const MarvelOriginalGameObjectCall *,bool);
    bool (*body_component)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*body_destroy)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*set_body_component)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*body_reset)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef);
    bool (*start_active)(void *,const MarvelOriginalGameObjectCall *,bool *);
    bool (*set_body_enabled)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,bool);
    bool (*set_fall_thru)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,bool);
    bool (*position)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatedResetVec3 *);
    bool (*set_body_position)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatedResetVec3);
    bool (*body_displacement)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimatorRef *);
    bool (*set_displacement_enabled)(void *,const MarvelOriginalGameObjectCall *,MarvelOriginalAnimatorRef,bool);
} MarvelOriginalActor2dLifecycleOps;
bool marvel_original_actor2d_init(const MarvelOriginalActor2dLifecycleOps *,const MarvelOriginalGameObjectCall *);
bool marvel_original_actor2d_uninit(const MarvelOriginalActor2dLifecycleOps *,const MarvelOriginalGameObjectCall *);
bool marvel_original_actor2d_reset(const MarvelOriginalActor2dLifecycleOps *,const MarvelOriginalGameObjectCall *);
#endif
