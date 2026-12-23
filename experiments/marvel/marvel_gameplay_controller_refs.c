#include "marvel_gameplay_controller_refs.h"
#include <stddef.h>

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

static void note_basic_visit(MarvelGameplayBasicTickReceipt *r,
                             MarvelGameplayRefSlot slot, MarvelGameplayRefTickVisit v)
{
    switch (slot) {
    case MARVEL_GAMEPLAY_MOVE_ANALOG: r->move_analog=v; break;
    case MARVEL_GAMEPLAY_MOVE_DIGITAL: r->move_digital=v; break;
    case MARVEL_GAMEPLAY_JUMP: r->jump=v; break;
    case MARVEL_GAMEPLAY_ATTACK: r->attack=v; break;
    default: break;
    }
}

static MarvelGameplayRefsResult tick_refs(MarvelGameplayController controller,
                                          const MarvelGameplayRefTickOps *ops,
                                          MarvelGameplayBasicTickReceipt *out)
{
    if (!controller.value || !ops || !ops->inherited_tick || !ops->read_ref ||
        !ops->read_input_kind || !ops->read_input_handle || !ops->tick_ref)
        return MARVEL_GAMEPLAY_REFS_UNAVAILABLE;
    if (!ops->inherited_tick(ops->ctx, controller))
        return MARVEL_GAMEPLAY_REFS_INCOMPLETE;

    MarvelGameplayBasicTickReceipt observed={.controller=controller};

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
        if (out)
            note_basic_visit(&observed, slot, (MarvelGameplayRefTickVisit){ref,kind,handle});
    }
    if (out) *out=observed;
    return MARVEL_GAMEPLAY_REFS_COMPLETE;
}

MarvelGameplayRefsResult marvel_gameplay_refs_tick(MarvelGameplayController controller,
                                                    const MarvelGameplayRefTickOps *ops)
{
    return tick_refs(controller,ops,NULL);
}

MarvelGameplayRefsResult marvel_gameplay_refs_tick_observe_basic(
    MarvelGameplayController controller, const MarvelGameplayRefTickOps *ops,
    MarvelGameplayBasicTickReceipt *out)
{
    return out ? tick_refs(controller,ops,out) : MARVEL_GAMEPLAY_REFS_UNAVAILABLE;
}
