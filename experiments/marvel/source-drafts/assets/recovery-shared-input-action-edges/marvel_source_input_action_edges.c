#include "marvel_source_input_action_edges.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputActionEdgeOps *ops)
{
    return ops && ops->owner && ops->owner->lifecycle ? ops->owner->lifecycle->scalar : 0;
}
static bool input_manager(const MarvelSourceInputActionEdgeOps *ops,const MarvelSourceInputManager **manager)
{
    *manager=0;
    return ops->owner->get_manager_singleton && ops->owner->get_manager_singleton(source_ops(ops)->ctx,manager);
}
static bool read_modifier(const MarvelSourceInputActionEdgeOps *ops,MarvelSourceActionModifier mod,bool *pressed)
{
    const MarvelSourceInputManager *manager;
    return input_manager(ops,&manager) && manager && ops->manager_modifier_pressed &&
           ops->manager_modifier_pressed(source_ops(ops)->ctx,manager,mod,pressed);
}

/* Actual keyboard branch in #11788/#11790: all three source modifier
 * queries are reached before actual key edge query, even when a modifier
 * will reject it. Original source key constants only. */
static bool keyboard_edge(const MarvelSourceInputActionEdgeOps *ops,const MarvelSourceDirectionInputData *row,
                          MarvelSourceActionEdgeMode mode,bool *hit)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputManager *manager;
    int32_t key;
    bool ctrl,alt,shift,edge;
    if (!ops->get_input_id || !ops->get_input_id(s->ctx,row,&key) ||
        !read_modifier(ops,MARVEL_SOURCE_ACTION_CTRL,&ctrl) ||
        !read_modifier(ops,MARVEL_SOURCE_ACTION_ALT,&alt) ||
        !read_modifier(ops,MARVEL_SOURCE_ACTION_SHIFT,&shift) ||
        !input_manager(ops,&manager) || !manager || !ops->manager_key_edge ||
        !ops->manager_key_edge(s->ctx,manager,key,false,mode,&edge))return false;
    *hit=edge && !(ctrl && key!=162 && key!=163) &&
                !(alt && key!=164 && key!=165) &&
                !(shift && key!=160 && key!=161);
    return true;
}

/* Same original row source branches except #11790 axis case is intentionally
 * no query/no hit. Actual manager singleton and arguments are visited in
 * the original callvirt argument order; no raw device state is used here. */
static bool row_edge(const MarvelSourceInputActionEdgeOps *ops,const MarvelSourceDirectionInputData *row,
                     int32_t type,MarvelSourceActionEdgeMode mode,bool *hit)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputManager *manager;
    int32_t source,id;
    if (!row || !ops->get_input_source || !ops->get_input_source(s->ctx,row,&source))return false;
    *hit=false;
    switch(source) {
    case MARVEL_SOURCE_ACTION_INPUT_BUTTON:
        if (type==MARVEL_SOURCE_ACTION_KEYBOARD)return true;
        if (!ops->get_preswapped_input_id || !ops->get_preswapped_input_id(s->ctx,row,type,&id) ||
            !input_manager(ops,&manager) || !manager || !ops->manager_button_edge)return false;
        return ops->manager_button_edge(s->ctx,manager,type,id,mode,hit);
    case MARVEL_SOURCE_ACTION_INPUT_AXIS: {
        float deadzone,value;
        if (mode==MARVEL_SOURCE_ACTION_JUST_RELEASED || type==MARVEL_SOURCE_ACTION_KEYBOARD)return true;
        if (!input_manager(ops,&manager) || !ops->get_input_id || !ops->get_input_id(s->ctx,row,&id) ||
            !ops->get_input_deadzone || !ops->get_input_deadzone(s->ctx,row,&deadzone) || !manager ||
            !ops->manager_axis || !ops->manager_axis(s->ctx,manager,type,id,deadzone,true,false,false,&value))return false;
        *hit=value!=0.0f;
        return true;
    }
    case MARVEL_SOURCE_ACTION_INPUT_KEY:
        return type!=MARVEL_SOURCE_ACTION_KEYBOARD || keyboard_edge(ops,row,mode,hit);
    case MARVEL_SOURCE_ACTION_INPUT_MOUSE:
        if (type!=MARVEL_SOURCE_ACTION_KEYBOARD)return true;
        if (!input_manager(ops,&manager) || !ops->get_input_id || !ops->get_input_id(s->ctx,row,&id) ||
            !manager || !ops->manager_mouse_edge)return false;
        return ops->manager_mouse_edge(s->ctx,manager,id,mode,hit);
    default:
        return true;
    }
}

