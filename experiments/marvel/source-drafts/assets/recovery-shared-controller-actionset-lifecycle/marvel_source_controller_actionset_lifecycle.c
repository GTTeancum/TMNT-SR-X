#include "marvel_source_controller_actionset_lifecycle.h"

static const MarvelSourceInputScalarOps *source_ops(const MarvelSourceControllerActionSetOps *ops)
{
    return ops && ops->lifecycle ? ops->lifecycle->scalar : 0;
}

/* InputManagerBase.ActivateSet #12066 is literal ret. */
bool marvel_source_input_manager_base_activate_set(const MarvelSourceControllerActionSetOps *ops,
                                                   const MarvelSourceInputManager *manager,
                                                   const MarvelSourceInputSetName *set,
                                                   int32_t type,uint64_t handle)
{
    (void)set;(void)type;(void)handle;
    return source_ops(ops) && manager;
}

/* #11631 shared override: actual initialized, then source type13, then
 * actual Ready. Only there visit the already retained platform handle array
 * in actual index order; each length and element uses a fresh ref read.
 * No real device request, no invented handle/equality/array or platform init. */
bool marvel_source_input_manager_standard_activate_set(const MarvelSourceControllerActionSetOps *ops,
                                                       const MarvelSourceInputManager *manager,
                                                       const MarvelSourceInputSetName *set,
                                                       int32_t type,uint64_t handle)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    bool initialized,ready;
    if (!s || !manager || !ops->get_manager_initialized ||
        !ops->get_manager_initialized(s->ctx,manager,&initialized))return false;
    if (initialized && type==MARVEL_SOURCE_SCALAR_CUSTOM_PLATFORM) {
        if (!ops->get_manager_ready || !ops->get_manager_ready(s->ctx,manager,&ready))return false;
        if (ready) {
            for (int32_t i=0;;++i) {
                const MarvelSourceInputPlatformHandleArray *handles=0;
                int32_t length;
                bool equal;
                if (!ops->read_platform_handles || !ops->read_platform_handles(s->ctx,manager,&handles) || !handles ||
                    !ops->platform_handles_length || !ops->platform_handles_length(s->ctx,handles,&length) || length<0)
                    return false;
                if (i>=length)break;
                handles=0;
                if (!ops->read_platform_handles(s->ctx,manager,&handles) || !handles ||
                    !ops->platform_handle_equals || !ops->platform_handle_equals(s->ctx,handles,i,handle,&equal))
                    return false;
                if (equal) {
                    MarvelSourceInputActiveSetArray *sets=0;
                    return ops->read_active_sets && ops->read_active_sets(s->ctx,manager,&sets) && sets &&
                           ops->write_active_set && ops->write_active_set(s->ctx,sets,i,set);
                }
            }
        }
    }
    return marvel_source_input_manager_base_activate_set(ops,manager,set,type,handle);
}

bool marvel_source_input_manager_virtual_activate_set(const MarvelSourceControllerActionSetOps *ops,
                                                      const MarvelSourceInputManager *manager,
                                                      const MarvelSourceInputSetName *set,
                                                      int32_t type,uint64_t handle)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    MarvelSourceInputActivateSetBody body;
    if (!s || !manager || !ops->resolve_activate_set_body ||
        !ops->resolve_activate_set_body(s->ctx,manager,&body))return false;
    switch(body) {
    case MARVEL_SOURCE_INPUT_ACTIVATE_BASE:
        return marvel_source_input_manager_base_activate_set(ops,manager,set,type,handle);
    case MARVEL_SOURCE_INPUT_ACTIVATE_STANDARD:
        return marvel_source_input_manager_standard_activate_set(ops,manager,set,type,handle);
    default:return false;
    }
}

/* #19874 actual InputHandle setter first, then actual _inputType field. */
bool marvel_source_controller_base_set_input_type(const MarvelSourceControllerActionSetOps *ops,
                                                  const MarvelSourceScalarController *controller,
                                                  int32_t type,uint64_t handle)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    return s && controller && ops->set_input_handle && ops->set_input_handle(s->ctx,controller,handle) &&
           ops->set_input_type && ops->set_input_type(s->ctx,controller,type);
}

/* #19875 singleton -> ActiveSet -> actual virtual GetControllerType ->
 * InputHandle -> actual virtual ActivateSet. All argument reads precede the
 * callvirt null receiver failure; deltaTime is unused by this base body. */
