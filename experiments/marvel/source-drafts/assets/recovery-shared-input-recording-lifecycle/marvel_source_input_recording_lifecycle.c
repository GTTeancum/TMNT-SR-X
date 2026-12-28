#include "marvel_source_input_recording_lifecycle.h"

static const MarvelSourceInputActionEdgeOps *edge_ops(const MarvelSourceInputRecordingLifecycleOps *ops)
{
    if(!ops||!ops->held||!ops->held->edge||
        (ops->value&&ops->value->edge!=ops->held->edge))return 0;
    return ops->held->edge;
}
static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceInputActionEdgeOps *e)
{
    return e&&e->owner&&e->owner->lifecycle?e->owner->lifecycle->scalar:0;
}
static bool own_data(const MarvelSourceInputActionEdgeOps *e,const MarvelSourceInputScalarOps *s,
                     const MarvelSourceScalarAction *a,const MarvelSourceRecordedInputData **out)
{
    *out=0;
    return e->get_recorded_data&&e->get_recorded_data(s->ctx,a,out);
}
static bool own_type(const MarvelSourceInputRecordingLifecycleOps *ops,const MarvelSourceInputActionEdgeOps *e,
                     const MarvelSourceInputScalarOps *s,const MarvelSourceScalarAction *a,int32_t *out)
{
    const MarvelSourceRecordedInputData *d;
    return own_data(e,s,a,&d)&&d&&ops->get_recorded_type&&ops->get_recorded_type(s->ctx,d,out);
}
/* Source Assert.Throw(bool,string) #9920 forwards to #9921 literal ret.
 * Both Type getters happen (and may fail); mismatched Type does NOT throw
 * or select a different branch in this exact original compiled body. */
static bool initial_type_compare(const MarvelSourceInputRecordingLifecycleOps *ops,const MarvelSourceInputActionEdgeOps *e,
                                 const MarvelSourceInputScalarOps *s,const MarvelSourceScalarAction *a,const MarvelSourceRecordedInputData *d)
{
    int32_t actual,other;
    return own_type(ops,e,s,a,&actual)&&d&&ops->get_recorded_type&&ops->get_recorded_type(s->ctx,d,&other);
}
/* #11666/#11667 check own type3, only if not true re-read own data/type
 * for secondary type2 (bools) or type1 (float values). */
static bool branch_type(const MarvelSourceInputRecordingLifecycleOps *ops,const MarvelSourceInputActionEdgeOps *e,
                        const MarvelSourceInputScalarOps *s,const MarvelSourceScalarAction *a,int32_t secondary,bool *out)
{
    int32_t type;
    if(!own_type(ops,e,s,a,&type))return false;
    if(type==3){*out=true;return true;}
    if(!own_type(ops,e,s,a,&type))return false;
    *out=type==secondary;
    return true;
}

/* #11666 exact own Type check and destination writes; original held wrapper
 * #11787 calls virtual #11786/override, fresh/value are direct base bodies.
 * No toggling UseRecordedData. Actual query providers remain external. */
bool marvel_source_recordable_action_record(const MarvelSourceInputRecordingLifecycleOps *ops,
                                             const MarvelSourceScalarAction *action,int32_t type,
                                             const MarvelSourceRecordedInputData *dest)
{
    const MarvelSourceInputActionEdgeOps *e=edge_ops(ops);
    const MarvelSourceInputScalarOps *s=source_ops(e);
    bool branch,hit;
    float val;
    if(!s||!action||!initial_type_compare(ops,e,s,action,dest)||
        !branch_type(ops,e,s,action,2,&branch))return false;
    if(branch){
        if(!marvel_source_action_is_triggered_all(ops->held,action,type,&hit)||
            !ops->set_recorded_triggered||!ops->set_recorded_triggered(s->ctx,dest,hit)||
            !marvel_source_action_base_edge(e,action,type,MARVEL_SOURCE_ACTION_JUST_TRIGGERED,&hit)||
            !ops->set_recorded_just_triggered||!ops->set_recorded_just_triggered(s->ctx,dest,hit))return false;
    }
    if(!branch_type(ops,e,s,action,1,&branch))return false;
    if(branch) {
        if(!ops->value||!marvel_source_action_base_get_value(ops->value,action,type,false,false,&val)||
            !ops->set_recorded_value||!ops->set_recorded_value(s->ctx,dest,val)||
            !marvel_source_action_base_get_value(ops->value,action,type,true,false,&val)||
            !ops->set_recorded_value_just_pressed||!ops->set_recorded_value_just_pressed(s->ctx,dest,val))return false;
    }
    return true;
}

