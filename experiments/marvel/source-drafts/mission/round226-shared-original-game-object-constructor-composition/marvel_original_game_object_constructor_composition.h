#ifndef MARVEL_ORIGINAL_GAME_OBJECT_CONSTRUCTOR_COMPOSITION_H
#define MARVEL_ORIGINAL_GAME_OBJECT_CONSTRUCTOR_COMPOSITION_H
#include "marvel_original_game_object_disposed.h"
typedef enum MarvelOriginalGameObjectCtorCompositionPhase {
    MARVEL_ORIGINAL_GO_COMPOSE_PREFIX,
    MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_DISPOSED,
    MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_ACTUAL_RETURN,
    MARVEL_ORIGINAL_GO_COMPOSE_RETURN_OBSERVED,
    MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE
} MarvelOriginalGameObjectCtorCompositionPhase;
typedef struct MarvelOriginalGameObjectCtorReturnReceipt {
    MarvelOriginalGameObjectCtorRef actual;
    MarvelOriginalGameObjectDisposedRef nested_disposed;
    uint32_t original_ctor_method,original_ret_il,original_setter_method,original_setter_call_il;
    bool actual_setter_returned,actual_constructor_returned;
} MarvelOriginalGameObjectCtorReturnReceipt;
typedef struct MarvelOriginalGameObjectCtorCompositionOps {
    void *ctx;
    bool (*owns_phase)(void *,const MarvelOriginalGameObjectCtorRef*,MarvelOriginalGameObjectCtorCompositionPhase);
    /* Independent actual source return authority. Scope callback success
     * or a constructed receipt structure cannot establish source return. */
    bool (*owns_actual_constructor_return)(void *,const MarvelOriginalGameObjectCtorRef*,const MarvelOriginalGameObjectDisposedRef*,const MarvelOriginalGameObjectCtorReturnReceipt*);
    const MarvelOriginalGameObjectCtorOps*prefix;
    const MarvelOriginalGameObjectCtorDisposedOps*disposed;
} MarvelOriginalGameObjectCtorCompositionOps;
typedef struct MarvelOriginalGameObjectCtorComposition {
    MarvelOriginalGameObjectCtorRef same;
    MarvelOriginalGameObjectCtorBoundary prefix_boundary;
    MarvelOriginalGameObjectDisposedRef nested;
    const MarvelOriginalGameObjectCtorCompositionOps*ops;
    MarvelOriginalGameObjectCtorCompositionPhase phase;
    bool begun;
} MarvelOriginalGameObjectCtorComposition;
static inline bool mgocc_same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
static inline bool mgocc_ref(const MarvelOriginalGameObjectCtorRef*r)
{return r&&marvel_original_representative_valid(r->object)&&marvel_original_representative_valid(r->occurrence);}
static inline bool mgocc_contexts(const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectCtorCompositionOps*o)
{
    return mgocc_ref(r)&&o&&o->owns_phase&&o->owns_actual_constructor_return&&o->prefix&&o->prefix->ctx==o->ctx&&
       o->disposed&&o->disposed->ctx==o->ctx&&o->disposed->owns_actual_ctor_setter&&o->disposed->setter&&o->disposed->setter->ctx==o->ctx;
}
static inline bool mgocc_prefix_matches(const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectCtorBoundary*b)
{
    return mgocc_ref(r)&&b&&mgocc_same(r->object,b->actual.object)&&mgocc_same(r->occurrence,b->actual.occurrence)&&
       b->method==9330u&&b->call_il==0xf3u&&b->callee==9358u&&b->disposed;
}
static inline bool mgocc_nested_matches(const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectDisposedRef*d)
{
    return mgocc_ref(r)&&d&&mgocc_same(r->object,d->object)&&marvel_original_representative_valid(d->actual_setter_occurrence)&&
       !mgocc_same(r->occurrence,d->actual_setter_occurrence);
}
/* Structural matching only. No fabricated actual source receipt. */
static inline bool marvel_original_game_object_ctor_return_structure_matches(
    const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectDisposedRef*d,const MarvelOriginalGameObjectCtorReturnReceipt*s)
{
    return mgocc_nested_matches(r,d)&&s&&mgocc_same(r->object,s->actual.object)&&mgocc_same(r->occurrence,s->actual.occurrence)&&
       mgocc_same(d->object,s->nested_disposed.object)&&mgocc_same(d->actual_setter_occurrence,s->nested_disposed.actual_setter_occurrence)&&
       s->original_ctor_method==9330u&&s->original_ret_il==0xf8u&&s->original_setter_method==9358u&&s->original_setter_call_il==0xf3u&&
       s->actual_setter_returned&&s->actual_constructor_returned;
}
static inline bool marvel_original_game_object_ctor_return_receipt_qualifies(
    const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectDisposedRef*d,const MarvelOriginalGameObjectCtorCompositionOps*o,const MarvelOriginalGameObjectCtorReturnReceipt*s)
{
    return mgocc_contexts(r,o)&&marvel_original_game_object_ctor_return_structure_matches(r,d,s)&&
       o->owns_phase(o->ctx,r,MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_ACTUAL_RETURN)&&
       o->owns_actual_constructor_return(o->ctx,r,d,s);
}
static inline MarvelOriginalGameObjectCtorCompositionPhase mgocc_fail(MarvelOriginalGameObjectCtorComposition*c)
{
    c->phase=MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE;return c->phase;
}
/* Direct R224 source prefix. Wait for actual distinct nested #9358
 * call occurrence; never synthesize it from preceding callbacks. */
