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


typedef struct {
    void *ctx;
    /* Original underlying Held observation, not a raw button or edge. */
    bool (*read_actual_held)(void *, MarvelGameplayActionRef, int32_t, uint64_t, bool *);
    /* Subtract exactly the original visit's dt from the real armed
     * remainder for this wrapper/kind; no extra clamp or fixed step. */
    bool (*decrement_actual_remainder_once)(void *, MarvelGameplayActionRef, int32_t, float);
    /* Genuine nullable absence for this key only, not time zero and
     * not the InputAction or other wrapper timers' Reset. */
    bool (*clear_actual_kind_timer_to_null)(void *, MarvelGameplayActionRef, int32_t);
} MarvelInputHeldRepeatArmedTickOps;

/* Only the already-admitted armed continuation of the actual wrapper
 * Tick. The real owner supplies original frame dt, controller kind and
 * handle, retaining the wrapper and whatever real source destination
 * was captured; callbacks preserve that operation's receiver/cell
 * evaluation. No earlier Tick/armed admission, scheduler or fallback.
 * A successfully observed false means released, not unavailable.
 * Failure can follow an actual query or mutation; never replay it. */
bool marvel_input_held_repeat_tick_armed(const MarvelInputHeldRepeatArmedTickOps *,
    MarvelGameplayActionRef, int32_t original_kind, uint64_t original_handle, float original_dt);


typedef struct {
    void *ctx;
    /* Actual underlying just-edge predicate, preserving its real
     * action/reset/priority checks. True means the observation completed. */
    bool (*read_actual_underlying_just_edge)(void *, MarvelGameplayActionRef,
                                           int32_t, uint64_t, bool *);
    /* Real InitialDelay assignment to this nullable wrapper/kind timer.
     * Preserve original receiver/destination and delay reads; never
     * accumulate RepeatDelay or reuse a menu/seat-local timer. */
    bool (*arm_actual_initial_delay)(void *, MarvelGameplayActionRef, int32_t);
} MarvelInputHeldRepeatJustArmOps;

/* Only the actual ordinary Held wrapper IsJustTriggered edge/arm
 * operations on the genuine typed wrapper and kind/handle. A completed
 * false edge succeeds without arming; the return is completion, not
 * the source predicate value. Not the next independent underlying
 * GetValue query, the due path, Tick, Reset or a native input poll.
 * Failure may follow actual provider effects; no replay or fallback. */
bool marvel_input_held_repeat_visit_just_arm(const MarvelInputHeldRepeatJustArmOps *,
    MarvelGameplayActionRef, int32_t original_kind, uint64_t original_handle);

#endif
