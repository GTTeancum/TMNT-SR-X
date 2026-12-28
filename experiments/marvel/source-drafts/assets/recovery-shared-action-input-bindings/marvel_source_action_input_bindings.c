#include "marvel_source_action_input_bindings.h"

static const MarvelSourceInputScalarOps *scalar_ops(const MarvelSourceActionInputBindingsOps *ops)
{
    return ops && ops->owner && ops->owner->lifecycle ? ops->owner->lifecycle->scalar : 0;
}

/* #11777: actual _customInputs array then actual ldelem.ref at ButtonType.
 * Invalid index/null array is callback failure, never a new empty list. */
bool marvel_source_action_get_custom_inputs(const MarvelSourceActionInputBindingsOps *ops,
                                           const MarvelSourceScalarAction *action,
                                           int32_t button_type,const MarvelSourceDirectionInputs **out)
{
    const MarvelSourceInputScalarOps *scalar = scalar_ops(ops);
    const MarvelSourceActionCustomInputArray *array = 0;
    const MarvelSourceDirectionInputs *list = 0;
    if (!scalar || !action || !out || !ops->read_custom_array ||
        !ops->read_custom_array(scalar->ctx,action,&array) || !array ||
        !ops->get_custom_at || !ops->get_custom_at(scalar->ctx,array,button_type,&list))
        return false;
    *out = list;
    return true;
}

/* #11776 actual manager and virtual ButtonType, captured custom input list
 * Count, alternate field test/reread, else actual DefaultInputs.List. */
bool marvel_source_action_get_inputs_type(const MarvelSourceActionInputBindingsOps *ops,
                                         const MarvelSourceScalarAction *action,
                                         int32_t type,const MarvelSourceDirectionInputs **out)
{
    const MarvelSourceInputScalarOps *scalar = scalar_ops(ops);
    const MarvelSourceInputManager *manager = 0;
    const MarvelSourceDirectionInputs *list = 0;
    const MarvelSourceActionDefaultInputCollection *defaults = 0;
    int32_t button_type,count;
    if (!scalar || !action || !out || !ops->owner->get_manager_singleton ||
        !ops->owner->get_manager_singleton(scalar->ctx,&manager) || !manager ||
        !ops->get_button_type || !ops->get_button_type(scalar->ctx,manager,type,&button_type) ||
        !marvel_source_action_get_custom_inputs(ops,action,button_type,&list) || !list ||
        !ops->list_count || !ops->list_count(scalar->ctx,list,&count))
        return false;
    if (count > 0) {
        *out = list;
        return true;
    }
    list = 0;
    if (!ops->read_alternate || !ops->read_alternate(scalar->ctx,action,&list))
        return false;
    if (list) {
        list = 0;
        if (!ops->read_alternate(scalar->ctx,action,&list))
            return false;
    } else {
        if (!ops->get_default_inputs || !ops->get_default_inputs(scalar->ctx,action,&defaults) ||
            !defaults || !ops->get_default_list || !ops->get_default_list(scalar->ctx,defaults,&list))
            return false;
    }
    *out = list;
    return true;
}

/* #11775 null controller chooses actual literal 11. No default controller
 * enumeration or forced seat. Nonnull uses actual virtual controller type. */
bool marvel_source_action_get_inputs_controller(const MarvelSourceActionInputBindingsOps *ops,
                                               const MarvelSourceScalarAction *action,
                                               const MarvelSourceScalarController *controller,
                                               const MarvelSourceDirectionInputs **out)
{
    const MarvelSourceInputScalarOps *scalar = scalar_ops(ops);
    int32_t type = 11;
    if (!scalar || !action || !out)
        return false;
    if (controller && (!scalar->get_controller_type ||
        !scalar->get_controller_type(scalar->ctx,controller,&type)))
        return false;
    return marvel_source_action_get_inputs_type(ops,action,type,out);
}

/* #11779 clears exactly the retained custom list then original Reset setter.
 * Actual list mutation is not rolled back if later source write fails. */
bool marvel_source_action_clear_custom_inputs(const MarvelSourceActionInputBindingsOps *ops,
                                             const MarvelSourceScalarAction *action,int32_t button_type)
{
    const MarvelSourceInputScalarOps *scalar = scalar_ops(ops);
    const MarvelSourceDirectionInputs *list = 0;
    return scalar && marvel_source_action_get_custom_inputs(ops,action,button_type,&list) && list &&
        ops->list_clear && ops->list_clear(scalar->ctx,list) &&
        ops->owner->lifecycle->set_was_just_reset &&
        ops->owner->lifecycle->set_was_just_reset(scalar->ctx,action,true);
}
