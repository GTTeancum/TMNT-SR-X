#include "marvel_source_actionset_logical_notifications.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceActionSetLogicalOps *ops)
{
    return ops&&ops->owner&&ops->owner->lifecycle?ops->owner->lifecycle->scalar:0;
}

/* #11785 actual known InputAction override is literal ret. Base #11756
 * abstract; unknown virtual body must not silently become no-op. */
bool marvel_source_scalar_action_on_button_type_changed(const MarvelSourceActionSetLogicalOps *ops,
                                                        const MarvelSourceScalarAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    MarvelSourceScalarButtonTypeChangedBody body;
    return s&&action&&ops->resolve_scalar_button_type_changed_body&&
        ops->resolve_scalar_button_type_changed_body(s->ctx,action,&body)&&
        body==MARVEL_SOURCE_SCALAR_BUTTON_TYPE_CHANGED_INPUT_ACTION;
}
static bool clear_visit(const void *ctx,const MarvelSourceScalarAction *action,float ignored)
{
    const MarvelSourceActionSetLogicalOps *ops=ctx;
    (void)ignored;
    return action&&ops->defaults&&ops->defaults->bindings&&
        ops->defaults->bindings->owner==ops->owner&&
        marvel_source_action_clear_custom_inputs_default(ops->defaults,action);
}
static bool changed_visit(const void *ctx,const MarvelSourceScalarAction *action,float ignored)
{
    (void)ignored;
    return marvel_source_scalar_action_on_button_type_changed(ctx,action);
}

/* #11896 original actual Actions collection, each current scalar invokes
 * direct #11778 ClearCustomizations. No host-controller result cached
 * between rows, no direction-collection traversal or invented reset. */
bool marvel_source_input_action_set_clear_all_customizations(const MarvelSourceActionSetLogicalOps *ops,
                                                             const MarvelSourceInputActionSet *set)
{
    return source_ops(ops)&&marvel_source_input_action_set_visit_actions(ops->owner,set,0.0f,ops,clear_visit);
}
/* #11897 same original scalar collection, actual virtual method each row. */
bool marvel_source_input_action_set_on_button_type_changed(const MarvelSourceActionSetLogicalOps *ops,
                                                           const MarvelSourceInputActionSet *set)
{
    return source_ops(ops)&&marvel_source_input_action_set_visit_actions(ops->owner,set,0.0f,ops,changed_visit);
}

/* #11824 original direction override forwards Up/Down/Left/Right actual
 * axis getter, actual same backing scalar ID.Action, then original
 * virtual BaseInputAction.OnButtonTypeChanged. No nullable skip. */
bool marvel_source_direction_action_on_button_type_changed(const MarvelSourceActionSetLogicalOps *ops,
                                                           const MarvelSourceDirectionAction *action)
{
    static const MarvelSourceDirectionAxis order[]={
        MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,
        MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT
    };
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceDirectionActionSetBindingOps *b;
    if(!s||!action||!(b=ops->direction)||!b->direction||b->direction->ctx!=s->ctx||
        !b->scalar_binding||!b->scalar_binding->lookup||b->scalar_binding->lookup->actionset!=ops->owner)
        return false;
    for(unsigned i=0;i<sizeof order/sizeof order[0];++i){
        const MarvelSourceDirectionScalarId *axis=0;
        const MarvelSourceScalarId *same_id=0;
        const MarvelSourceScalarAction *child=0;
        if(!b->direction->get_axis_id||!b->direction->get_axis_id(s->ctx,action,order[i],&axis)||!axis||
            !b->qualify_axis_id||!b->qualify_axis_id(s->ctx,axis,&same_id)||!same_id||
            !s->read_id_action||!s->read_id_action(s->ctx,same_id,&child)||!child||
            !marvel_source_scalar_action_on_button_type_changed(ops,child))return false;
    }
    return true;
}
