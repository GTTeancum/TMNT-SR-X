#ifndef MARVEL_ORIGINAL_SCENE_CONSTRUCTOR_COMPOSITION_H
#define MARVEL_ORIGINAL_SCENE_CONSTRUCTOR_COMPOSITION_H
#include "marvel_original_scene_constructor_tail.h"
typedef struct MarvelOriginalContextConstructorRef {
    MarvelOriginalRepresentativeRef context,actual_constructor_occurrence;
} MarvelOriginalContextConstructorRef;
typedef struct MarvelOriginalContextConstructorOps {
    void *ctx;
    bool (*owns_context_constructor)(void *,const MarvelOriginalContextConstructorRef *);
    /* Genuine original NetworkChannelID #10905 construction and its
     * shared indexed-ID base dependencies. No network/channel access. */
    bool (*new_network_channel_id)(void *,MarvelOriginalRepresentativeRef *);
    bool (*write_channel_id_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*base_object_ctor)(void *,MarvelOriginalRepresentativeRef);
    bool (*read_channel_id_field)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_actual_object_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*get_type_member_name)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    /* Actual virtual NetworkChannelID.set_ID #10908, which must
     * compose genuine indexed/string source owner. Not generic base
     * fallback, channel allocation or fabricated type name. */
    bool (*virtual_network_channel_set_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalContextConstructorOps;
#define MCX_VALID(x) marvel_original_representative_valid(x)
static inline bool mcx_owned(const MarvelOriginalContextConstructorRef*r,const MarvelOriginalContextConstructorOps*o)
{return r&&o&&o->owns_context_constructor&&MCX_VALID(r->context)&&MCX_VALID(r->actual_constructor_occurrence)&&o->owns_context_constructor(o->ctx,r);}
#define MCX_CALL(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&mcx_owned(r,o))
/* Exact original #19955 Context .ctor. Actual channel ID object is
 * constructed and published before Object ctor; fresh backing after,
 * actual runtime type name, original virtual setter. */
static inline MarvelOriginalRepresentativeResult marvel_original_context_construct(
    const MarvelOriginalContextConstructorRef*r,const MarvelOriginalContextConstructorOps*o)
{
    if(!mcx_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef id={0},type={0},name={0};
    return MCX_CALL(new_network_channel_id,&id)&&MCX_VALID(id)&&MCX_CALL(write_channel_id_field,r->context,id)&&
      MCX_CALL(base_object_ctor,r->context)&&MCX_CALL(read_channel_id_field,r->context,&id)&&MCX_VALID(id)&&
      MCX_CALL(get_actual_object_type,r->context,&type)&&MCX_VALID(type)&&MCX_CALL(get_type_member_name,type,&name)&&
      marvel_original_representative_nullable(name)&&MCX_CALL(virtual_network_channel_set_id,id,name)?
      MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MCX_CALL
typedef enum MarvelOriginalSceneCtorCompositionPhase {
    MARVEL_ORIGINAL_CTOR_COMPOSE_PREFIX,
    MARVEL_ORIGINAL_CTOR_COMPOSE_TEXTURE_TAIL,
    MARVEL_ORIGINAL_CTOR_COMPOSE_AWAIT_ACTUAL_RETURN,
    MARVEL_ORIGINAL_CTOR_COMPOSE_RETURN_OBSERVED,
    MARVEL_ORIGINAL_CTOR_COMPOSE_INCOMPLETE
} MarvelOriginalSceneCtorCompositionPhase;
typedef struct MarvelOriginalSceneCtorReturnReceipt {
    MarvelOriginalRepresentativeRef scene,actual_constructor_occurrence;
    const void *actual_ready_backing;
    uint32_t original_ctor_method,original_return_il;
    bool source_returned;
} MarvelOriginalSceneCtorReturnReceipt;
typedef struct MarvelOriginalSceneCtorCompositionOps {
    void *ctx;
    bool (*owns_phase)(void *,const MarvelOriginalSceneConstructorRef *,const MarvelOriginalSceneReadyRef *,MarvelOriginalSceneCtorCompositionPhase);
    /* Actual original complete constructor return, mandatory actual
     * base/typed constructors, retained fields, ready backing and
     * actual Texture2D branch. A mock receipt cannot establish it. */
    bool (*owns_actual_constructor_return)(void *,const MarvelOriginalSceneConstructorRef *,const MarvelOriginalSceneReadyRef *,const MarvelOriginalSceneCtorReturnReceipt *);
    const MarvelOriginalSceneConstructorOps *prefix;
    const MarvelOriginalSceneHudTypeOps *hud;
    const MarvelOriginalSceneReadyOps *ready_ops;
    const MarvelOriginalSceneConstructorTailOps *tail;
} MarvelOriginalSceneCtorCompositionOps;
typedef struct MarvelOriginalSceneCtorComposition {
    MarvelOriginalSceneConstructorRef same;
    MarvelOriginalSceneReadyRef ready;
    MarvelOriginalSceneReadyOwner *ready_owner;
    const MarvelOriginalSceneCtorCompositionOps *ops;
    MarvelOriginalSceneCtorCompositionPhase phase;
    bool begun;
} MarvelOriginalSceneCtorComposition;
static inline bool mscc_same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b)
{return a.object==b.object&&a.lifetime==b.lifetime;}
static inline bool mscc_refs(const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneReadyRef*ready)
{
    return r&&ready&&MCX_VALID(r->scene)&&MCX_VALID(r->actual_constructor_occurrence)&&ready->scene==r->scene.object&&
        ready->lifetime==r->scene.lifetime&&ready->ready_backing;
}
static inline bool mscc_contexts(const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneReadyRef*ready,const MarvelOriginalSceneCtorCompositionOps*o)
{
    return mscc_refs(r,ready)&&o&&o->owns_phase&&o->owns_actual_constructor_return&&o->prefix&&o->prefix->ctx==o->ctx&&
        o->hud&&o->hud->ctx==o->ctx&&o->ready_ops&&o->ready_ops->ctx==o->ctx&&o->tail&&o->tail->ctx==o->ctx;
}
static inline bool mscc_advance(MarvelOriginalSceneCtorComposition*c,MarvelOriginalSceneCtorCompositionPhase next)
{
    if(!c->ops->owns_phase(c->ops->ctx,&c->same,&c->ready,next)){c->phase=MARVEL_ORIGINAL_CTOR_COMPOSE_INCOMPLETE;return false;}
    c->phase=next;return true;
}
/* Pure structural plus actual provider qualification. No receipt
 * generated from the two scoped source callback sequence results. */
static inline bool marvel_original_scene_ctor_return_receipt_qualifies(
    const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneReadyRef*ready,
    const MarvelOriginalSceneCtorCompositionOps*o,const MarvelOriginalSceneCtorReturnReceipt*s)
{
    return mscc_refs(r,ready)&&o&&o->owns_phase&&o->owns_actual_constructor_return&&s&&mscc_same(s->scene,r->scene)&&
        mscc_same(s->actual_constructor_occurrence,r->actual_constructor_occurrence)&&s->actual_ready_backing==ready->ready_backing&&
        s->original_ctor_method==13022u&&s->original_return_il==0x01afu&&s->source_returned&&
        o->owns_phase(o->ctx,r,ready,MARVEL_ORIGINAL_CTOR_COMPOSE_AWAIT_ACTUAL_RETURN)&&
        o->owns_actual_constructor_return(o->ctx,r,ready,s);
}
/* Direct source-only logical composition of R203 + R205. Externally
 * qualified actual ctor providers remain required; no actor/Scene or
 * asset operation instantiated by this declaration. */
static inline MarvelOriginalSceneCtorCompositionPhase marvel_original_scene_ctor_composition_begin(
    MarvelOriginalSceneCtorComposition*c,const MarvelOriginalSceneConstructorRef*r,const MarvelOriginalSceneReadyRef*ready,
    MarvelOriginalSceneReadyOwner*ready_owner,const MarvelOriginalSceneCtorCompositionOps*o)
{
    if(!c||c->begun||!ready_owner||!mscc_contexts(r,ready,o)||
       !o->owns_phase(o->ctx,r,ready,MARVEL_ORIGINAL_CTOR_COMPOSE_PREFIX))return MARVEL_ORIGINAL_CTOR_COMPOSE_INCOMPLETE;
    c->same=*r;c->ready=*ready;c->ready_owner=ready_owner;c->ops=o;c->begun=true;c->phase=MARVEL_ORIGINAL_CTOR_COMPOSE_PREFIX;
    if(marvel_original_scene_constructor_prefix(&c->same,o->prefix,o->hud,ready_owner,&c->ready,o->ready_ops)!=MARVEL_ORIGINAL_SCENE_CTOR_PREFIX_AWAITING_EMPTY_PIXEL||
       !mscc_advance(c,MARVEL_ORIGINAL_CTOR_COMPOSE_TEXTURE_TAIL)||
       marvel_original_scene_constructor_tail(&c->same,o->tail)!=MARVEL_ORIGINAL_SCENE_CTOR_TAIL_CALLBACK_SEQUENCE_COMPLETE||
       !mscc_advance(c,MARVEL_ORIGINAL_CTOR_COMPOSE_AWAIT_ACTUAL_RETURN)){
        c->phase=MARVEL_ORIGINAL_CTOR_COMPOSE_INCOMPLETE;return c->phase;
    }
    return c->phase;
}
/* Observation only: no constructor/init callable side effect. Actual
 * source constructor receipt is external and must qualify; never
 * upgrade abstract callback success into an observed source return. */
static inline MarvelOriginalSceneCtorCompositionPhase marvel_original_scene_ctor_composition_observe_return(
    MarvelOriginalSceneCtorComposition*c,const MarvelOriginalSceneCtorReturnReceipt*s)
{
    if(!c||!c->begun||c->phase!=MARVEL_ORIGINAL_CTOR_COMPOSE_AWAIT_ACTUAL_RETURN||!mscc_contexts(&c->same,&c->ready,c->ops)||
       !c->ready_owner||!c->ready_owner->constructed||!marvel_original_scene_ready_same(&c->ready,&c->ready_owner->actual)||
       !marvel_original_scene_ready_current(c->ready_owner)||
       !marvel_original_scene_ctor_return_receipt_qualifies(&c->same,&c->ready,c->ops,s))return MARVEL_ORIGINAL_CTOR_COMPOSE_INCOMPLETE;
    if(!mscc_advance(c,MARVEL_ORIGINAL_CTOR_COMPOSE_RETURN_OBSERVED))return c->phase;
    return c->phase;
}
#undef MCX_VALID
#endif
