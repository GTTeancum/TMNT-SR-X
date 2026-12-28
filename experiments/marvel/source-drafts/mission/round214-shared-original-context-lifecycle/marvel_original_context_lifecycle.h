#ifndef MARVEL_ORIGINAL_CONTEXT_LIFECYCLE_H
#define MARVEL_ORIGINAL_CONTEXT_LIFECYCLE_H
#include "marvel_original_scene_get_player.h"
typedef struct MarvelOriginalContextDisposalRef {
    MarvelOriginalRepresentativeRef context,actual_occurrence;
} MarvelOriginalContextDisposalRef;
typedef struct MarvelOriginalContextDisposalOps {
    void *ctx;
    bool (*owns_disposal)(void *,const MarvelOriginalContextDisposalRef *);
    /* Actual resolved override #19969 or derived override. No default
     * uninit, resource cleanup, networking, or fabricated completion. */
    bool (*virtual_dispose)(void *,MarvelOriginalRepresentativeRef,bool);
    bool (*suppress_finalize)(void *,MarvelOriginalRepresentativeRef);
    bool (*base_finalize)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_base_dispose)(void *,const MarvelOriginalContextDisposalRef *);
} MarvelOriginalContextDisposalOps;
static inline bool mocd_owned(const MarvelOriginalContextDisposalRef*r,const MarvelOriginalContextDisposalOps*o)
{return r&&o&&o->owns_disposal&&marvel_original_representative_valid(r->context)&&marvel_original_representative_valid(r->actual_occurrence)&&o->owns_disposal(o->ctx,r);}
/* Source Context.Dispose(bool) #19969 literal ret; only actual base
 * dispatch qualification, not a replacement for virtual override. */
static inline MarvelOriginalRepresentativeResult marvel_original_context_dispose_base(const MarvelOriginalContextDisposalRef*r,const MarvelOriginalContextDisposalOps*o)
{return mocd_owned(r,o)&&o->owns_base_dispose&&o->owns_base_dispose(o->ctx,r)?MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;}
/* Public #19968: virtual Dispose(true), then GC.SuppressFinalize(this)
 * only after actual successful virtual return. */
static inline MarvelOriginalRepresentativeResult marvel_original_context_dispose(const MarvelOriginalContextDisposalRef*r,const MarvelOriginalContextDisposalOps*o)
{
    if(!mocd_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return o->virtual_dispose&&o->virtual_dispose(o->ctx,r->context,true)&&mocd_owned(r,o)&&
       o->suppress_finalize&&o->suppress_finalize(o->ctx,r->context)&&mocd_owned(r,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #19956 finalizer: actual virtual Dispose(false); Object.Finalize in
 * source finally, including unsuccessful virtual-call path if actual
 * receiver authority remains. Never fabricate successful managed return. */
static inline MarvelOriginalRepresentativeResult marvel_original_context_finalize(const MarvelOriginalContextDisposalRef*r,const MarvelOriginalContextDisposalOps*o)
{
    if(!mocd_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    if(!o->virtual_dispose||!o->base_finalize)return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool source_returned=o->virtual_dispose(o->ctx,r->context,false);
    if(!mocd_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    bool finalized=o->base_finalize(o->ctx,r->context);
    return source_returned&&finalized&&mocd_owned(r,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
typedef struct MarvelOriginalContextMessageOps {
    void *ctx;
    bool (*owns_context)(void *,MarvelOriginalRepresentativeRef);
    bool (*read_message)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_message)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalContextMessageOps;
static inline bool mocm_owned(MarvelOriginalRepresentativeRef r,const MarvelOriginalContextMessageOps*o)
{return o&&o->owns_context&&marvel_original_representative_valid(r)&&o->owns_context(o->ctx,r);}
/* Original #19964/#19965 exact nullable CurrentMessage backing value.
 * No ProcessMessage invocation, queue mutation, or invented current. */
static inline MarvelOriginalRepresentativeResult marvel_original_context_get_current_message(MarvelOriginalRepresentativeRef r,const MarvelOriginalContextMessageOps*o,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!mocm_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef v={0};
    if(!o->read_message||!o->read_message(o->ctx,r,&v)||!mocm_owned(r,o)||!marvel_original_representative_nullable(v))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=v;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_context_set_current_message(MarvelOriginalRepresentativeRef r,const MarvelOriginalContextMessageOps*o,MarvelOriginalRepresentativeRef value)
{
    if(!mocm_owned(r,o)||!marvel_original_representative_nullable(value))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return o->write_message&&o->write_message(o->ctx,r,value)&&mocm_owned(r,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
typedef struct MarvelOriginalContextValidationTypeOps {
    void *ctx;
    bool (*owns_static_backing)(void *,MarvelOriginalRepresentativeRef);
    bool (*owns_static_constructor)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
    bool (*get_type_from_handle)(void *,uint32_t,MarvelOriginalRepresentativeRef *);
    bool (*read_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*write_type)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef);
} MarvelOriginalContextValidationTypeOps;
static inline bool mocv_owned(MarvelOriginalRepresentativeRef b,const MarvelOriginalContextValidationTypeOps*o)
{return o&&o->owns_static_backing&&marvel_original_representative_valid(b)&&o->owns_static_backing(o->ctx,b);}
/* #19957/#19958 static DefaultValidationLogType raw field. */
static inline MarvelOriginalRepresentativeResult marvel_original_context_get_default_validation_type(MarvelOriginalRepresentativeRef b,const MarvelOriginalContextValidationTypeOps*o,MarvelOriginalRepresentativeRef*out)
{
    if(!out||!mocv_owned(b,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef type={0};
    if(!o->read_type||!o->read_type(o->ctx,b,&type)||!mocv_owned(b,o)||!marvel_original_representative_nullable(type))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=type;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
static inline MarvelOriginalRepresentativeResult marvel_original_context_set_default_validation_type(MarvelOriginalRepresentativeRef b,const MarvelOriginalContextValidationTypeOps*o,MarvelOriginalRepresentativeRef type)
{
    if(!mocv_owned(b,o)||!marvel_original_representative_nullable(type))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    return o->write_type&&o->write_type(o->ctx,b,type)&&mocv_owned(b,o)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
/* #19987 Context .cctor: actual Type.GetTypeFromHandle(DebugContextValidateLog),
 * then direct static field store. No validator creation or invocation. */
static inline MarvelOriginalRepresentativeResult marvel_original_context_static_construct(MarvelOriginalRepresentativeRef b,MarvelOriginalRepresentativeRef occurrence,const MarvelOriginalContextValidationTypeOps*o)
{
    if(!mocv_owned(b,o)||!marvel_original_representative_valid(occurrence)||!o->owns_static_constructor||
       !o->owns_static_constructor(o->ctx,b,occurrence))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef type={0};
    if(!o->get_type_from_handle||!o->get_type_from_handle(o->ctx,UINT32_C(0x02000c05),&type)||
       !mocv_owned(b,o)||!o->owns_static_constructor(o->ctx,b,occurrence)||!marvel_original_representative_nullable(type))
        return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    return o->write_type&&o->write_type(o->ctx,b,type)&&mocv_owned(b,o)&&o->owns_static_constructor(o->ctx,b,occurrence)?
       MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED:MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#endif
