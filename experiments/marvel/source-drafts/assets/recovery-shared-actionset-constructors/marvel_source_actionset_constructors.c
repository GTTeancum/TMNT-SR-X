#include "marvel_source_actionset_constructors.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceActionSetCtorOps *ops)
{
    const MarvelSourceInputActionLookupOps *lookup=ops&&ops->membership?ops->membership->lookup:0;
    const MarvelSourceControllerActionSetOps *owner=lookup?lookup->actionset:0;
    return owner&&owner->lifecycle?owner->lifecycle->scalar:0;
}

/* #11880 original scalar wrapper allocation/field store, distinct direction
 * wrapper allocation/field store, Object ctor. Then real CURRENT wrappers
 * again and exact observable collection / original delegate subscriptions,
 * scalar before direction. Handler ctor occurs even if actual observable
 * collection is null, before failed add callvirt. */
bool marvel_source_input_action_set_ctor(const MarvelSourceActionSetCtorOps *ops,
                                          const MarvelSourceInputActionSet *set)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionLookupOps *lookup;
    const MarvelSourceInputActionCollection *actions=0;
    const MarvelSourceInputDirectionCollection *directions=0;
    const MarvelSourceActionSetScalarObservable *scalar_observable=0;
    const MarvelSourceActionSetDirectionObservable *direction_observable=0;
    const MarvelSourceInputCollectionChangedDelegate *handler=0;
    if(!s||!set||!ops->construct_actions||!ops->construct_actions(s->ctx,&actions)||!actions||
        !ops->write_actions||!ops->write_actions(s->ctx,set,actions)||
        !ops->construct_directions||!ops->construct_directions(s->ctx,&directions)||!directions||
        !ops->write_directions||!ops->write_directions(s->ctx,set,directions)||
        !ops->object_ctor||!ops->object_ctor(s->ctx,set))return false;
    lookup=ops->membership->lookup;actions=0;
    if(!lookup->actionset->get_actions||!lookup->actionset->get_actions(s->ctx,set,&actions)||!actions||
        !ops->get_actions_observable||!ops->get_actions_observable(s->ctx,actions,&scalar_observable)||
        !ops->construct_set_collection_handler||!ops->construct_set_collection_handler(s->ctx,set,&handler)||!handler||
        !scalar_observable||!ops->subscribe_actions||!ops->subscribe_actions(s->ctx,scalar_observable,handler))
        return false;
    directions=0;handler=0;
    return lookup->get_directions&&lookup->get_directions(s->ctx,set,&directions)&&directions&&
        ops->get_directions_observable&&ops->get_directions_observable(s->ctx,directions,&direction_observable)&&
        ops->construct_set_collection_handler&&ops->construct_set_collection_handler(s->ctx,set,&handler)&&handler&&
        direction_observable&&ops->subscribe_directions&&ops->subscribe_directions(s->ctx,direction_observable,handler);
}

/* #11883 actual literal Name backing-field store, no notification. */
bool marvel_source_input_action_set_set_name(const MarvelSourceActionSetCtorOps *ops,
                                              const MarvelSourceInputActionSet *set,const MarvelSourceInputSetName *name)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&set&&ops->write_name&&ops->write_name(s->ctx,set,name);
}

/* #11881 exact noarg ctor then source Name setter with original String. */
bool marvel_source_input_action_set_ctor_name(const MarvelSourceActionSetCtorOps *ops,
                                               const MarvelSourceInputActionSet *set,const MarvelSourceInputSetName *name)
{
    return marvel_source_input_action_set_ctor(ops,set)&&marvel_source_input_action_set_set_name(ops,set,name);
}

/* #11913 same original callback bound to BOTH collection events. Ignores
 * event args and notifies literal "Actions" even for direction collection. */
bool marvel_source_input_action_set_collection_changed(const MarvelSourceActionSetCtorOps *ops,
                                                         const MarvelSourceInputActionSet *set)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&set&&ops->membership->notify_set_property&&
        ops->membership->notify_set_property(s->ctx,set,MARVEL_SOURCE_ACTION_SET_ACTIONS);
}
