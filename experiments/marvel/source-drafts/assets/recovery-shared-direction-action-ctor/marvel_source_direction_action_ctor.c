#include "marvel_source_direction_action_ctor.h"

static const MarvelSourceDirectionAxis axes[]={
    MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,
    MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT
};
static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceDirectionActionCtorOps *ops)
{
    const MarvelSourceDirectionActionSetBindingOps *b=ops&&ops->direction?ops->direction->binding:0;
    const MarvelSourceInputIdBindingOps *id=b?b->scalar_binding:0;
    const MarvelSourceControllerActionSetOps *owner=id&&id->lookup?id->lookup->actionset:0;
    const MarvelSourceInputScalarOps *s=owner&&owner->lifecycle?owner->lifecycle->scalar:0;
    return s&&ops->base&&ops->base->owner==owner&&b->direction&&b->direction->ctx==s->ctx?s:0;
}
static bool editor_mode(const MarvelSourceDirectionInitOps *init,const MarvelSourceInputScalarOps *s,bool *editor)
{
    const MarvelSourceDirectionContextManager *context=0;
    return init->get_context_manager&&init->get_context_manager(s->ctx,&context)&&context&&
        init->get_editor_mode&&init->get_editor_mode(s->ctx,context,editor);
}

/* #11804 actual new InputActionID() then DIRECT axis backing field store
 * four times in Up/Down/Left/Right order (not axis property setters).
 * Then shared exact BaseInputAction #11759, then actual editor branch.
 * The original editor-only String[4] is created/stored, each item gets
 * a distinct actual _directionActions field reread and original empty
 * String literal; no synthetic array in ordinary noneditor mode. */
bool marvel_source_direction_action_ctor(const MarvelSourceDirectionActionCtorOps *ops,
                                          const MarvelSourceDirectionAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceDirectionInitOps *init;
    const MarvelSourceBaseInputAction *base=0;
    const MarvelSourceDirectionActionNameArray *array=0;
    bool editor;
    if(!s||!action)return false;
    init=ops->direction;
    for(unsigned i=0;i<sizeof axes/sizeof axes[0];++i){
        const MarvelSourceDirectionScalarId *id=0;
        if(!ops->construct_scalar_id_noarg||!ops->construct_scalar_id_noarg(s->ctx,&id)||!id||
            !init->write_axis_id||!init->write_axis_id(s->ctx,action,axes[i],id))return false;
    }
    if(!ops->qualify_direction_base||!ops->qualify_direction_base(s->ctx,action,&base)||!base||
        !marvel_source_base_input_action_ctor(ops->base,base)||!editor_mode(init,s,&editor))return false;
    if(!editor)return true;
    if(!ops->construct_action_names||!ops->construct_action_names(s->ctx,4,&array)||!array||
        !ops->write_action_names||!ops->write_action_names(s->ctx,action,array))return false;
    for(int32_t i=0;i<4;++i){
        const MarvelSourceInputSetName *empty=0;
        array=0;
        /* Actual ldstr argument evaluation precedes null stelem.ref failure. */
        if(!init->read_action_names||!init->read_action_names(s->ctx,action,&array)||
            !init->binding->scalar_binding->get_empty_id_string||
            !init->binding->scalar_binding->get_empty_id_string(s->ctx,&empty)||!empty||
            !array||!init->write_action_name_at||!init->write_action_name_at(s->ctx,array,i,empty))return false;
    }
    return true;
}

/* #11703 is only direct InputDirectionAction .ctor, distinct recorded
 * data is not created until actual #11708 Init. */
bool marvel_source_recordable_direction_action_ctor(const MarvelSourceDirectionActionCtorOps *ops,
                                                     const MarvelSourceDirectionAction *action)
{
    return marvel_source_direction_action_ctor(ops,action);
}

/* #11806 actual Actions field store (including null) BEFORE EditorMode.
 * If editor and actual action manager Serializing true, direct original
 * #11821 InitDirectionActions. No init on editor=false or serializing=false. */
bool marvel_source_direction_action_set_actions(const MarvelSourceDirectionActionCtorOps *ops,
                                                const MarvelSourceDirectionAction *action,
                                                const MarvelSourceDirectionActionNameArray *array)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceDirectionInitOps *init;
    const MarvelSourceInputActionManager *manager=0;
    bool editor,serializing;
    if(!s||!action||!ops->write_action_names||!ops->write_action_names(s->ctx,action,array))return false;
    init=ops->direction;
    if(!editor_mode(init,s,&editor))return false;
    if(!editor)return true;
    if(!init->binding->scalar_binding->get_action_manager_singleton||
        !init->binding->scalar_binding->get_action_manager_singleton(s->ctx,&manager)||!manager||
        !init->get_serializing||!init->get_serializing(s->ctx,manager,&serializing))return false;
    return !serializing||marvel_source_direction_action_init_actions(init,action);
}
