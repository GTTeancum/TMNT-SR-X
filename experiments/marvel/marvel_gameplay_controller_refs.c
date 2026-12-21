#include "marvel_gameplay_controller_refs.h"

MarvelGameplayRefsResult marvel_gameplay_refs_reset(MarvelGameplayController controller,
                                                     const MarvelGameplayRefResetOps *ops)
{
    if (!controller.value || !ops || !ops->inherited_reset || !ops->construct_ref ||
        !ops->assign_ref)
        return MARVEL_GAMEPLAY_REFS_UNAVAILABLE;
    if (!ops->inherited_reset(ops->ctx, controller))
        return MARVEL_GAMEPLAY_REFS_INCOMPLETE;

    for (int i=0; i<MARVEL_GAMEPLAY_REF_COUNT; ++i) {
        const MarvelGameplayRefSlot slot=(MarvelGameplayRefSlot)i;
        const bool direction=slot==MARVEL_GAMEPLAY_MOVE_ANALOG ||
                             slot==MARVEL_GAMEPLAY_MOVE_DIGITAL;
        MarvelGameplayActionRef ref;
        if (!ops->construct_ref(ops->ctx, controller, slot, direction, &ref) ||
            !ref.value || !ops->assign_ref(ops->ctx, controller, slot, ref))
            return MARVEL_GAMEPLAY_REFS_INCOMPLETE;
    }
    return MARVEL_GAMEPLAY_REFS_COMPLETE;
}

MarvelGameplayRefsResult marvel_gameplay_refs_tick(MarvelGameplayController controller,
                                                    const MarvelGameplayRefTickOps *ops)
{
    if (!controller.value || !ops || !ops->inherited_tick || !ops->read_ref ||
        !ops->read_input_kind || !ops->read_input_handle || !ops->tick_ref)
        return MARVEL_GAMEPLAY_REFS_UNAVAILABLE;
    if (!ops->inherited_tick(ops->ctx, controller))
        return MARVEL_GAMEPLAY_REFS_INCOMPLETE;

    for (int i=0; i<MARVEL_GAMEPLAY_REF_COUNT; ++i) {
        const MarvelGameplayRefSlot slot=(MarvelGameplayRefSlot)i;
        MarvelGameplayActionRef ref;
        int32_t kind;
        uint64_t handle;
        /* Resolve arguments for each actual call, not once for the whole
           visit. The original also reads them before a null receiver
           would prevent dispatch. */
        if (!ops->read_ref(ops->ctx, controller, slot, &ref) ||
            !ops->read_input_kind(ops->ctx, controller, &kind) ||
            !ops->read_input_handle(ops->ctx, controller, &handle) ||
            !ref.value || !ops->tick_ref(ops->ctx, ref, kind, handle))
            return MARVEL_GAMEPLAY_REFS_INCOMPLETE;
    }
    return MARVEL_GAMEPLAY_REFS_COMPLETE;
}
