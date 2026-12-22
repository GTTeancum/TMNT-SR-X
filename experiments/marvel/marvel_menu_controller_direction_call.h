#ifndef MARVEL_MENU_CONTROLLER_DIRECTION_CALL_H
#define MARVEL_MENU_CONTROLLER_DIRECTION_CALL_H

#include "marvel_input_direction_just_value.h"

typedef struct {
    MarvelInputDirectionObject direction;
    int32_t kind;
    uint64_t handle;
    bool is_smooth;
} MarvelMenuControllerDirectionOperands;

typedef struct {
    bool smooth;
    bool just_triggered;
} MarvelMenuControllerDirectionFlags;

typedef bool (*MarvelMenuControllerDirectionCall)(
    void *, MarvelInputDirectionObject, int32_t, uint64_t,
    MarvelMenuControllerDirectionFlags, MarvelMenuJustDirection *);

typedef enum {
    MARVEL_MENU_CONTROLLER_DIRECTION_UNAVAILABLE,
    MARVEL_MENU_CONTROLLER_DIRECTION_INCOMPLETE,
    MARVEL_MENU_CONTROLLER_DIRECTION_COMPLETE
} MarvelMenuControllerDirectionResult;

/* Only the final call of an admitted ordinary BaseController.GetDirection
 * visit for the actual MenuMove receiver. The real owner already captured
 * the direction, source controller operands and typed IsSmooth at the
 * correct original sites, without extra reads. It retains the direction
 * and original binding through call. This does not specify the source
 * operand read order. Its third caller argument is not forwarded to
 * this dispatch; the underlying JustTriggered argument is always true.
 *
 * The successful provider fills both components, including genuine zero.
 * A failed call can follow repeat effects; no output is published and the
 * attempted input decision must not be retried or synthesized. No kind,
 * handle, timing, provider or alternate action defaults are installed. */
static inline MarvelMenuControllerDirectionResult
marvel_menu_controller_call_direction(
    void *ctx, MarvelMenuControllerDirectionCall call,
    const MarvelMenuControllerDirectionOperands *operands,
    MarvelMenuJustDirection *out)
{
    if (!call || !operands || !operands->direction.value || !out)
        return MARVEL_MENU_CONTROLLER_DIRECTION_UNAVAILABLE;

    const MarvelMenuControllerDirectionFlags flags={operands->is_smooth, true};
    MarvelMenuJustDirection result;
    if (!call(ctx, operands->direction, operands->kind, operands->handle,
              flags, &result))
        return MARVEL_MENU_CONTROLLER_DIRECTION_INCOMPLETE;

    *out=result;
    return MARVEL_MENU_CONTROLLER_DIRECTION_COMPLETE;
}

#endif
