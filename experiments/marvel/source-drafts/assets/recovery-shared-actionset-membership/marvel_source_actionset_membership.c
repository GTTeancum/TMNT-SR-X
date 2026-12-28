#include "marvel_source_actionset_membership.h"
static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceActionSetMembershipOps *ops)
{
    return ops&&ops->lookup&&ops->lookup->actionset&&ops->lookup->actionset->lifecycle?
        ops->lookup->actionset->lifecycle->scalar:0;
}

/* #11902/#11907 exact source name lookup then null inequality. */
bool marvel_source_input_set_has_action(const MarvelSourceActionSetMembershipOps *ops,
                                        const MarvelSourceInputActionSet *set,const MarvelSourceInputSetName *name,bool *out)
{
    const MarvelSourceScalarAction *found=0;
    if(!source_ops(ops)||!out||!marvel_source_input_set_get_action_by_name(ops->lookup,set,name,&found))return false;
    *out=found!=0;return true;
}
bool marvel_source_input_set_has_direction_action(const MarvelSourceActionSetMembershipOps *ops,
                                                  const MarvelSourceInputActionSet *set,const MarvelSourceInputSetName *name,bool *out)
{
    const MarvelSourceDirectionAction *found=0;
    if(!source_ops(ops)||!out||!marvel_source_input_set_get_direction_by_name(ops->lookup,set,name,&found))return false;
    *out=found!=0;return true;
}

/* #11900 checks source name duplicate, then current scalar collection Add,
 * actual set-property event subscription, then exact name notification.
 * No added Set field assignment in this original scalar path. */
bool marvel_source_input_set_add_action(const MarvelSourceActionSetMembershipOps *ops,
                                        const MarvelSourceInputActionSet *set,const MarvelSourceScalarAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputSetName *name=0;
    const MarvelSourceInputActionCollection *collection=0;
    bool has;
    if(!s||!set||!action||!ops->lookup->get_scalar_name||
        !ops->lookup->get_scalar_name(s->ctx,action,&name)||
        !marvel_source_input_set_has_action(ops,set,name,&has))return false;
    if(has)return true;
    return ops->lookup->actionset->get_actions&&
        ops->lookup->actionset->get_actions(s->ctx,set,&collection)&&collection&&
        ops->add_action&&ops->add_action(s->ctx,collection,action)&&
        ops->subscribe_action&&ops->subscribe_action(s->ctx,action,set)&&
        ops->notify_set_property&&ops->notify_set_property(s->ctx,set,MARVEL_SOURCE_ACTION_SET_ACTIONS);
}

/* #11905 direction-specific Set propagation BEFORE collection Add, then
 * exact original delegate subscription and DirectionActions notification. */
bool marvel_source_input_set_add_direction_action(const MarvelSourceActionSetMembershipOps *ops,
                                                  const MarvelSourceInputActionSet *set,const MarvelSourceDirectionAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputSetName *name=0;
    const MarvelSourceInputDirectionCollection *collection=0;
    bool has;
    if(!s||!set||!action||!ops->lookup->get_direction_name||
        !ops->lookup->get_direction_name(s->ctx,action,&name)||
        !marvel_source_input_set_has_direction_action(ops,set,name,&has))return false;
    if(has)return true;
    return ops->direction_set&&ops->direction_set->scalar_binding&&ops->direction_set->scalar_binding->lookup==ops->lookup&&
        marvel_source_direction_action_set_set(ops->direction_set,action,set)&&
        ops->lookup->get_directions&&ops->lookup->get_directions(s->ctx,set,&collection)&&collection&&
        ops->add_direction&&ops->add_direction(s->ctx,collection,action)&&
        ops->subscribe_direction&&ops->subscribe_direction(s->ctx,action,set)&&
        ops->notify_set_property&&ops->notify_set_property(s->ctx,set,MARVEL_SOURCE_ACTION_SET_DIRECTION_ACTIONS);
}

/* #11901/#11906 ignore the original collection Remove result and always
 * visit notification on successful Remove operation. No source unsubscribe
 * or Set clearing, including genuine null argument. */
bool marvel_source_input_set_remove_action(const MarvelSourceActionSetMembershipOps *ops,
                                           const MarvelSourceInputActionSet *set,const MarvelSourceScalarAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionCollection *collection=0;
    bool ignored;
    return s&&set&&ops->lookup->actionset->get_actions&&
        ops->lookup->actionset->get_actions(s->ctx,set,&collection)&&collection&&
        ops->remove_action&&ops->remove_action(s->ctx,collection,action,&ignored)&&
        ops->notify_set_property&&ops->notify_set_property(s->ctx,set,MARVEL_SOURCE_ACTION_SET_ACTIONS);
}
bool marvel_source_input_set_remove_direction_action(const MarvelSourceActionSetMembershipOps *ops,
                                                     const MarvelSourceInputActionSet *set,const MarvelSourceDirectionAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputDirectionCollection *collection=0;
    bool ignored;
    return s&&set&&ops->lookup->get_directions&&ops->lookup->get_directions(s->ctx,set,&collection)&&collection&&
        ops->remove_direction&&ops->remove_direction(s->ctx,collection,action,&ignored)&&
        ops->notify_set_property&&ops->notify_set_property(s->ctx,set,MARVEL_SOURCE_ACTION_SET_DIRECTION_ACTIONS);
}
