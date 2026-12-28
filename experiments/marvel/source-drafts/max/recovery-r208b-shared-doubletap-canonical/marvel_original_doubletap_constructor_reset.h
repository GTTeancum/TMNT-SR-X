#ifndef MARVEL_ORIGINAL_DOUBLETAP_CONSTRUCTOR_RESET_H
#define MARVEL_ORIGINAL_DOUBLETAP_CONSTRUCTOR_RESET_H
#include "marvel_original_animator_play_request.h"
#include "marvel_source_input_action_id_constructors.h"

/* Same actual source InputActionID allocation represented in two existing
 * typed owner contracts. Bridge proof is required; never cast integers
 * to a guessed pointer or invent a second scalar owner. */
typedef struct MarvelOriginalDoubleTapInputChild {
    MarvelOriginalAnimatedObjectCall call;
    const MarvelSourceScalarId *scalar;
} MarvelOriginalDoubleTapInputChild;
typedef struct MarvelOriginalDoubleTapCtorOps {
    void *ctx;
    const MarvelSourceInputActionIdCtorOps *input_action; /* canonical Recovery */
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*store_last_trigger)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*store_current_trigger)(void *,const MarvelOriginalAnimatedObjectCall *,float);
    bool (*reserve_input_action_id)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalDoubleTapInputChild *);
    /* Actual current typed source identity/occurrence and canonical
     * provider resolution for #11585 or #11836. No pointer conversion. */
    bool (*owns_input_child)(void *,const MarvelOriginalAnimatedObjectCall *,const MarvelOriginalDoubleTapInputChild *,const MarvelSourceInputActionIdCtorOps *,unsigned);
    bool (*store_action_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef);
    bool (*object_ctor)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*action_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *,const MarvelSourceScalarId **);
} MarvelOriginalDoubleTapCtorOps;
bool marvel_original_doubletap_track_action_ctor(const MarvelOriginalDoubleTapCtorOps *,const MarvelOriginalAnimatedObjectCall *,const MarvelSourceInputSetName *);
bool marvel_original_doubletap_track_action_reset(const MarvelOriginalDoubleTapCtorOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