bool marvel_source_controller_base_tick(const MarvelSourceControllerActionSetOps *ops,
                                        const MarvelSourceScalarController *controller,
                                        float delta_time)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputManager *manager=0;
    const MarvelSourceInputSetName *set=0;
    int32_t type;
    uint64_t handle;
    (void)delta_time;
    if (!s || !controller || !ops->get_manager_singleton || !ops->get_manager_singleton(s->ctx,&manager) ||
        !ops->get_active_set || !ops->get_active_set(s->ctx,controller,&set) ||
        !s->get_controller_type || !s->get_controller_type(s->ctx,controller,&type) ||
        !ops->get_input_handle || !ops->get_input_handle(s->ctx,controller,&handle))return false;
    return marvel_source_input_manager_virtual_activate_set(ops,manager,set,type,handle);
}

/* #19886 is literal ret; not an ID/action reset or derived reset body. */
bool marvel_source_controller_base_reset(const MarvelSourceControllerActionSetOps *ops,
                                         const MarvelSourceScalarController *controller)
{
    return source_ops(ops) && controller;
}

/* Reuse the exact existing shared InputAction.Tick body with actual virtual
 * method qualification from the same preceding lifecycle owner. */
static bool action_tick(const MarvelSourceControllerActionSetOps *ops,const MarvelSourceScalarAction *action,float delta_time)
{
    const MarvelSourceInputRepeatLifecycleOps *life=ops->lifecycle;
    MarvelSourceScalarActionTickBody body;
    return action && life->resolve_action_tick_body &&
           life->resolve_action_tick_body(life->scalar->ctx,action,&body) &&
           body==MARVEL_SOURCE_SCALAR_ACTION_TICK_BASE &&
           marvel_source_scalar_action_tick_base(life,action,delta_time);
}

/* #11899 actual Actions collection -> enumerator, actual MoveNext/Current,
 * actual virtual InputAction.Tick, source finally Dispose if nonnull. */
bool marvel_source_input_action_set_tick(const MarvelSourceControllerActionSetOps *ops,
                                        const MarvelSourceInputActionSet *set,float delta_time)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionCollection *actions=0;
    MarvelSourceInputActionEnumerator *enumerator=0;
    bool completed=false;
    if (!s || !set || !ops->get_actions || !ops->get_actions(s->ctx,set,&actions) || !actions ||
        !ops->begin_actions || !ops->dispose_actions || !ops->begin_actions(s->ctx,actions,&enumerator) || !enumerator)
        return false;
    for (;;) {
        bool next;
        const MarvelSourceScalarAction *action=0;
        if (!ops->move_next_action || !ops->move_next_action(s->ctx,enumerator,&next))break;
        if (!next) {completed=true;break;}
        if (!ops->current_action || !ops->current_action(s->ctx,enumerator,&action) ||
            !action_tick(ops,action,delta_time))break;
    }
    return ops->dispose_actions(s->ctx,enumerator) && completed;
}

/* #11864 actual retained list of sets; original list enumerator finally must
 * dispose after all successfully acquired iterations, including failure. */
bool marvel_source_input_action_manager_tick(const MarvelSourceControllerActionSetOps *ops,
                                             const MarvelSourceInputActionManager *manager,float delta_time)
{
    const MarvelSourceInputScalarOps *s=source_ops(ops);
    const MarvelSourceInputActionSetList *sets=0;
    MarvelSourceInputSetEnumerator *enumerator=0;
    bool completed=false;
    if (!s || !manager || !ops->read_action_sets || !ops->read_action_sets(s->ctx,manager,&sets) || !sets ||
        !ops->begin_sets || !ops->dispose_sets || !ops->begin_sets(s->ctx,sets,&enumerator) || !enumerator)
        return false;
    for (;;) {
        bool next;
        const MarvelSourceInputActionSet *set=0;
        if (!ops->move_next_set || !ops->move_next_set(s->ctx,enumerator,&next))break;
        if (!next) {completed=true;break;}
        if (!ops->current_set || !ops->current_set(s->ctx,enumerator,&set) ||
            !marvel_source_input_action_set_tick(ops,set,delta_time))break;
    }
    return ops->dispose_sets(s->ctx,enumerator) && completed;
}
