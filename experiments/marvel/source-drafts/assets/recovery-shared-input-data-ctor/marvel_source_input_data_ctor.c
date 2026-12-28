#include "marvel_source_input_data_ctor.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputDataCtorOps *ops)
{
    const MarvelSourceInputDataMetadataOps *m=ops?ops->metadata:0;
    const MarvelSourceInputButtonMappingOps *map=m?m->mapping:0;
    const MarvelSourceControllerActionSetOps *owner=map&&map->bindings?map->bindings->owner:0;
    return owner&&owner->lifecycle&&map->edges&&map->edges->owner==owner&&
        m->manager&&m->manager->owner==owner?owner->lifecycle->scalar:0;
}
static bool binding_valid(MarvelSourceInputDataDefaultBinding field)
{
    return (unsigned)field<=MARVEL_SOURCE_INPUT_DATA_DEFAULT_RIGHT_AXIS;
}

/* #11931/#11933/#11935/#11937 literal source backing-field setters.
 * Values retained verbatim, no invented clamp or rectification. */
bool marvel_source_input_data_set_smooth(const MarvelSourceInputDataCtorOps *ops,const MarvelSourceDirectionInputData *data,bool value)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&data&&ops->write_smooth&&ops->write_smooth(s->ctx,data,value);
}
bool marvel_source_input_data_set_deadzone(const MarvelSourceInputDataCtorOps *ops,const MarvelSourceDirectionInputData *data,float value)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&data&&ops->write_deadzone&&ops->write_deadzone(s->ctx,data,value);
}
bool marvel_source_input_data_set_combo_group(const MarvelSourceInputDataCtorOps *ops,const MarvelSourceDirectionInputData *data,int32_t value)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&data&&ops->write_combo_group&&ops->write_combo_group(s->ctx,data,value);
}
bool marvel_source_input_data_set_swap_a_and_b(const MarvelSourceInputDataCtorOps *ops,const MarvelSourceDirectionInputData *data,bool value)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&data&&ops->write_swap_a_and_b&&ops->write_swap_a_and_b(s->ctx,data,value);
}

/* #11938..#11945 exact four retained typed defaults, no mapping/preswap
 * or source enum validation beyond selecting the actual property. */
bool marvel_source_input_data_get_default_binding(const MarvelSourceInputDataCtorOps *ops,const MarvelSourceDirectionInputData *data,
                                                  MarvelSourceInputDataDefaultBinding field,int32_t *out)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    int32_t value;
    if(!s||!data||!out||!binding_valid(field)||!ops->read_default_binding||
        !ops->read_default_binding(s->ctx,data,field,&value))return false;
    *out=value;return true;
}
bool marvel_source_input_data_set_default_binding(const MarvelSourceInputDataCtorOps *ops,const MarvelSourceDirectionInputData *data,
                                                  MarvelSourceInputDataDefaultBinding field,int32_t value)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s&&data&&binding_valid(field)&&ops->write_default_binding&&
        ops->write_default_binding(s->ctx,data,field,value);
}

/* #11925 exact original direct initial backing writes BEFORE Object ctor.
 * Float literal exact IEEE Single 0x3e99999a. Fields absent from actual
 * ctor (e.g., Smooth/SwapAandB) are not separately written; genuine source
 * reservation supplies original default zero initialization. No calls to
 * higher-layer metadata setters that would run editor gates. */
bool marvel_source_input_data_ctor(const MarvelSourceInputDataCtorOps *ops,const MarvelSourceDirectionInputData *data)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputDataMetadataOps *m;
    if(!s||!data)return false;
    m=ops->metadata;
    return m->write_editor_field&&m->write_editor_field(s->ctx,data,MARVEL_SOURCE_INPUT_DATA_AXIS,2)&&
        m->write_source&&m->write_source(s->ctx,data,4)&&
        m->write_input_id&&m->write_input_id(s->ctx,data,-1)&&
        ops->write_deadzone&&ops->write_deadzone(s->ctx,data,0x1.333334p-2f)&&
        ops->write_combo_group&&ops->write_combo_group(s->ctx,data,-1)&&
        ops->write_default_binding&&
        ops->write_default_binding(s->ctx,data,MARVEL_SOURCE_INPUT_DATA_DEFAULT_LEFT_BUTTON,17)&&
        ops->write_default_binding(s->ctx,data,MARVEL_SOURCE_INPUT_DATA_DEFAULT_RIGHT_BUTTON,17)&&
        ops->write_default_binding(s->ctx,data,MARVEL_SOURCE_INPUT_DATA_DEFAULT_LEFT_AXIS,10)&&
        ops->write_default_binding(s->ctx,data,MARVEL_SOURCE_INPUT_DATA_DEFAULT_RIGHT_AXIS,10)&&
        ops->object_ctor&&ops->object_ctor(s->ctx,data);
}
