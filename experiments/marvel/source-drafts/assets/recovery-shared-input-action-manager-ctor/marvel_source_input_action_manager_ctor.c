#include "marvel_source_input_action_manager_ctor.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputActionManagerCtorOps *ops)
{
    return ops&&ops->owner&&ops->owner->lifecycle?ops->owner->lifecycle->scalar:0;
}

/* #11854 actual new List<InputActionSet>, retained backing field store,
 * Object ctor on same reserved manager, then actual singleton field.
 * No early singleton publication or guessed global owner. */
bool marvel_source_input_action_manager_ctor(const MarvelSourceInputActionManagerCtorOps *ops,
                                              const MarvelSourceInputActionManager *manager)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionSetList *sets=0;
    return s&&manager&&ops->construct_action_sets&&ops->construct_action_sets(s->ctx,&sets)&&sets&&
        ops->write_action_sets&&ops->write_action_sets(s->ctx,manager,sets)&&
        ops->object_ctor&&ops->object_ctor(s->ctx,manager)&&
        ops->write_singleton_field&&ops->write_singleton_field(s->ctx,manager);
}

/* #11855 only actual retained static field read, including genuine null. */
bool marvel_source_input_action_manager_get_singleton(const MarvelSourceInputActionManagerCtorOps *ops,
                                                       const MarvelSourceInputActionManager **out)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionManager *manager=0;
    if(!s||!out||!ops->read_singleton_field||!ops->read_singleton_field(s->ctx,&manager))return false;
    *out=manager;return true;
}

/* #11856 original ContextManager.Singleton.Serializing first. True
 * short-circuits without reading private _serializing; false reads that
 * actual receiver field. No assumed mode, context creation, or mutation. */
bool marvel_source_input_action_manager_get_serializing(const MarvelSourceInputActionManagerCtorOps *ops,
                                                         const MarvelSourceInputActionManager *manager,bool *out)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceDirectionContextManager *context=0;
    bool serializing;
    if(!s||!manager||!out||!ops->get_context_manager||
        !ops->get_context_manager(s->ctx,&context)||!context||
        !ops->get_context_serializing||!ops->get_context_serializing(s->ctx,context,&serializing))return false;
    if(!serializing&&(!ops->read_serializing_field||
        !ops->read_serializing_field(s->ctx,manager,&serializing)))return false;
    *out=serializing;return true;
}

/* #11857 literal field store. Does not mutate ContextManager serializing. */
bool marvel_source_input_action_manager_set_serializing(const MarvelSourceInputActionManagerCtorOps *ops,
                                                         const MarvelSourceInputActionManager *manager,bool serializing)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&manager&&ops->write_serializing_field&&ops->write_serializing_field(s->ctx,manager,serializing);
}
