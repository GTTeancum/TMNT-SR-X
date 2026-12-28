#include "marvel_source_recorded_action_constructors.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceRecordedActionCtorOps *ops)
{
    const MarvelSourceInputActionEdgeOps *e=ops?ops->edge:0;
    return e&&e->owner&&e->owner->lifecycle?e->owner->lifecycle->scalar:0;
}

/* #11649 is literal backing field store of supplied Type. No enum range
 * correction, state reset, dispatch or source notification. */
bool marvel_source_recorded_action_data_set_type(const MarvelSourceRecordedActionCtorOps *ops,
                                                 const MarvelSourceRecordedInputData *data,int32_t type)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&data&&ops->write_type_field&&ops->write_type_field(s->ctx,data,type);
}

/* #11650 actual field initializes to Type3 BEFORE Object .ctor, then
 * original property setter #11649 with supplied Type, including any
 * representable original enum integer; no current value reads. */
bool marvel_source_recorded_action_data_ctor(const MarvelSourceRecordedActionCtorOps *ops,
                                             const MarvelSourceRecordedInputData *data,int32_t type)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&data&&ops->write_type_field&&ops->write_type_field(s->ctx,data,3)&&
        ops->object_ctor_data&&ops->object_ctor_data(s->ctx,data)&&
        marvel_source_recorded_action_data_set_type(ops,data,type);
}

/* #11658 real newobj ordinary RecordableInputActionData(Type2) then
 * actual RecordedData field store BEFORE original InputAction base ctor.
 * Reserve provider must be genuine source allocation, not a replacement
 * data record; prior actual data writes are not rolled back. */
bool marvel_source_recordable_action_ctor(const MarvelSourceRecordedActionCtorOps *ops,
                                           const MarvelSourceScalarAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceRecordedInputData *data=0;
    return s&&action&&ops->reserve_recorded_data&&ops->reserve_recorded_data(s->ctx,&data)&&data&&
        marvel_source_recorded_action_data_ctor(ops,data,2)&&
        ops->write_recorded_data_field&&ops->write_recorded_data_field(s->ctx,action,data)&&
        ops->base_input_action_ctor&&ops->base_input_action_ctor(s->ctx,action);
}
