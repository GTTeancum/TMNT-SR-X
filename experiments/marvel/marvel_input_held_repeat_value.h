#ifndef MARVEL_INPUT_HELD_REPEAT_VALUE_H
#define MARVEL_INPUT_HELD_REPEAT_VALUE_H

#include "marvel_gameplay_controller_refs.h"

typedef struct {
    bool armed;
    float remaining;
} MarvelHeldRepeatTimer;

typedef enum {
    MARVEL_HELD_REPEAT_VALUE_HELD,
    MARVEL_HELD_REPEAT_VALUE_JUST
} MarvelHeldRepeatValueQuery;

typedef struct {
    void *ctx;
    /* Observe the actual nullable timer for this wrapper/controller-kind
     * visit. The provider performs the original due-test reads. */
    bool (*read_actual_timer)(void *, MarvelGameplayActionRef, int32_t, MarvelHeldRepeatTimer *);
    /* Original due-arm continuation: add one authored RepeatDelay to
     * the real timer remainder. Preserve that operation's actual
     * receiver, reads and store, not a prior C snapshot or clamped time. */
    bool (*advance_actual_due_once)(void *, MarvelGameplayActionRef, int32_t);
    /* Real wrapper IsJustTriggered visit. It may arm InitialDelay.
     * Return true for a completed query whether or not there was an edge;
     * the wrapper result is not the later underlying GetValue result. */
    bool (*visit_actual_wrapper_just)(void *, MarvelGameplayActionRef, int32_t, uint64_t);
    /* No default value or reset filtering here. Dispatch the indicated
     * original underlying value operation after the preceding effect. */
    bool (*read_actual_underlying_value)(void *, MarvelGameplayActionRef,
                                         int32_t, uint64_t, MarvelHeldRepeatValueQuery, float *);
} MarvelInputHeldRepeatValueOps;

/* Ordinary HeldInputAction wrapper GetValue(true), with the actual
 * typed wrapper, controller kind and handle (zero handle may be real).
 * Keep the wrapper alive and use its real timer owner, never panel-,
 * frame- or pad-index-local repeat state. A successful callback fills
 * its output. False leaves out untouched but can follow a timer write
 * or wrapper query; no replay or fallback. No Tick/Reset, scheduler,
 * raw sampling, guessed remap, priority or grouped binding algorithm. */
bool marvel_input_held_repeat_read_just_value(const MarvelInputHeldRepeatValueOps *,
    MarvelGameplayActionRef, int32_t original_kind, uint64_t original_handle, float *out);

#endif
