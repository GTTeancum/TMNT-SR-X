#include "marvel_original_doubletap_constructor_reset.h"
#include <float.h>
#define CALL(o,n,...) ((o)->n && (o)->n((o)->ctx,__VA_ARGS__))
static bool own(const MarvelOriginalDoubleTapCtorOps *o,const MarvelOriginalAnimatedObjectCall *a,unsigned m)
{return o && a && a->object && a->source_visit && CALL(o,owns_method,a,m);}
bool marvel_original_doubletap_track_action_ctor(const MarvelOriginalDoubleTapCtorOps *o,const MarvelOriginalAnimatedObjectCall *a,const MarvelSourceInputSetName *name)
{
    MarvelOriginalDoubleTapInputChild id={0};
    MarvelOriginalAnimatorRef retained=0;
    const MarvelSourceScalarId *scalar=0;
    return own(o,a,11581) &&
        CALL(o,store_last_trigger,a,FLT_MAX) && CALL(o,store_current_trigger,a,FLT_MAX) &&
        CALL(o,reserve_input_action_id,a,&id) && id.call.object && id.call.object!=a->object &&
        id.call.source_visit && id.call.source_visit!=a->source_visit && id.scalar && o->input_action &&
        CALL(o,owns_input_child,a,&id,o->input_action,11585) &&
        /* Exact canonical #11585 -> #11827, including inherited actual
         * default ID binding. Do NOT add named ctor or platform tail. */
        marvel_source_input_action_id_ctor(o->input_action,id.scalar) &&
        CALL(o,store_action_field,a,id.call.object) && CALL(o,object_ctor,a) &&
        CALL(o,action_field,a,&retained,&scalar) && retained==id.call.object && scalar==id.scalar &&
        CALL(o,owns_input_child,a,&id,o->input_action,11836) &&
        o->input_action->base && o->input_action->base->binding &&
        /* Original fresh virtual set_ID on same actual ActionID after
         * tracker Object ctor. Canonical binding handles nullable name. */
        marvel_source_scalar_id_virtual_set_id(o->input_action->base->binding,scalar,name);
}
bool marvel_original_doubletap_track_action_reset(const MarvelOriginalDoubleTapCtorOps *o,const MarvelOriginalAnimatedObjectCall *a)
{
    return own(o,a,11582) && CALL(o,store_current_trigger,a,FLT_MAX) && CALL(o,store_last_trigger,a,FLT_MAX);
}
#undef CALL
