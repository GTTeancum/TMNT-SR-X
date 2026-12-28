#ifndef MARVEL_SOURCE_INPUT_RELEASE_H
#define MARVEL_SOURCE_INPUT_RELEASE_H

#include <stdbool.h>
#include <stdint.h>

/* Opaque actual source identity handles. The owner, not this helper, supplies
 * the correct live controller, InputActionID and currently resolved action. */
typedef struct MarvelSourceReleaseController MarvelSourceReleaseController;
typedef struct MarvelSourceReleaseActionId MarvelSourceReleaseActionId;
typedef struct MarvelSourceReleaseAction MarvelSourceReleaseAction;

typedef enum MarvelSourceReleaseIdBody {
    MARVEL_SOURCE_RELEASE_ID_BASE = 1,        /* MethodDef 11840 */
    MARVEL_SOURCE_RELEASE_ID_INPUT_ACTION = 2 /* MethodDef 11593 */
} MarvelSourceReleaseIdBody;

typedef enum MarvelSourceReleaseActionBody {
    MARVEL_SOURCE_RELEASE_ACTION_BASE = 1     /* MethodDef 11789 */
} MarvelSourceReleaseActionBody;

/* Original ParisInputType Int32 constants used by these methods. */
enum {
    MARVEL_SOURCE_RELEASE_NETWORK = 8,
    MARVEL_SOURCE_RELEASE_DEBUG = 9,
    MARVEL_SOURCE_RELEASE_CUSTOM_PLATFORM = 13
};

/* Callback return: true = actual source read/dispatch completed, even for a
 * source false or NULL reference. false = unavailable/invalid owner or failed
 * access (never interpreted as a source false or release). Every source
 * getter here is on exactly the identity it receives. Resolve body callbacks
 * qualify actual virtual dispatch, not source getters or synthetic input. */
typedef struct MarvelSourceInputReleaseOps {
    void *ctx;
    bool (*get_controller_type)(void *, const MarvelSourceReleaseController *, int32_t *);
    bool (*resolve_id_body)(void *, const MarvelSourceReleaseActionId *, MarvelSourceReleaseIdBody *);
    bool (*read_id_action_ref)(void *, const MarvelSourceReleaseActionId *, const MarvelSourceReleaseAction **);
    bool (*resolve_action_body)(void *, const MarvelSourceReleaseAction *, MarvelSourceReleaseActionBody *);
    bool (*get_was_just_reset)(void *, const MarvelSourceReleaseAction *, bool *);
    /* Actual InputAction.IsTriggered(type, comboIndex) virtual call. Includes
     * the source specialization, priority/reset and input-manager semantics;
     * cannot be replaced by Controller/ID held query or unqualified pad state. */
    bool (*action_is_triggered)(void *, const MarvelSourceReleaseAction *, int32_t, int32_t, bool *);
    bool (*read_id_current_pressed)(void *, const MarvelSourceReleaseActionId *, bool *);
} MarvelSourceInputReleaseOps;

/* All return true only if the actual source method completed. On failure,
 * *released remains unchanged. A genuine source false is a successful return
 * with *released == false. Null receiver/unsupported virtual body is a failed
 * call, distinct from the original null resolved _action behavior. No input
 * ownership/selection is acquired, no source objects or input are created. */
bool marvel_source_input_action_is_released(const MarvelSourceInputReleaseOps *, const MarvelSourceReleaseAction *, int32_t, bool *);
bool marvel_source_input_action_id_base_is_released(const MarvelSourceInputReleaseOps *, const MarvelSourceReleaseActionId *, int32_t, bool *);
bool marvel_source_input_action_id_is_released(const MarvelSourceInputReleaseOps *, const MarvelSourceReleaseActionId *, int32_t, bool *);
bool marvel_source_controller_is_released(const MarvelSourceInputReleaseOps *, const MarvelSourceReleaseController *, const MarvelSourceReleaseActionId *, bool *);

#endif
