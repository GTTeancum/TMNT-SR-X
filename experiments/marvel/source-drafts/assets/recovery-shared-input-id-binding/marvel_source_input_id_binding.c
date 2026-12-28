#include "marvel_source_input_id_binding.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputIdBindingOps *ops)
{
    return ops && ops->lookup && ops->lookup->actionset && ops->lookup->actionset->lifecycle ?
           ops->lookup->actionset->lifecycle->scalar : 0;
}

/* Actual #9158 virtual CollectionIDString.RaisePropertyChanged for the known
 * exact original literal names. Only ID checks current actual virtual ID
 * getter; genuine null invokes same actual virtual set_ID with source empty
 * String. Then #9682 -> #9683 direct base is literal no-op. No event or
 * readiness is invented. Reentrant null repair is the original source path,
 * not a guessed null fallback; actual field providers must honor real writes. */
static bool raise_property(const MarvelSourceInputIdBindingOps *ops,const MarvelSourceScalarId *id,
                           MarvelSourceInputIdProperty property)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    MarvelSourceInputRaiseBody body;
    if (!s || !id || !ops->resolve_raise_body ||
        !ops->resolve_raise_body(s->ctx,id,property,&body) ||
        body!=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING)return false;
    if (property==MARVEL_SOURCE_INPUT_PROPERTY_ID) {
        const MarvelSourceInputSetName *name=0;
        if (!ops->lookup->read_id_name || !ops->lookup->read_id_name(s->ctx,id,&name))return false;
        if (!name) {
            const MarvelSourceInputSetName *empty=0;
            if (!ops->get_empty_id_string || !ops->get_empty_id_string(s->ctx,&empty) || !empty ||
                !marvel_source_scalar_id_virtual_set_id(ops,id,empty))return false;
        }
    }
    return true;
}

/* #9673 direct inherited CollectionID<String>.set_ID, field store followed
 * by actual virtual RaisePropertyChanged("ID") then "IsEmpty". */
static bool collection_set_id(const MarvelSourceInputIdBindingOps *ops,const MarvelSourceScalarId *id,
                              const MarvelSourceInputSetName *name)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s && id && ops->write_id_name && ops->write_id_name(s->ctx,id,name) &&
           raise_property(ops,id,MARVEL_SOURCE_INPUT_PROPERTY_ID) &&
           raise_property(ops,id,MARVEL_SOURCE_INPUT_PROPERTY_IS_EMPTY);
}

/* #11832 actual Set backing store then actual virtual Set-property visit. */
bool marvel_source_scalar_id_set_set(const MarvelSourceInputIdBindingOps *ops,const MarvelSourceScalarId *id,
                                     const MarvelSourceInputActionSet *set)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s && id && ops->write_id_set && ops->write_id_set(s->ctx,id,set) &&
           raise_property(ops,id,MARVEL_SOURCE_INPUT_PROPERTY_SET);
}

/* Original #11836: inherited setter first; actual manager singleton and cast
 * then prior actual by-ID lookup; publish exact _action (including null).
 * Reread singleton and actual current _action for separate set-by-reference
 * lookup, store Set with its property visit, then original ID property visit.
 * Never reuse the incoming name or previous Action/Manager as later reads. */
bool marvel_source_scalar_id_base_set_id(const MarvelSourceInputIdBindingOps *ops,const MarvelSourceScalarId *id,
                                         const MarvelSourceInputSetName *name)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionManager *manager=0;
    const MarvelSourceScalarAction *action=0;
    const MarvelSourceInputActionSet *set=0;
    if (!s || !id || !collection_set_id(ops,id,name))return false;
    if (!ops->get_action_manager_singleton || !ops->get_action_manager_singleton(s->ctx,&manager) ||
        !ops->cast_to_input_action_id || !ops->cast_to_input_action_id(s->ctx,id) || !manager ||
        !marvel_source_input_manager_get_action_by_id(ops->lookup,manager,id,&action) ||
        !ops->write_id_action || !ops->write_id_action(s->ctx,id,action))return false;
    manager=0; action=0;
    if (!ops->get_action_manager_singleton(s->ctx,&manager) || !s->read_id_action ||
        !s->read_id_action(s->ctx,id,&action) || !manager ||
        !marvel_source_input_manager_get_set_by_action(ops->lookup,manager,action,&set) ||
        !marvel_source_scalar_id_set_set(ops,id,set))return false;
    return raise_property(ops,id,MARVEL_SOURCE_INPUT_PROPERTY_ID);
}

bool marvel_source_scalar_id_virtual_set_id(const MarvelSourceInputIdBindingOps *ops,const MarvelSourceScalarId *id,
                                            const MarvelSourceInputSetName *name)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    MarvelSourceInputSetIdBody body;
    return s && id && ops->resolve_set_id_body && ops->resolve_set_id_body(s->ctx,id,&body) &&
           body==MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE &&
           marvel_source_scalar_id_base_set_id(ops,id,name);
}
