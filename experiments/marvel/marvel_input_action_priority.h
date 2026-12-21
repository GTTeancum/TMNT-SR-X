#ifndef MARVEL_INPUT_ACTION_PRIORITY_H
#define MARVEL_INPUT_ACTION_PRIORITY_H

#include "marvel_input_action_catalog.h"

typedef enum {
    MARVEL_INPUT_PRIORITY_HELD,
    MARVEL_INPUT_PRIORITY_JUST_PRESSED,
    MARVEL_INPUT_PRIORITY_JUST_RELEASED
} MarvelInputPriorityQuery;

typedef enum {
    MARVEL_INPUT_PRIORITY_UNAVAILABLE,
    MARVEL_INPUT_PRIORITY_CONTINUE,
    MARVEL_INPUT_PRIORITY_SUPPRESSED
} MarvelInputPriorityResult;

typedef struct {
    void *ctx;
    /* Read the current action's actual priority reference. Successful zero
     * is a known null, not an unavailable or unverified reference. */
    bool (*read_current_priority)(void *, MarvelInputActionObject, MarvelInputActionObject *);
    /* Dispatch the matching original virtual query on the second
     * captured action. Keep that reference and the actual invocation
     * arguments (including query flags) alive through the call.
     * True fills the observed result. */
    bool (*query_priority)(void *, MarvelInputActionObject, MarvelInputPriorityQuery,
                           int32_t input_kind, bool *);
} MarvelInputPriorityOps;

/* Only the original priority substep of the named base action queries,
 * after caller's actual reset/input-kind gates and before binding-list
 * evaluation. Does not select a Player, poll, work around overrides, or
 * perform that current action's binding evaluation. Unavailability after
 * a delegated virtual call is not permission to replay or fall back. */
MarvelInputPriorityResult marvel_input_action_priority(const MarvelInputPriorityOps *,
    MarvelInputActionObject action, MarvelInputPriorityQuery, int32_t input_kind);

#endif
