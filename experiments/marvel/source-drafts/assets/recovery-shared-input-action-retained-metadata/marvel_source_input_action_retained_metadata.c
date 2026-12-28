#include "marvel_source_input_action_retained_metadata.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceInputActionRetainedMetadataOps *o)
{
    return o&&o->ctor&&o->ctor->bindings&&o->ctor->base&&
        o->ctor->bindings->owner==o->ctor->base->owner&&o->ctor->base->owner&&
        o->ctor->base->owner->lifecycle?o->ctor->base->owner->lifecycle->scalar:0;
}
/* #11763/#11764 direct field read/write. Existing constructor and bindings
 * providers are already the actual retained wrapper; genuine null allowed. */
bool marvel_source_input_action_get_default_inputs(const MarvelSourceInputActionRetainedMetadataOps *o,const MarvelSourceScalarAction *a,const MarvelSourceActionDefaultInputCollection **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceActionDefaultInputCollection *v=0;
    if(!s||!a||!out||!o->ctor->bindings->get_default_inputs||
       !o->ctor->bindings->get_default_inputs(s->ctx,a,&v))return false;
    *out=v;return true;
}
bool marvel_source_input_action_set_default_inputs(const MarvelSourceInputActionRetainedMetadataOps *o,const MarvelSourceScalarAction *a,const MarvelSourceActionDefaultInputCollection *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&a&&o->ctor->write_default_inputs&&o->ctor->write_default_inputs(s->ctx,a,v);
}
/* #11765/#11767 direct actual wrapper read then Collection/List. Original
 * associated setters throw NotImplementedException; no replacement setter. */
bool marvel_source_input_action_get_editor_inputs(const MarvelSourceInputActionRetainedMetadataOps *o,const MarvelSourceScalarAction *a,const MarvelSourceActionObservableInputCollection **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceActionDefaultInputCollection *w=0;
    const MarvelSourceActionObservableInputCollection *v=0;
    if(!s||!out||!marvel_source_input_action_get_default_inputs(o,a,&w)||!w||
       !o->ctor->get_default_collection||!o->ctor->get_default_collection(s->ctx,w,&v))return false;
    *out=v;return true;
}
bool marvel_source_input_action_get_json_inputs(const MarvelSourceInputActionRetainedMetadataOps *o,const MarvelSourceScalarAction *a,const MarvelSourceDirectionInputs **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceActionDefaultInputCollection *w=0;
    const MarvelSourceDirectionInputs *v=0;
    if(!s||!out||!marvel_source_input_action_get_default_inputs(o,a,&w)||!w||
       !o->ctor->bindings->get_default_list||!o->ctor->bindings->get_default_list(s->ctx,w,&v))return false;
    *out=v;return true;
}
/* #11769/#11770 direct field access through prior shared scalar/lifecycle
 * owner. No actual input frame transition or repeat logic implied. */
bool marvel_source_input_action_get_was_just_reset(const MarvelSourceInputActionRetainedMetadataOps *o,const MarvelSourceScalarAction *a,bool *out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    bool v;
    if(!s||!a||!out||!s->get_was_just_reset||!s->get_was_just_reset(s->ctx,a,&v))return false;
    *out=v;return true;
}
bool marvel_source_input_action_set_was_just_reset(const MarvelSourceInputActionRetainedMetadataOps *o,const MarvelSourceScalarAction *a,bool v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&a&&o->ctor->base->owner->lifecycle->set_was_just_reset&&
        o->ctor->base->owner->lifecycle->set_was_just_reset(s->ctx,a,v);
}
/* #11771/#11772 exact _PrioritizedAction reference; no cycle checks or
 * synthetic selection because original is only a direct field access. */
bool marvel_source_input_action_get_prioritized_action(const MarvelSourceInputActionRetainedMetadataOps *o,const MarvelSourceScalarAction *a,const MarvelSourceScalarAction **out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceScalarAction *v=0;
    if(!s||!a||!out||!o->edge||o->edge->owner!=o->ctor->base->owner||
       !o->edge->read_prioritized_action||!o->edge->read_prioritized_action(s->ctx,a,&v))return false;
    *out=v;return true;
}
bool marvel_source_input_action_set_prioritized_action(const MarvelSourceInputActionRetainedMetadataOps *o,const MarvelSourceScalarAction *a,const MarvelSourceScalarAction *v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&a&&o->edge&&o->edge->owner==o->ctor->base->owner&&o->write_prioritized_action&&
        o->write_prioritized_action(s->ctx,a,v);
}
