#ifndef MARVEL_SOURCE_INPUT_REPEAT_LIFECYCLE_H
#define MARVEL_SOURCE_INPUT_REPEAT_LIFECYCLE_H

/* Use the SAME typed source IDs/actions, nullable dictionary, ownership and
 * callback context as shared InputActionID scalar value/edge methods. */
#include "marvel_source_input_scalar.h"

typedef enum MarvelSourceScalarActionTickBody {
    MARVEL_SOURCE_SCALAR_ACTION_TICK_BASE = 1 /* #11784 */
} MarvelSourceScalarActionTickBody;
enum { MARVEL_SOURCE_SCALAR_NETWORK = 8 };

/* Additional original reached lifecycle providers. No second map, timer,
 * state, clock, action or controller is owned by this adapter. All callbacks
 * use scalar->ctx and exactly the same actual identity returned by scalar
 * getters. False status is failure, not source false/zero/no-op. */
typedef struct MarvelSourceInputRepeatLifecycleOps {
    const MarvelSourceInputScalarOps *scalar;
    bool (*repeat_clear)(void *, MarvelSourceScalarRepeatMap *);
    bool (*resolve_action_tick_body)(void *, const MarvelSourceScalarAction *, MarvelSourceScalarActionTickBody *);
    bool (*set_was_just_reset)(void *, const MarvelSourceScalarAction *, bool);
    bool (*resolve_id_trigger_body)(void *, const MarvelSourceScalarId *, MarvelSourceScalarIdBody *);
    /* Actual virtual InputAction.IsTriggered(type, comboIndex), including
     * priority/reset/recorded specialization; must not use controller hit. */
    bool (*action_is_triggered)(void *, const MarvelSourceScalarAction *, int32_t, int32_t, bool *);
} MarvelSourceInputRepeatLifecycleOps;

/* Direct base body APIs presume exact source owner/method qualification. The
 * known #11590 derived Tick tail is not implemented or silently substituted.
 * Return true for completed actual source method (including legitimate
 * no-op); false for unavailable/failed operation. Trigger result remains
 * unchanged on failure; any earlier completed source writes remain intact. */
bool marvel_source_scalar_action_tick_base(const MarvelSourceInputRepeatLifecycleOps *, const MarvelSourceScalarAction *, float);
bool marvel_source_scalar_id_base_is_triggered(const MarvelSourceInputRepeatLifecycleOps *, const MarvelSourceScalarId *, int32_t, bool *);
bool marvel_source_scalar_id_standard_is_triggered(const MarvelSourceInputRepeatLifecycleOps *, const MarvelSourceScalarId *, int32_t, bool *);
bool marvel_source_scalar_id_virtual_is_triggered(const MarvelSourceInputRepeatLifecycleOps *, const MarvelSourceScalarId *, int32_t, bool *);
bool marvel_source_scalar_id_base_reset(const MarvelSourceInputRepeatLifecycleOps *, const MarvelSourceScalarId *);
bool marvel_source_scalar_id_base_tick(const MarvelSourceInputRepeatLifecycleOps *, const MarvelSourceScalarId *, int32_t, uint64_t, float);
#endif
