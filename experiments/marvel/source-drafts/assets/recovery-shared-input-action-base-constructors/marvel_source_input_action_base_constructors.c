#include "marvel_source_input_action_base_constructors.h"

static const MarvelSourceInputScalarOps *owner_scalar(const MarvelSourceControllerActionSetOps *owner)
{
    return owner&&owner->lifecycle?owner->lifecycle->scalar:0;
}
static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputActionCtorOps *ops)
{
    return ops&&ops->bindings&&ops->base&&ops->bindings->owner==ops->base->owner?
        owner_scalar(ops->base->owner):0;
}
/* #11759 actual new LocID #11572, initial _nameLocID store then Object
 * .ctor on same actual common BaseInputAction backing. */
bool marvel_source_base_input_action_ctor(const MarvelSourceBaseInputActionCtorOps *ops,
                                           const MarvelSourceBaseInputAction *action)
{
    const MarvelSourceInputScalarOps *s=ops?owner_scalar(ops->owner):0;
    const MarvelSourceInputActionLocId *loc=0;
    return s&&action&&ops->construct_loc_id&&ops->construct_loc_id(s->ctx,&loc)&&loc&&
        ops->write_name_loc_id&&ops->write_name_loc_id(s->ctx,action,loc)&&
        ops->object_ctor&&ops->object_ctor(s->ctx,action);
}

/* #11760 actual custom array length10 field store BEFORE common base.
 * Original per-index separate field read then new List<InputData>
 * constructor then stelem.ref (null array would fail only after newobj).
 * Actual default wrapper setter and getter, get_Collection, original
 * delegate constructor then CollectionChanged add. No fabricated list. */
bool marvel_source_input_action_base_ctor(const MarvelSourceInputActionCtorOps *ops,
                                           const MarvelSourceScalarAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceActionCustomInputArray *array=0;
    const MarvelSourceBaseInputAction *base=0;
    const MarvelSourceActionDefaultInputCollection *defaults=0;
    const MarvelSourceActionObservableInputCollection *collection=0;
    const MarvelSourceInputCollectionChangedDelegate *handler=0;
    if(!s||!action||!ops->construct_custom_array||!ops->construct_custom_array(s->ctx,10,&array)||!array||
        !ops->write_custom_array||!ops->write_custom_array(s->ctx,action,array)||
        !ops->qualify_scalar_base||!ops->qualify_scalar_base(s->ctx,action,&base)||!base||
        !marvel_source_base_input_action_ctor(ops->base,base))return false;
    for(int32_t i=0;i<10;++i){
        const MarvelSourceDirectionInputs *list=0;
        array=0;
        if(!ops->bindings->read_custom_array||!ops->bindings->read_custom_array(s->ctx,action,&array)||
            !ops->construct_input_list||!ops->construct_input_list(s->ctx,&list)||!list||
            !array||!ops->store_custom_at||!ops->store_custom_at(s->ctx,array,i,list))return false;
    }
    if(!ops->construct_default_inputs||!ops->construct_default_inputs(s->ctx,&defaults)||!defaults||
        !ops->write_default_inputs||!ops->write_default_inputs(s->ctx,action,defaults))return false;
    defaults=0;
    /* Original evaluates delegate constructor even for null returned
     * observable Collection; failed null add is only at callvirt. */
    return ops->bindings->get_default_inputs&&ops->bindings->get_default_inputs(s->ctx,action,&defaults)&&defaults&&
        ops->get_default_collection&&ops->get_default_collection(s->ctx,defaults,&collection)&&
        ops->construct_collection_changed_delegate&&ops->construct_collection_changed_delegate(s->ctx,action,&handler)&&handler&&
        collection&&ops->subscribe_collection_changed&&ops->subscribe_collection_changed(s->ctx,collection,handler);
}

/* #11761 original handler ignores event arguments; exact base property
 * notification literal Inputs on same source receiver. */
bool marvel_source_input_action_on_collection_changed(const MarvelSourceInputActionCtorOps *ops,
                                                        const MarvelSourceScalarAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceBaseInputAction *base=0;
    return s&&action&&ops->qualify_scalar_base&&ops->qualify_scalar_base(s->ctx,action,&base)&&base&&
        ops->base->notify_inputs_property&&ops->base->notify_inputs_property(s->ctx,base);
}
