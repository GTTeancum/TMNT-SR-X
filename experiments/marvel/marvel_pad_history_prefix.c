#include "marvel_pad_history_prefix.h"

MarvelPadHistoryResult marvel_pad_history_prefix(const MarvelPadHistoryOps *ops, unsigned slot)
{
    if (!ops || !ops->capture_old_cell || !ops->copy_current_value ||
        !ops->store_value_copy || !ops->read_game_active)
        return MARVEL_PAD_HISTORY_UNAVAILABLE;

    MarvelPadHistoryCell cell;
    MarvelPadHistoryValue sample;
    if (!ops->capture_old_cell(ops->ctx,slot,&cell) || !cell.value ||
        !ops->copy_current_value(ops->ctx,slot,&sample) || !sample.value)
        return MARVEL_PAD_HISTORY_UNAVAILABLE;
    if (!ops->store_value_copy(ops->ctx,cell,sample))
        return MARVEL_PAD_HISTORY_INCOMPLETE;

    bool active;
    if (!ops->read_game_active(ops->ctx,&active))
        return MARVEL_PAD_HISTORY_INCOMPLETE;
    if (!active)
        return MARVEL_PAD_HISTORY_INACTIVE_CONTINUATION;

    /* Capture the actual current destination before the single sample.
       The old cell is not a substitute for this current destination. */
    if (!ops->capture_current_cell || !ops->capture_circular_sample ||
        !ops->capture_current_cell(ops->ctx,slot,&cell) || !cell.value ||
        !ops->capture_circular_sample(ops->ctx,slot,&sample) || !sample.value ||
        !ops->store_value_copy(ops->ctx,cell,sample))
        return MARVEL_PAD_HISTORY_INCOMPLETE;

    bool disabled;
    if (!ops->read_controller_disabled || !ops->read_controller_disabled(ops->ctx,slot,&disabled))
        return MARVEL_PAD_HISTORY_INCOMPLETE;
    if (!disabled)
        return MARVEL_PAD_HISTORY_ACTIVE_CONTINUATION;

    /* Original zeroing obtains the current destination again after the
       disable check; do not clear the earlier captured cell. */
    if (!ops->clear_current_cell || !ops->capture_current_cell(ops->ctx,slot,&cell) || !cell.value ||
        !ops->clear_current_cell(ops->ctx,cell))
        return MARVEL_PAD_HISTORY_INCOMPLETE;
    return MARVEL_PAD_HISTORY_DISABLED_CONTINUATION;
}
