#include "marvel_source_recorded_direction_data_ctors.h"

static const MarvelSourceDirectionAxis axes[]={
    MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,
    MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT
};
static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceRecordedDirectionDataCtorOps *ops)
{
    const MarvelSourceDirectionActionSetBindingOps *b=ops?ops->binding:0;
    const MarvelSourceInputIdBindingOps *id=b?b->scalar_binding:0;
    const MarvelSourceControllerActionSetOps *owner=id&&id->lookup?id->lookup->actionset:0;
    const MarvelSourceInputScalarOps *s=owner&&owner->lifecycle?owner->lifecycle->scalar:0;
    return s&&b->direction&&b->direction->ctx==s->ctx&&ops->edges&&ops->edges->owner==owner?s:0;
}
/* Original axis getter then actual ID.Action then isinst. Null ID is
 * source callvirt failure; null Action is successful null isinst. */
static bool get_recordable(const MarvelSourceRecordedDirectionDataCtorOps *ops,const MarvelSourceInputScalarOps *s,
                           const MarvelSourceDirectionAction *direction,MarvelSourceDirectionAxis axis,
                           const MarvelSourceScalarAction **recordable)
{
    const MarvelSourceDirectionScalarId *axis_id=0;
    const MarvelSourceScalarId *same_id=0;
    const MarvelSourceScalarAction *action=0,*cast=0;
    const MarvelSourceDirectionActionSetBindingOps *b=ops->binding;
    if(!direction||!b->direction->get_axis_id||
        !b->direction->get_axis_id(s->ctx,direction,axis,&axis_id)||!axis_id||
        !b->qualify_axis_id||!b->qualify_axis_id(s->ctx,axis_id,&same_id)||!same_id||
        !s->read_id_action||!s->read_id_action(s->ctx,same_id,&action))return false;
    if(action&&(!ops->isinst_recordable_action||
        !ops->isinst_recordable_action(s->ctx,action,&cast)||(cast&&cast!=action)))return false;
    *recordable=cast;return true;
}

/* #11700 exact logical source metadata constructor. First short-circuit
 * isinst assertion calls compiled Assert.Throw #9920->#9921 literal ret,
 * so false type check does not itself reject; second genuine reads then
 * enforce actual callvirt on the returned recordable action. */
bool marvel_source_recorded_direction_data_ctor_from_action(const MarvelSourceRecordedDirectionDataCtorOps *ops,
                                                            const MarvelSourceRecordedDirectionData *data,
                                                            const MarvelSourceDirectionAction *direction)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    if(!s||!data||!ops->object_ctor||!ops->object_ctor(s->ctx,data))return false;
    for(unsigned i=0;i<sizeof axes/sizeof axes[0];++i){
        const MarvelSourceScalarAction *action=0;
        if(!get_recordable(ops,s,direction,axes[i],&action))return false;
        if(!action)break; /* original short-circuit false assertion */
    }
    for(unsigned i=0;i<sizeof axes/sizeof axes[0];++i){
        const MarvelSourceScalarAction *action=0;
        const MarvelSourceRecordedInputData *recorded=0;
        if(!get_recordable(ops,s,direction,axes[i],&action)||!action||
            !ops->edges->get_recorded_data||!ops->edges->get_recorded_data(s->ctx,action,&recorded)||
            !ops->set_axis_data||!ops->set_axis_data(s->ctx,data,axes[i],recorded))return false;
    }
    /* Original independently reads each stored data getter before setting
     * Type1. Genuine null was stored above, and fails here only if still
     * null. Same child refs are reused, not cloned or deduplicated. */
    for(unsigned i=0;i<sizeof axes/sizeof axes[0];++i){
        const MarvelSourceRecordedInputData *recorded=0;
        if(!ops->get_axis_data||!ops->get_axis_data(s->ctx,data,axes[i],&recorded)||!recorded||
            !ops->set_recorded_type||!ops->set_recorded_type(s->ctx,recorded,1))return false;
    }
    return true;
}

/* #11699 distinct original noarg constructor, actual Object ctor and
 * four genuine new RecordableInputActionData(Type1) in source order. */
bool marvel_source_recorded_direction_data_ctor(const MarvelSourceRecordedDirectionDataCtorOps *ops,
                                                const MarvelSourceRecordedDirectionData *data)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    if(!s||!data||!ops->object_ctor||!ops->object_ctor(s->ctx,data))return false;
    for(unsigned i=0;i<sizeof axes/sizeof axes[0];++i){
        const MarvelSourceRecordedInputData *recorded=0;
        if(!ops->construct_action_data||!ops->construct_action_data(s->ctx,1,&recorded)||!recorded||
            !ops->set_axis_data||!ops->set_axis_data(s->ctx,data,axes[i],recorded))return false;
    }
    return true;
}