/* #11667 exact destination RecordedData getter before EACH source getter;
 * null destination callvirt fails after source getter, not beforehand. */
bool marvel_source_recordable_action_playback(const MarvelSourceInputRecordingLifecycleOps *ops,
                                               const MarvelSourceScalarAction *action,
                                               const MarvelSourceRecordedInputData *from)
{
    const MarvelSourceInputActionEdgeOps *e=edge_ops(ops);
    const MarvelSourceInputScalarOps *s=source_ops(e);
    const MarvelSourceRecordedInputData *dest;
    bool branch,hit;
    float val;
    if(!s||!action||!initial_type_compare(ops,e,s,action,from)||
        !branch_type(ops,e,s,action,2,&branch))return false;
    if(branch) {
        if(!own_data(e,s,action,&dest)||!ops->held->get_recorded_triggered||
            !ops->held->get_recorded_triggered(s->ctx,from,&hit)||!dest||
            !ops->set_recorded_triggered||!ops->set_recorded_triggered(s->ctx,dest,hit)||
            !own_data(e,s,action,&dest)||!e->get_recorded_just_triggered||
            !e->get_recorded_just_triggered(s->ctx,from,&hit)||!dest||
            !ops->set_recorded_just_triggered||!ops->set_recorded_just_triggered(s->ctx,dest,hit))return false;
    }
    if(!branch_type(ops,e,s,action,1,&branch))return false;
    if(branch) {
        if(!own_data(e,s,action,&dest)||!ops->value||!ops->value->get_recorded_value||
            !ops->value->get_recorded_value(s->ctx,from,&val)||!dest||
            !ops->set_recorded_value||!ops->set_recorded_value(s->ctx,dest,val)||
            !own_data(e,s,action,&dest)||!ops->value->get_recorded_value_just_pressed||
            !ops->value->get_recorded_value_just_pressed(s->ctx,from,&val)||!dest||
            !ops->set_recorded_value_just_pressed||!ops->set_recorded_value_just_pressed(s->ctx,dest,val))return false;
    }
    return true;
}

/* #11684 original own RecordedHeld data then direct #11803, setter on
 * captured same destination; no recorded-flag change or virtual replay. */
bool marvel_source_recordable_held_record(const MarvelSourceInputRecordingLifecycleOps *ops,
                                          const MarvelSourceScalarAction *action,int32_t type)
{
    const MarvelSourceInputActionEdgeOps *e=edge_ops(ops);
    const MarvelSourceInputScalarOps *s=source_ops(e);
    const MarvelSourceRecordedHeldInputData *dest=0;
    bool hit;
    return s&&action&&e->get_held_recorded_data&&e->get_held_recorded_data(s->ctx,action,&dest)&&
        marvel_source_held_action_just_triggered(e,action,type,&hit)&&dest&&
        ops->set_held_recorded_just_triggered&&ops->set_held_recorded_just_triggered(s->ctx,dest,hit);
}

/* #11685 exact own recorded-held destination getter, actual given data
 * RecordedIsJustTriggered, setter on captured destination. */
bool marvel_source_recordable_held_playback(const MarvelSourceInputRecordingLifecycleOps *ops,
                                            const MarvelSourceScalarAction *action,
                                            const MarvelSourceRecordedHeldInputData *from)
{
    const MarvelSourceInputActionEdgeOps *e=edge_ops(ops);
    const MarvelSourceInputScalarOps *s=source_ops(e);
    const MarvelSourceRecordedHeldInputData *dest=0;
    bool hit;
    return s&&action&&e->get_held_recorded_data&&e->get_held_recorded_data(s->ctx,action,&dest)&&
        from&&e->get_held_recorded_just_triggered&&e->get_held_recorded_just_triggered(s->ctx,from,&hit)&&
        dest&&ops->set_held_recorded_just_triggered&&ops->set_held_recorded_just_triggered(s->ctx,dest,hit);
}
