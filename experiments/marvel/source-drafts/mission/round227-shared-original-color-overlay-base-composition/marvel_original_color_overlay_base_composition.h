#ifndef MARVEL_ORIGINAL_COLOR_OVERLAY_BASE_COMPOSITION_H
#define MARVEL_ORIGINAL_COLOR_OVERLAY_BASE_COMPOSITION_H
#include "marvel_original_playfield_construction.h"
#include "marvel_original_game_object_constructor_composition.h"
typedef struct MarvelOriginalColorOverlayCtorRef {
    MarvelOriginalRepresentativeRef overlay,occurrence;
} MarvelOriginalColorOverlayCtorRef;
typedef struct MarvelOriginalColorOverlayBaseCall {
    MarvelOriginalColorOverlayCtorRef actual;
    MarvelOriginalGameObjectCtorRef base;
    uint32_t derived_method,call_il,base_method;
} MarvelOriginalColorOverlayBaseCall;
typedef enum MarvelOriginalColorOverlayCompositionPhase {
    MARVEL_ORIGINAL_COLOR_OVERLAY_PREFIX,
    MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_CALL,
    MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_DISPOSED,
    MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_RETURN,
    MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_DERIVED_RETURN,
    MARVEL_ORIGINAL_COLOR_OVERLAY_RETURN_OBSERVED,
    MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE
} MarvelOriginalColorOverlayCompositionPhase;
typedef struct MarvelOriginalColorOverlayReturnReceipt {
    MarvelOriginalColorOverlayCtorRef actual;
    MarvelOriginalGameObjectCtorReturnReceipt base_return;
    uint32_t original_derived_method,original_base_call_il,original_derived_ret_il;
    bool source_returned;
} MarvelOriginalColorOverlayReturnReceipt;
typedef struct MarvelOriginalColorOverlayCompositionOps {
    void *ctx;
    bool (*owns_phase)(void *,const MarvelOriginalColorOverlayCtorRef*,MarvelOriginalColorOverlayCompositionPhase);
    bool (*owns_actual_base_call)(void *,const MarvelOriginalColorOverlayCtorRef*,const MarvelOriginalColorOverlayBaseCall*);
    bool (*owns_actual_derived_return)(void *,const MarvelOriginalColorOverlayCtorRef*,const MarvelOriginalColorOverlayReturnReceipt*);
    const MarvelOriginalColorOverlayCtorOps *prefix;
    const MarvelOriginalGameObjectCtorCompositionOps *base;
} MarvelOriginalColorOverlayCompositionOps;
typedef struct MarvelOriginalColorOverlayComposition {
    MarvelOriginalColorOverlayCtorRef same;
    MarvelOriginalColorOverlayBaseCall call;
    MarvelOriginalGameObjectCtorComposition base;
    const MarvelOriginalColorOverlayCompositionOps *ops;
    MarvelOriginalColorOverlayCompositionPhase phase;
    bool begun;
} MarvelOriginalColorOverlayComposition;
static inline bool moco2_ref(const MarvelOriginalColorOverlayCtorRef*r)
{return r&&marvel_original_representative_valid(r->overlay)&&marvel_original_representative_valid(r->occurrence);}
static inline bool moco2_contexts(const MarvelOriginalColorOverlayCtorRef*r,const MarvelOriginalColorOverlayCompositionOps*o)
{
    return moco2_ref(r)&&o&&o->owns_phase&&o->owns_actual_base_call&&o->owns_actual_derived_return&&
       o->prefix&&o->prefix->ctx==o->ctx&&o->base&&o->base->ctx==o->ctx;
}
static inline bool marvel_original_color_overlay_base_call_matches(const MarvelOriginalColorOverlayCtorRef*r,const MarvelOriginalColorOverlayBaseCall*b)
{
    return moco2_ref(r)&&b&&mgocc_same(r->overlay,b->actual.overlay)&&mgocc_same(r->occurrence,b->actual.occurrence)&&
       mgocc_ref(&b->base)&&mgocc_same(r->overlay,b->base.object)&&!mgocc_same(r->occurrence,b->base.occurrence)&&
       b->derived_method==17653u&&b->call_il==0x9u&&b->base_method==9330u;
}
static inline bool moco2_actual_base(const MarvelOriginalColorOverlayCtorRef*r,const MarvelOriginalColorOverlayCompositionOps*o,const MarvelOriginalColorOverlayBaseCall*b)
{
    return moco2_contexts(r,o)&&marvel_original_color_overlay_base_call_matches(r,b)&&mgocc_contexts(&b->base,o->base)&&
       o->owns_actual_base_call(o->ctx,r,b);
}
static inline bool moco2_base_state_matches(const MarvelOriginalColorOverlayComposition*c)
{
    return c&&c->ops&&c->base.begun&&c->base.ops==c->ops->base&&
       mgocc_same(c->base.same.object,c->call.base.object)&&mgocc_same(c->base.same.occurrence,c->call.base.occurrence);
}
static inline MarvelOriginalColorOverlayCompositionPhase moco2_fail(MarvelOriginalColorOverlayComposition*c)
{c->phase=MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE;return c->phase;}
/* Exact #17653 padding prefix shared with unchanged R220 source caller.
 * No base call generated from mere padding initialization. */
