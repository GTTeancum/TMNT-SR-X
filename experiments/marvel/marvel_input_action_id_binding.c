#include "marvel_input_action_id_binding.h"

MarvelInputIDBindResult marvel_input_bind_action_id(const MarvelInputIDBindOps *ops,
    MarvelGameplayActionRef ref, MarvelInputNameObject id)
{
    if (!ops || !ref.value || !ops->set_inherited_id ||
        !ops->resolve_ordinary_action_for_id || !ops->store_bound_action ||
        !ops->resolve_set_for_bound_action || !ops->store_bound_set || !ops->notify_changed)
        return MARVEL_INPUT_ID_BIND_UNAVAILABLE;

    MarvelInputActionObject action;
    if (!ops->set_inherited_id(ops->ctx,ref,id) ||
        !ops->resolve_ordinary_action_for_id(ops->ctx,ref,&action) ||
        !ops->store_bound_action(ops->ctx,ref,action))
        return MARVEL_INPUT_ID_BIND_INCOMPLETE;

    MarvelInputSetObject set;
    if (!ops->resolve_set_for_bound_action(ops->ctx,ref,&set) ||
        !ops->store_bound_set(ops->ctx,ref,set) ||
        !ops->notify_changed(ops->ctx,ref,MARVEL_INPUT_ID_CHANGED_SET) ||
        !ops->notify_changed(ops->ctx,ref,MARVEL_INPUT_ID_CHANGED_ID))
        return MARVEL_INPUT_ID_BIND_INCOMPLETE;
    return MARVEL_INPUT_ID_BIND_COMPLETE;
}
