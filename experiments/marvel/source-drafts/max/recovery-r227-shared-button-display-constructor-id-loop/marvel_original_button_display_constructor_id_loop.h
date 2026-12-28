#ifndef MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_ID_LOOP_H
#define MARVEL_ORIGINAL_BUTTON_DISPLAY_CONSTRUCTOR_ID_LOOP_H
#include "marvel_original_button_display_constructor_arrays.h"
#include "marvel_original_animation_constructors.h"
#include "marvel_original_indexed_id_ctor_entry.h"

/* Actual logical #14581 loop. No resource/animation playback, no live
 * arrays, controller or menu. Genuine retained refs/occurrences only. */
typedef struct MarvelOriginalButtonDisplayLocChild {
    MarvelOriginalAnimatorRef ref;
    MarvelOriginalRepresentativeRef id;
    uint64_t source_visit;
} MarvelOriginalButtonDisplayLocChild;
typedef struct MarvelOriginalButtonDisplayCtorIdLoopOps {
    void *ctx;
    const MarvelOriginalIndexedCtorEntryOps *loc;
    const MarvelOriginalAnimationIDConstructorOps *animation_ctor;
    bool (*owns_method)(void *,const MarvelOriginalAnimatedObjectCall *,unsigned);
    bool (*completed_constructor_arrays)(void *,const MarvelOriginalAnimatedObjectCall *);
    bool (*array_field)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayArrayField,MarvelOriginalAnimatorRef *);
    bool (*reserve_loc_id)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalButtonDisplayLocChild *);
    bool (*owns_loc_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,const MarvelOriginalButtonDisplayLocChild *,const MarvelOriginalIndexedCtorEntryOps *);
    bool (*store_cell)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayArrayField,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef);
    bool (*read_cell)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalButtonDisplayArrayField,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef *);
    bool (*owns_loc_clear)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,const MarvelOriginalButtonDisplayLocChild *,MarvelOriginalAnimatorRef,const MarvelOriginalIndexedCtorEntryOps *,uint64_t *);
    bool (*reserve_animation_id)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,MarvelOriginalAnimationIDCall *);
    bool (*owns_animation_ctor)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,const MarvelOriginalAnimationIDCall *,const MarvelOriginalAnimationIDConstructorOps *);
    bool (*icons_get)(void *,const MarvelOriginalAnimatedObjectCall *,MarvelOriginalAnimatorRef *);
    bool (*source_setter_visit)(void *,const MarvelOriginalAnimatedObjectCall *,int32_t,const MarvelOriginalAnimationIDCall *,MarvelOriginalAnimatorRef,MarvelOriginalAnimationIDCall *);
} MarvelOriginalButtonDisplayCtorIdLoopOps;
bool marvel_original_button_display_constructor_id_loop(const MarvelOriginalButtonDisplayCtorIdLoopOps *,const MarvelOriginalAnimatedObjectCall *);
#endif
