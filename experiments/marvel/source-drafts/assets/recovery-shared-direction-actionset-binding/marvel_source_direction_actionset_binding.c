#include "marvel_source_direction_actionset_binding.h"

bool marvel_source_direction_action_set_set(const MarvelSourceDirectionActionSetBindingOps *ops,
                                             const MarvelSourceDirectionAction *action,
                                             const MarvelSourceInputActionSet *set)
{
    static const MarvelSourceDirectionAxis order[]={
        MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,
        MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT
    };
    const MarvelSourceInputDirectionOps *direction;
    const MarvelSourceInputIdBindingOps *binding;
    const MarvelSourceInputScalarOps *scalar;
    if(!ops||!(direction=ops->direction)||!(binding=ops->scalar_binding)||
        !binding->lookup||!binding->lookup->actionset||!binding->lookup->actionset->lifecycle||
        !(scalar=binding->lookup->actionset->lifecycle->scalar)||direction->ctx!=scalar->ctx||
        !action||!ops->write_direction_set||!ops->write_direction_set(scalar->ctx,action,set))
        return false;
    /* #11817 getter then actual _set field reread for EACH scalar setter.
     * Null axis callvirt fails only after evaluating its Set argument. */
    for(unsigned i=0;i<sizeof order/sizeof order[0];++i){
        const MarvelSourceDirectionScalarId *axis=0;
        const MarvelSourceInputActionSet *current_set=0;
        const MarvelSourceScalarId *same_id=0;
        if(!direction->get_axis_id||
            !direction->get_axis_id(scalar->ctx,action,order[i],&axis)||
            !ops->read_direction_set||!ops->read_direction_set(scalar->ctx,action,&current_set)||
            !axis||!ops->qualify_axis_id||!ops->qualify_axis_id(scalar->ctx,axis,&same_id)||!same_id||
            !marvel_source_scalar_id_set_set(binding,same_id,current_set))
            return false;
    }
    return true;
}
