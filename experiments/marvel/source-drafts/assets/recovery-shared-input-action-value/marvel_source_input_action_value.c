#include "marvel_source_input_action_value.h"
#include <math.h>

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputActionValueOps *ops)
{
    return ops && ops->edge && ops->edge->owner && ops->edge->owner->lifecycle ?
           ops->edge->owner->lifecycle->scalar : 0;
}

/* #12378 original IL bge.un / ble.un comparisons: reversed bounds assign
 * maximum=original minimum, not a swap; unordered values skip each clamp. */
float marvel_source_paris_clamp_single(float value,float minimum,float maximum)
{
    if (maximum<minimum)maximum=minimum;
    if (value<minimum)return minimum;
    if (value>maximum)return maximum;
    return value;
}

/* Actual repeated source whole-Action query. Fresh via actual original
 * shared #11788/#11664 virtual edge method; ordinary #11787 wrapper calls
 * genuine original virtual #11786(type,-1), never a generic held result. */
static bool action_query(const MarvelSourceInputActionValueOps *ops,const MarvelSourceScalarAction *action,
                         int32_t type,bool just_pressed,bool *hit)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    if (just_pressed)return marvel_source_action_virtual_edge(ops->edge,action,type,MARVEL_SOURCE_ACTION_JUST_TRIGGERED,hit);
    const MarvelSourceInputRepeatLifecycleOps *life=ops->edge->owner->lifecycle;
    return life->action_is_triggered && life->action_is_triggered(s->ctx,action,type,-1,hit);
}

/* Actual #11791 source row switch, different from fresh-edge row queries.
 * Button/key/mouse rows add the actual whole-Action query bool per reached
 * row; Axis adds abs(actual value), with exact source combo-index!=0 guard
 * INCLUDING -1, and guard occurs even before keyboard-type skip. */
static bool accumulate_row(const MarvelSourceInputActionValueOps *ops,const MarvelSourceScalarAction *action,
                           const MarvelSourceDirectionInputData *row,int32_t type,bool just_pressed,bool smooth,float *sum)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionEdgeOps *edge=ops->edge;
    int32_t source;
    bool hit;
    if (!row || !edge->get_input_source || !edge->get_input_source(s->ctx,row,&source))return false;
    switch(source) {
    case MARVEL_SOURCE_ACTION_INPUT_AXIS: {
        int32_t group,id;
        const MarvelSourceInputManager *manager=0;
        float deadzone,value;
        if (!edge->get_combo_group || !edge->get_combo_group(s->ctx,row,&group))return false;
        if (group!=0) {
            if (!action_query(ops,action,type,just_pressed,&hit))return false;
            if (!hit)return true;
        }
        if (type==MARVEL_SOURCE_ACTION_KEYBOARD)return true;
        if (!edge->owner->get_manager_singleton || !edge->owner->get_manager_singleton(s->ctx,&manager) ||
            !edge->get_input_id || !edge->get_input_id(s->ctx,row,&id) ||
            !edge->get_input_deadzone || !edge->get_input_deadzone(s->ctx,row,&deadzone) || !manager ||
            !edge->manager_axis || !edge->manager_axis(s->ctx,manager,type,id,deadzone,just_pressed,true,smooth,&value))return false;
        *sum += fabsf(value);
        return true;
    }
    case MARVEL_SOURCE_ACTION_INPUT_BUTTON:
        if (type==MARVEL_SOURCE_ACTION_KEYBOARD)return true;
        break;
    case MARVEL_SOURCE_ACTION_INPUT_KEY:
    case MARVEL_SOURCE_ACTION_INPUT_MOUSE:
        if (type!=MARVEL_SOURCE_ACTION_KEYBOARD)return true;
        break;
    default:
        return true;
    }
    if (!action_query(ops,action,type,just_pressed,&hit))return false;
    *sum += hit ? 1.0f : 0.0f;
    return true;
}

/* #11791 actual reset/Network gate (not Debug), real GetInputs list and
 * source finally. Accumulate every reached row before final abs/Clamp. */
bool marvel_source_action_base_get_value(const MarvelSourceInputActionValueOps *ops,const MarvelSourceScalarAction *action,
                                         int32_t type,bool just_pressed,bool smooth,float *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceDirectionInputs *inputs=0;
    MarvelSourceDirectionEnumerator *enumerator=0;
    const MarvelSourceInputDirectionOps *collection;
    bool reset,completed=false;
    float sum=0.0f;
    if (!s || !action || !result || !s->get_was_just_reset || !s->get_was_just_reset(s->ctx,action,&reset))return false;
    if (reset || type==MARVEL_SOURCE_ACTION_NETWORK) {*result=0.0f;return true;}
    collection=ops->edge->input_collections;
    if (!ops->edge->get_inputs || !ops->edge->get_inputs(s->ctx,action,type,&inputs) || !inputs ||
        !collection || collection->ctx!=s->ctx || !collection->begin_inputs || !collection->dispose_inputs ||
        !collection->begin_inputs(s->ctx,inputs,&enumerator) || !enumerator)return false;
    for (;;) {
        bool next;
        const MarvelSourceDirectionInputData *row=0;
        if (!collection->move_next_input || !collection->move_next_input(s->ctx,enumerator,&next))break;
        if (!next) {completed=true;break;}
        if (!collection->get_current_input || !collection->get_current_input(s->ctx,enumerator,&row) ||
            !accumulate_row(ops,action,row,type,just_pressed,smooth,&sum))break;
    }
    if (!collection->dispose_inputs(s->ctx,enumerator) || !completed)return false;
    *result=marvel_source_paris_clamp_single(fabsf(sum),0.0f,1.0f);
    return true;
}

/* #11665 actual recorded override: only real UseRecordedData decides.
 * Actual recorded field depends on justPressed, no base clamp/guards. */
bool marvel_source_action_recordable_get_value(const MarvelSourceInputActionValueOps *ops,const MarvelSourceScalarAction *action,
                                               int32_t type,bool just_pressed,bool smooth,float *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceRecordedInputData *recorded=0;
    bool use;
    float value;
    if (!s || !action || !result || !ops->edge->get_use_recorded_data || !ops->edge->get_use_recorded_data(s->ctx,action,&use))return false;
    if (!use)return marvel_source_action_base_get_value(ops,action,type,just_pressed,smooth,result);
    if (!ops->edge->get_recorded_data || !ops->edge->get_recorded_data(s->ctx,action,&recorded) || !recorded)return false;
    if (just_pressed) {
        if (!ops->get_recorded_value_just_pressed || !ops->get_recorded_value_just_pressed(s->ctx,recorded,&value))return false;
    } else if (!ops->get_recorded_value || !ops->get_recorded_value(s->ctx,recorded,&value))return false;
    *result=value;return true;
}

bool marvel_source_action_virtual_get_value(const MarvelSourceInputActionValueOps *ops,const MarvelSourceScalarAction *action,
                                            int32_t type,bool just_pressed,bool smooth,float *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    MarvelSourceActionValueBody body;
    if (!s || !action || !result || !ops->resolve_action_value_body || !ops->resolve_action_value_body(s->ctx,action,&body))return false;
    switch(body) {
    case MARVEL_SOURCE_ACTION_VALUE_BASE:return marvel_source_action_base_get_value(ops,action,type,just_pressed,smooth,result);
    case MARVEL_SOURCE_ACTION_VALUE_RECORDABLE:return marvel_source_action_recordable_get_value(ops,action,type,just_pressed,smooth,result);
    default:return false;
    }
}