/* #11788 and #11790 share exact guard/priority/list/combo/cleanup source
 * control. Standalone combo -1 returns true after finally. Other hits OR
 * source masked group bits, then (AFTER enumeration finally) check actual
 * virtual IsTriggered for ONLY original combo groups 0..3. */
bool marvel_source_action_base_edge(const MarvelSourceInputActionEdgeOps *ops,const MarvelSourceScalarAction *action,
                                     int32_t type,MarvelSourceActionEdgeMode mode,bool *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceScalarAction *prioritized=0;
    const MarvelSourceDirectionInputs *inputs=0;
    MarvelSourceDirectionEnumerator *enumerator=0;
    const MarvelSourceInputDirectionOps *collection;
    uint32_t combo_mask=0;
    bool reset,completed=false,standalone=false;
    if (!s || !action || !result || (mode!=MARVEL_SOURCE_ACTION_JUST_TRIGGERED && mode!=MARVEL_SOURCE_ACTION_JUST_RELEASED) ||
        !s->get_was_just_reset || !s->get_was_just_reset(s->ctx,action,&reset))return false;
    if (reset || type==MARVEL_SOURCE_ACTION_NETWORK || type==MARVEL_SOURCE_ACTION_DEBUG) {
        *result=false;return true;
    }
    if (!ops->read_prioritized_action || !ops->read_prioritized_action(s->ctx,action,&prioritized))return false;
    if (prioritized) {
        bool hit;
        prioritized=0;
        if (!ops->read_prioritized_action(s->ctx,action,&prioritized) || !prioritized ||
            !marvel_source_action_virtual_edge(ops,prioritized,type,mode,&hit))return false;
        if (hit) {*result=false;return true;}
    }
    collection=ops->input_collections;
    if (!ops->get_inputs || !ops->get_inputs(s->ctx,action,type,&inputs) || !inputs ||
        !collection || collection->ctx!=s->ctx || !collection->begin_inputs || !collection->dispose_inputs ||
        !collection->begin_inputs(s->ctx,inputs,&enumerator) || !enumerator)return false;
    for (;;) {
        bool next,hit;
        const MarvelSourceDirectionInputData *row=0;
        int32_t group;
        if (!collection->move_next_input || !collection->move_next_input(s->ctx,enumerator,&next))break;
        if (!next) {completed=true;break;}
        if (!collection->get_current_input || !collection->get_current_input(s->ctx,enumerator,&row) ||
            !row_edge(ops,row,type,mode,&hit))break;
        if (!hit)continue;
        if (!ops->get_combo_group || !ops->get_combo_group(s->ctx,row,&group))break;
        if (group==-1) {standalone=true;completed=true;break;}
        if (!ops->get_combo_group(s->ctx,row,&group))break;
        combo_mask|=UINT32_C(1)<<((uint32_t)group&UINT32_C(31));
    }
    if (!collection->dispose_inputs(s->ctx,enumerator) || !completed)return false;
    if (standalone) {*result=true;return true;}
    for (int32_t group=0;group<4;++group) {
        if (combo_mask&(UINT32_C(1)<<(uint32_t)group)) {
            bool hit;
            const MarvelSourceInputRepeatLifecycleOps *life=ops->owner->lifecycle;
            if (!life->action_is_triggered || !life->action_is_triggered(s->ctx,action,type,group,&hit))return false;
            if (hit) {*result=true;return true;}
        }
    }
    *result=false;return true;
}

/* #11664 original RecordableInputAction.IsJustTriggered override. Actual
 * recorded result bypasses base guards only on actual UseRecordedData. */
bool marvel_source_action_recordable_just_triggered(const MarvelSourceInputActionEdgeOps *ops,
                                                      const MarvelSourceScalarAction *action,int32_t type,bool *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceRecordedInputData *recorded=0;
    bool use,hit;
    if (!s || !action || !result || !ops->get_use_recorded_data || !ops->get_use_recorded_data(s->ctx,action,&use))return false;
    if (!use)return marvel_source_action_base_edge(ops,action,type,MARVEL_SOURCE_ACTION_JUST_TRIGGERED,result);
    if (!ops->get_recorded_data || !ops->get_recorded_data(s->ctx,action,&recorded) || !recorded ||
        !ops->get_recorded_just_triggered || !ops->get_recorded_just_triggered(s->ctx,recorded,&hit))return false;
    *result=hit;return true;
}

