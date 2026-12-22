#include "marvel_local_controller_prepare.h"

MarvelLocalControllerPrepareResult marvel_local_controller_prepare(
    const MarvelLocalControllerPrepareOps *ops, int32_t original_kind,
    uint64_t original_handle, MarvelGameplayController *out)
{
    if (!ops || !out || !ops->construct_registered_controller ||
        !ops->virtual_reset || !ops->assign_input_kind || !ops->assign_input_handle)
        return MARVEL_LOCAL_CONTROLLER_PREPARE_UNAVAILABLE;

    MarvelGameplayController controller = {0};
    if (!ops->construct_registered_controller(ops->ctx, &controller) ||
        !controller.value ||
        !ops->virtual_reset(ops->ctx, controller) ||
        !ops->assign_input_kind(ops->ctx, controller, original_kind) ||
        !ops->assign_input_handle(ops->ctx, controller, original_handle))
        return MARVEL_LOCAL_CONTROLLER_PREPARE_INCOMPLETE;

    *out = controller;
    return MARVEL_LOCAL_CONTROLLER_PREPARE_COMPLETE;
}
