#include "marvel_source_direction_init.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceDirectionInitOps *ops)
{
    const MarvelSourceDirectionActionSetBindingOps *b=ops?ops->binding:0;
    const MarvelSourceInputIdBindingOps *id=b?b->scalar_binding:0;
    const MarvelSourceInputScalarOps *s=id&&id->lookup&&id->lookup->actionset&&id->lookup->actionset->lifecycle?
        id->lookup->actionset->lifecycle->scalar:0;
    return s&&b->direction&&b->direction->ctx==s->ctx?s:0;
}
/* Source _directionActions String[] ordinal order differs from shared
 * provider axis enum. Source source-literal property names belong to axis. */
static const MarvelSourceDirectionAxis axes[]={
    MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,
    MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT
};
static bool axis_index(MarvelSourceDirectionAxis axis,int32_t *out)
{
    for(unsigned i=0;i<sizeof axes/sizeof axes[0];++i)
        if(axes[i]==axis){*out=(int32_t)i;return true;}
    return false;
}

/* #11808/#11810/#11812/#11814: actual retained axis store first. Actual
 * ContextManager.EditorMode, if true action manager Serializing, if false
 * read actual Actions field then current actual same axis ID and its
 * inherited ID String, store at actual ordinal, original property notify.
 * In ordinary noneditor branch no action manager/array/property visit. */
bool marvel_source_direction_action_set_axis(const MarvelSourceDirectionInitOps *ops,
                                              const MarvelSourceDirectionAction *action,
                                              MarvelSourceDirectionAxis axis,
                                              const MarvelSourceDirectionScalarId *id)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputIdBindingOps *binding;
    const MarvelSourceDirectionContextManager *context=0;
    const MarvelSourceInputActionManager *manager=0;
    const MarvelSourceDirectionActionNameArray *array=0;
    const MarvelSourceDirectionScalarId *current=0;
    const MarvelSourceScalarId *same_id=0;
    const MarvelSourceInputSetName *name=0;
    bool editor,serializing;
    int32_t index;
    if(!s||!action||!axis_index(axis,&index)||!ops->write_axis_id||
        !ops->write_axis_id(s->ctx,action,axis,id)||
        !ops->get_context_manager||!ops->get_context_manager(s->ctx,&context)||!context||
        !ops->get_editor_mode||!ops->get_editor_mode(s->ctx,context,&editor))return false;
    if(!editor)return true;
    binding=ops->binding->scalar_binding;
    if(!binding->get_action_manager_singleton||
        !binding->get_action_manager_singleton(s->ctx,&manager)||!manager||
        !ops->get_serializing||!ops->get_serializing(s->ctx,manager,&serializing))return false;
    if(serializing)return true;
    /* Original evaluates ID getter before stelem.ref, including actual null
     * array failure at store; no cached incoming ID shortcut. */
    return ops->read_action_names&&ops->read_action_names(s->ctx,action,&array)&&
        ops->binding->direction->get_axis_id&&
        ops->binding->direction->get_axis_id(s->ctx,action,axis,&current)&&current&&
        ops->binding->qualify_axis_id&&ops->binding->qualify_axis_id(s->ctx,current,&same_id)&&same_id&&
        binding->lookup->read_id_name&&binding->lookup->read_id_name(s->ctx,same_id,&name)&&
        array&&ops->write_action_name_at&&ops->write_action_name_at(s->ctx,array,index,name)&&
        ops->notify_axis_property&&ops->notify_axis_property(s->ctx,action,axis);
}

/* #11821 source Up/Down/Left/Right: actual _directionActions read/item,
 * null skips only that axis; on nonnull, distinct field/item reread,
 * actual #11586 constructor with exact second name (may genuinely null),
 * then exact original property setter. No new synthetic IDs or [] defaults. */
bool marvel_source_direction_action_init_actions(const MarvelSourceDirectionInitOps *ops,
                                                 const MarvelSourceDirectionAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    if(!s||!action||!ops->read_action_names||!ops->get_action_name_at)return false;
    for(unsigned i=0;i<sizeof axes/sizeof axes[0];++i){
        const MarvelSourceDirectionActionNameArray *array=0;
        const MarvelSourceInputSetName *name=0;
        const MarvelSourceDirectionScalarId *id=0;
        if(!ops->read_action_names(s->ctx,action,&array)||!array||
            !ops->get_action_name_at(s->ctx,array,(int32_t)i,&name))return false;
        if(!name)continue;
        array=0;name=0;
        if(!ops->read_action_names(s->ctx,action,&array)||!array||
            !ops->get_action_name_at(s->ctx,array,(int32_t)i,&name)||
            !ops->construct_scalar_id||!ops->construct_scalar_id(s->ctx,name,&id)||!id||
            !marvel_source_direction_action_set_axis(ops,action,axes[i],id))return false;
    }
    return true;
}

/* #11818 source direct InitDirectionActions body. */
bool marvel_source_direction_action_init_base(const MarvelSourceDirectionInitOps *ops,
                                              const MarvelSourceDirectionAction *action)
{
    return marvel_source_direction_action_init_actions(ops,action);
}

/* #11708 source base Init then actual distinct RecordedInputDirectionData
 * constructor (#11700), exact returned identity to original setter. */
bool marvel_source_direction_action_init_recorded(const MarvelSourceDirectionInitOps *ops,
                                                  const MarvelSourceDirectionAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceRecordedDirectionData *data=0;
    return s&&marvel_source_direction_action_init_base(ops,action)&&
        ops->construct_recorded_direction&&ops->construct_recorded_direction(s->ctx,action,&data)&&data&&
        ops->set_recorded_direction&&ops->set_recorded_direction(s->ctx,action,data);
}

/* Qualified actual #11894 child virtual dispatch, not a second init. */
bool marvel_source_direction_action_virtual_init(const MarvelSourceDirectionInitOps *ops,
                                                 const MarvelSourceDirectionAction *action)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    MarvelSourceDirectionActionInitBody body;
    if(!s||!action||!ops->resolve_init_body||!ops->resolve_init_body(s->ctx,action,&body))return false;
    switch(body){
    case MARVEL_SOURCE_DIRECTION_ACTION_INIT_BASE:return marvel_source_direction_action_init_base(ops,action);
    case MARVEL_SOURCE_DIRECTION_ACTION_INIT_RECORDED:return marvel_source_direction_action_init_recorded(ops,action);
    default:return false;
    }
}
