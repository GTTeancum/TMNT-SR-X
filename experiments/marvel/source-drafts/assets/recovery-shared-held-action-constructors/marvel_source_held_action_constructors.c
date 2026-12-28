#include "marvel_source_held_action_constructors.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceHeldActionCtorOps *o)
{
    return o&&o->base&&o->base->base&&o->base->bindings&&
        o->base->base->owner==o->base->bindings->owner&&o->base->base->owner&&
        o->base->base->owner->lifecycle?o->base->base->owner->lifecycle->scalar:0;
}
/* #11797 exact initial field writes, not property setters, before actual
 * same inherited #11760 source body. Repeat float matches IL 0x3da3d70a. */
bool marvel_source_held_action_ctor(const MarvelSourceHeldActionCtorOps *o,const MarvelSourceScalarAction *a)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&a&&o->write_initial_delay&&o->write_initial_delay(s->ctx,a,0.25f)&&
        o->write_repeat_delay&&o->write_repeat_delay(s->ctx,a,0.08f)&&
        marvel_source_input_action_base_ctor(o->base,a);
}
/* #11677 actual held data type Object ctor only. */
bool marvel_source_recorded_held_data_ctor(const MarvelSourceHeldActionCtorOps *o,const MarvelSourceRecordedHeldInputData *d)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&d&&o->object_ctor_held_data&&o->object_ctor_held_data(s->ctx,d);
}
/* #11678 actual distinct recorded-held child before HeldInputAction ctor. */
bool marvel_source_recordable_held_action_ctor(const MarvelSourceHeldActionCtorOps *o,const MarvelSourceScalarAction *a)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceRecordedHeldInputData *d=0;
    return s&&a&&o->reserve_held_data&&o->reserve_held_data(s->ctx,&d)&&d&&
        marvel_source_recorded_held_data_ctor(o,d)&&o->write_held_data&&
        o->write_held_data(s->ctx,a,d)&&marvel_source_held_action_ctor(o,a);
}
static bool notify(const MarvelSourceHeldActionCtorOps *o,const MarvelSourceScalarAction *a,MarvelSourceHeldDelayProperty prop)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    const MarvelSourceBaseInputAction *base=0;
    const MarvelSourceInputSetName *p=0;
    return s&&o->metadata&&o->metadata->base==o->base->base&&
        o->get_delay_literal&&o->get_delay_literal(s->ctx,prop,&p)&&p&&
        o->base->qualify_scalar_base&&o->base->qualify_scalar_base(s->ctx,a,&base)&&base&&
        marvel_source_base_input_action_notify(o->metadata,base,p);
}
/* #11799/#11801 direct value store, then original base notification.
 * No clamping or recomputed default. */
bool marvel_source_held_set_initial_delay(const MarvelSourceHeldActionCtorOps *o,const MarvelSourceScalarAction *a,float v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&a&&o->write_initial_delay&&o->write_initial_delay(s->ctx,a,v)&&notify(o,a,MARVEL_SOURCE_HELD_INITIAL_DELAY);
}
bool marvel_source_held_set_repeat_delay(const MarvelSourceHeldActionCtorOps *o,const MarvelSourceScalarAction *a,float v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&a&&o->write_repeat_delay&&o->write_repeat_delay(s->ctx,a,v)&&notify(o,a,MARVEL_SOURCE_HELD_REPEAT_DELAY);
}
#define GETTER(fn,field) \
bool fn(const MarvelSourceHeldActionCtorOps *o,const MarvelSourceScalarAction *a,float *out) \
{const MarvelSourceInputScalarOps *s=scalar(o);float v; \
 if(!s||!a||!out||!o->field||!o->field(s->ctx,a,&v))return false; \
 *out=v;return true;}
GETTER(marvel_source_held_get_initial_delay,read_initial_delay)
GETTER(marvel_source_held_get_repeat_delay,read_repeat_delay)
