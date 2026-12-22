#ifndef MARVEL_STATUS_TICK_VISITS_H
#define MARVEL_STATUS_TICK_VISITS_H

#include <stdbool.h>
#include <stdint.h>

typedef enum {
    MARVEL_STATUS_TICK_UNAVAILABLE,
    MARVEL_STATUS_TICK_INCOMPLETE,
    MARVEL_STATUS_TICK_COMPLETE
} MarvelStatusTickResult;

typedef struct {
    void *ctx;
    bool (*read_count)(void *, uint64_t list, int32_t *);
    /* Acquire a real invocation hold for the current indexed row. A
     * successfully acquired hold must supply a nonzero row handle, which
     * is distinct from its membership or index. A failed acquisition
     * transfers no hold for this caller to release. */
    bool (*hold_row_at)(void *, uint64_t list, int32_t index, uint64_t *row);
    bool (*tick_actual_row)(void *, uint64_t row, float dt);
    /* Pure lifetime operation, never another status callback. */
    void (*drop_row_hold)(void *, uint64_t row);
} MarvelStatusTickVisitOps;

/* Only the original reverse positional visits during an already admitted
 * Character status Tick. The caller keeps the actual list and owner live
 * throughout; each held row survives inline detachment. A changed count
 * only gates that position, never reinitializes the cursor. INCOMPLETE
 * may follow callbacks and must not restart this visit. Not for Clear. */
static inline MarvelStatusTickResult marvel_status_tick_visits(
    const MarvelStatusTickVisitOps *ops, uint64_t list, float dt)
{
    int32_t cursor;
    if (!ops || !list || !ops->read_count ||
        !ops->read_count(ops->ctx, list, &cursor) || cursor < 0)
        return MARVEL_STATUS_TICK_UNAVAILABLE;
    while (cursor > 0) {
        int32_t live_count;
        --cursor;
        if (!ops->read_count(ops->ctx, list, &live_count) || live_count < 0)
            return MARVEL_STATUS_TICK_INCOMPLETE;
        if (cursor >= live_count)
            continue;
        uint64_t row = 0;
        if (!ops->hold_row_at || !ops->tick_actual_row || !ops->drop_row_hold ||
            !ops->hold_row_at(ops->ctx, list, cursor, &row) || !row)
            return MARVEL_STATUS_TICK_INCOMPLETE;
        const bool ok = ops->tick_actual_row(ops->ctx, row, dt);
        ops->drop_row_hold(ops->ctx, row);
        if (!ok)
            return MARVEL_STATUS_TICK_INCOMPLETE;
    }
    return MARVEL_STATUS_TICK_COMPLETE;
}

#endif