static inline MarvelOriginalGameObjectCtorCompositionPhase marvel_original_game_object_ctor_begin(
    MarvelOriginalGameObjectCtorComposition*c,const MarvelOriginalGameObjectCtorRef*r,const MarvelOriginalGameObjectCtorCompositionOps*o)
{
    if(!c||c->begun||!mgocc_contexts(r,o)||!o->owns_phase(o->ctx,r,MARVEL_ORIGINAL_GO_COMPOSE_PREFIX))
        return MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE;
    c->same=*r;c->ops=o;c->begun=true;c->phase=MARVEL_ORIGINAL_GO_COMPOSE_PREFIX;
    if(marvel_original_game_object_construct_prefix(&c->same,o->prefix,&c->prefix_boundary)!=MARVEL_ORIGINAL_GO_CTOR_AWAIT_DISPOSED||
       !mgocc_prefix_matches(&c->same,&c->prefix_boundary)||!o->owns_phase(o->ctx,&c->same,MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_DISPOSED))
        return mgocc_fail(c);
    c->phase=MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_DISPOSED;return c->phase;
}
/* Actual nested resolved #9358 setter only through existing R225
 * qualified source sequence, same ctor and object. Original #9330 next
 * instruction is ret IL00f8: stop awaiting independently observed
 * actual source return, do not fabricate it from callback sequence. */
static inline MarvelOriginalGameObjectCtorCompositionPhase marvel_original_game_object_ctor_resume_disposed(
    MarvelOriginalGameObjectCtorComposition*c,const MarvelOriginalGameObjectDisposedRef*d)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_DISPOSED||!mgocc_contexts(&c->same,c->ops)||
       !mgocc_prefix_matches(&c->same,&c->prefix_boundary)||!mgocc_nested_matches(&c->same,d)||
       !c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_DISPOSED))
        return MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE;
    c->nested=*d;
    if(marvel_original_game_object_ctor_disposed_sequence(&c->prefix_boundary,&c->nested,c->ops->disposed)!=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED||
       !c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_ACTUAL_RETURN))
        return mgocc_fail(c);
    c->phase=MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_ACTUAL_RETURN;return c->phase;
}
/* Observation only: independent actual return receipt must prove both
 * nested virtual return and original ret, same occurrences. */
static inline MarvelOriginalGameObjectCtorCompositionPhase marvel_original_game_object_ctor_observe_return(
    MarvelOriginalGameObjectCtorComposition*c,const MarvelOriginalGameObjectCtorReturnReceipt*s)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_GO_COMPOSE_AWAIT_ACTUAL_RETURN||
       !mgocc_prefix_matches(&c->same,&c->prefix_boundary)||
       !marvel_original_game_object_ctor_return_receipt_qualifies(&c->same,&c->nested,c->ops,s))
        return MARVEL_ORIGINAL_GO_COMPOSE_INCOMPLETE;
    if(!c->ops->owns_phase(c->ops->ctx,&c->same,MARVEL_ORIGINAL_GO_COMPOSE_RETURN_OBSERVED))
        return mgocc_fail(c);
    c->phase=MARVEL_ORIGINAL_GO_COMPOSE_RETURN_OBSERVED;return c->phase;
}
#endif