static inline MarvelOriginalColorOverlayCompositionPhase marvel_original_color_overlay_ctor_begin(
    MarvelOriginalColorOverlayComposition*c,const MarvelOriginalColorOverlayCtorRef*r,const MarvelOriginalColorOverlayCompositionOps*o)
{
    if(!c||c->begun||!moco2_contexts(r,o)||!o->owns_phase(o->ctx,r,MARVEL_ORIGINAL_COLOR_OVERLAY_PREFIX))
        return MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE;
    c->same=*r;c->ops=o;c->phase=MARVEL_ORIGINAL_COLOR_OVERLAY_PREFIX;c->begun=true;
    if(marvel_original_color_overlay_construct_prefix(r->overlay,o->prefix)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !o->owns_phase(o->ctx,&c->same,MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_CALL))return moco2_fail(c);
    c->phase=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_CALL;return c->phase;
}
/* Actual distinct source base call #17653 IL0009 nonvirtual #9330.
 * Direct R226 source owner; actual source provider required. */
static inline MarvelOriginalColorOverlayCompositionPhase marvel_original_color_overlay_ctor_begin_base(
    MarvelOriginalColorOverlayComposition*c,const MarvelOriginalColorOverlayBaseCall*b)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_CALL||
       !moco2_actual_base(&c->same,c->ops,b)||!c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_CALL))
        return MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE;
    c->call=*b;
    if(marvel_original_game_object_ctor_begin(&c->base,&c->call.base,c->ops->base)!=MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_DISPOSED||
       !moco2_actual_base(&c->same,c->ops,&c->call)||!c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_DISPOSED))
        return moco2_fail(c);
    c->phase=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_DISPOSED;return c->phase;
}
static inline MarvelOriginalColorOverlayCompositionPhase marvel_original_color_overlay_ctor_resume_base_disposed(
    MarvelOriginalColorOverlayComposition*c,const MarvelOriginalGameObjectDisposedRef*d)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_DISPOSED||
       !moco2_actual_base(&c->same,c->ops,&c->call)||!moco2_base_state_matches(c)||!c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_DISPOSED))
        return MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE;
    if(marvel_original_game_object_ctor_resume_disposed(&c->base,d)!=MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_ACTUAL_RETURN||
       !moco2_actual_base(&c->same,c->ops,&c->call)||!c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_RETURN))
        return moco2_fail(c);
    c->phase=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_RETURN;return c->phase;
}
/* Independent actual #9330 return receipt through R226. No source
 * callback sequence may be converted to successful actual base return. */
static inline MarvelOriginalColorOverlayCompositionPhase marvel_original_color_overlay_ctor_observe_base_return(
    MarvelOriginalColorOverlayComposition*c,const MarvelOriginalGameObjectCtorReturnReceipt*s)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_RETURN||
       !moco2_actual_base(&c->same,c->ops,&c->call)||!moco2_base_state_matches(c)||!c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_BASE_RETURN))
        return MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE;
    if(marvel_original_game_object_ctor_observe_return(&c->base,s)!=MARVEL_ORIGINAL_GO_COMPOSE_RETURN_OBSERVED||
       !moco2_actual_base(&c->same,c->ops,&c->call)||!c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_DERIVED_RETURN))
        return moco2_fail(c);
    c->phase=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_DERIVED_RETURN;return c->phase;
}
/* Exact #17653 remaining instruction after actual base return is ret
 * IL000e. Structural derived return proof is independently qualified. */
static inline bool marvel_original_color_overlay_return_structure_matches(const MarvelOriginalColorOverlayCtorRef*r,
    const MarvelOriginalColorOverlayBaseCall*b,const MarvelOriginalGameObjectDisposedRef*d,const MarvelOriginalColorOverlayReturnReceipt*s)
{
    return marvel_original_color_overlay_base_call_matches(r,b)&&s&&mgocc_same(r->overlay,s->actual.overlay)&&
       mgocc_same(r->occurrence,s->actual.occurrence)&&s->original_derived_method==17653u&&
       s->original_base_call_il==0x9u&&s->original_derived_ret_il==0xeu&&s->source_returned&&
       marvel_original_game_object_ctor_return_structure_matches(&b->base,d,&s->base_return);
}
static inline MarvelOriginalColorOverlayCompositionPhase marvel_original_color_overlay_ctor_observe_return(
    MarvelOriginalColorOverlayComposition*c,const MarvelOriginalColorOverlayReturnReceipt*s)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_DERIVED_RETURN||
       c->base.phase!=MARVEL_ORIGINAL_GO_COMPOSE_RETURN_OBSERVED||!moco2_base_state_matches(c)||!moco2_actual_base(&c->same,c->ops,&c->call)||
       !marvel_original_color_overlay_return_structure_matches(&c->same,&c->call,&c->base.nested,s)||
       !c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_COLOR_OVERLAY_AWAIT_DERIVED_RETURN)||
       !c->ops->owns_actual_derived_return(c->ops->ctx,&c->same,s))
        return MARVEL_ORIGINAL_COLOR_OVERLAY_INCOMPLETE;
    if(!c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_COLOR_OVERLAY_RETURN_OBSERVED))return moco2_fail(c);
    c->phase=MARVEL_ORIGINAL_COLOR_OVERLAY_RETURN_OBSERVED;return c->phase;
}
#endif
