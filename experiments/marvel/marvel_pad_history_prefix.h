#ifndef MARVEL_PAD_HISTORY_PREFIX_H
#define MARVEL_PAD_HISTORY_PREFIX_H

#include <stdbool.h>
#include <stdint.h>

typedef struct { uint64_t value; } MarvelPadHistoryCell;
typedef struct { uint64_t value; } MarvelPadHistoryValue;

typedef enum {
    MARVEL_PAD_HISTORY_UNAVAILABLE,
    MARVEL_PAD_HISTORY_INCOMPLETE,
    MARVEL_PAD_HISTORY_INACTIVE_CONTINUATION,
    MARVEL_PAD_HISTORY_ACTIVE_CONTINUATION,
    MARVEL_PAD_HISTORY_DISABLED_CONTINUATION
} MarvelPadHistoryResult;

typedef struct {
    void *ctx;
    bool (*capture_old_cell)(void *, unsigned slot, MarvelPadHistoryCell *);
    /* Borrow an actual complete by-value copy, not the live current
     * storage. A copied default/disconnected state is still a real value. */
    bool (*copy_current_value)(void *, unsigned slot, MarvelPadHistoryValue *);
    bool (*store_value_copy)(void *, MarvelPadHistoryCell, MarvelPadHistoryValue);
    bool (*read_game_active)(void *, bool *);
    bool (*capture_current_cell)(void *, unsigned slot, MarvelPadHistoryCell *);
    /* Original single Circular-mode sample at this phase. No second
     * acquisition, stock button remapping, or actor selection here. */
    bool (*capture_circular_sample)(void *, unsigned slot, MarvelPadHistoryValue *);
    bool (*read_controller_disabled)(void *, unsigned slot, bool *);
    bool (*clear_current_cell)(void *, MarvelPadHistoryCell);
} MarvelPadHistoryOps;

/* Exact proven prefix on an admitted ordinary InputManagerBase slot
 * visit. Caller retains cells and copied values through actual uses.
 * Game-inactive, active and disabled results identify different reached
 * continuations; they are not proof of the remaining input/rumble tick.
 * In particular, INACTIVE_CONTINUATION has written Old already and does
 * not say what the remaining inactive path writes. UNAVAILABLE precedes
 * the attempted Old store, but may follow capture or copy observations.
 * No retry or fallback after INCOMPLETE. No physical/provider binding. */
MarvelPadHistoryResult marvel_pad_history_prefix(const MarvelPadHistoryOps *, unsigned slot);

#endif
