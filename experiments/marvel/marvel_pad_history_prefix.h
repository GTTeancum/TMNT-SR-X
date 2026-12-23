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

typedef struct MarvelPadHistoryActivePair {
    unsigned slot; /* original InputManager slot, not physical controller ID */
    MarvelPadHistoryValue old_value, current_value;
} MarvelPadHistoryActivePair;

/* One original prefix, not a second visit. Only the actual enabled active
 * continuation publishes the two captured value copies that really went
 * into the Old and Current stores; all other results leave out untouched.
 * For this opt-in path the owner retains both immutable captured values
 * independently through publication and the caller's original use, not one
 * reused mutable temporary. Output is disjoint from all original cells,
 * ops and provider storage. These are store operands, not a new read or
 * proof of later cell contents, prior connected pad identity, accepted
 * physical chronology, remaining Tick effects or an effective press. */
MarvelPadHistoryResult marvel_pad_history_prefix_observe_active(
    const MarvelPadHistoryOps *,unsigned slot,MarvelPadHistoryActivePair *out);

#endif