bool marvel_source_action_virtual_edge(const MarvelSourceInputActionEdgeOps *ops,const MarvelSourceScalarAction *action,
                                        int32_t type,MarvelSourceActionEdgeMode mode,bool *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    MarvelSourceActionEdgeBody body;
    if (!s || !action || !result || (mode!=MARVEL_SOURCE_ACTION_JUST_TRIGGERED && mode!=MARVEL_SOURCE_ACTION_JUST_RELEASED) ||
        !ops->resolve_action_edge_body || !ops->resolve_action_edge_body(s->ctx,action,mode,&body))return false;
    if (body==MARVEL_SOURCE_ACTION_EDGE_BASE)return marvel_source_action_base_edge(ops,action,type,mode,result);
    if (mode==MARVEL_SOURCE_ACTION_JUST_TRIGGERED && body==MARVEL_SOURCE_ACTION_EDGE_RECORDABLE)
        return marvel_source_action_recordable_just_triggered(ops,action,type,result);
    return false;
}

static bool read_id_action(const MarvelSourceInputScalarOps *s,const MarvelSourceScalarId *id,const MarvelSourceScalarAction **action)
{
    *action=0;return s->read_id_action && s->read_id_action(s->ctx,id,action);
}

/* #11841 original base: validity, reread current action, actual virtual
 * IsJustReleased. Genuine null initial ref is false, later null callvirt fails. */
bool marvel_source_scalar_id_base_is_just_released(const MarvelSourceInputActionEdgeOps *ops,const MarvelSourceScalarId *id,int32_t type,bool *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceScalarAction *action;
    if (!s || !id || !result || !read_id_action(s,id,&action))return false;
    if (!action) {*result=false;return true;}
    return read_id_action(s,id,&action) && action &&
           marvel_source_action_virtual_edge(ops,action,type,MARVEL_SOURCE_ACTION_JUST_RELEASED,result);
}

/* #11592 actual specialized override. Non13 really calls BASE IsJustTriggered
 * (#11839), not IsJustReleased; preserve that surprising source branch.
 * Type13: actual Action-if-present reset, current false then previousPressed. */
bool marvel_source_scalar_id_standard_is_just_released(const MarvelSourceInputActionEdgeOps *ops,const MarvelSourceScalarId *id,int32_t type,bool *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceScalarAction *action;
    bool reset,current,previous;
    if (!s || !id || !result)return false;
    if (type!=MARVEL_SOURCE_SCALAR_CUSTOM_PLATFORM)
        return marvel_source_scalar_id_base_is_just_triggered(s,id,type,result);
    if (!read_id_action(s,id,&action))return false;
    if (action) {
        if (!read_id_action(s,id,&action) || !action || !s->get_was_just_reset || !s->get_was_just_reset(s->ctx,action,&reset))return false;
        if (reset) {*result=false;return true;}
    }
    if (!s->read_id_current_pressed || !s->read_id_current_pressed(s->ctx,id,&current))return false;
    if (current) {*result=false;return true;}
    if (!s->read_id_previous_pressed || !s->read_id_previous_pressed(s->ctx,id,&previous))return false;
    *result=previous;return true;
}

bool marvel_source_scalar_id_virtual_is_just_released(const MarvelSourceInputActionEdgeOps *ops,const MarvelSourceScalarId *id,int32_t type,bool *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    MarvelSourceScalarIdBody body;
    if (!s || !id || !result || !ops->resolve_id_just_released_body || !ops->resolve_id_just_released_body(s->ctx,id,&body))return false;
    switch(body) {
    case MARVEL_SOURCE_SCALAR_ID_BASE:return marvel_source_scalar_id_base_is_just_released(ops,id,type,result);
    case MARVEL_SOURCE_SCALAR_ID_STANDARD:return marvel_source_scalar_id_standard_is_just_released(ops,id,type,result);
    default:return false;
    }
}

/* #19889 actual controller virtual type followed by current actual ID virtual
 * IsJustReleased. No generic IsReleased/held or prior scan substitution. */
bool marvel_source_scalar_controller_is_just_released(const MarvelSourceInputActionEdgeOps *ops,const MarvelSourceScalarController *controller,const MarvelSourceScalarId *id,bool *result)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    int32_t type;
    if (!s || !controller || !id || !result || !s->get_controller_type || !s->get_controller_type(s->ctx,controller,&type))return false;
    return marvel_source_scalar_id_virtual_is_just_released(ops,id,type,result);
}
