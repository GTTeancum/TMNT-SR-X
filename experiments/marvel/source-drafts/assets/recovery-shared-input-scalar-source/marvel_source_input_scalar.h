#ifndef MARVEL_SOURCE_INPUT_SCALAR_H
#define MARVEL_SOURCE_INPUT_SCALAR_H
#include <stdbool.h>
#include <stdint.h>

/* These opaque identities are the existing original source objects. This
 * module does not allocate an ID, resolve an authored action or own a timer. */
typedef struct MarvelSourceScalarController MarvelSourceScalarController;
typedef struct MarvelSourceScalarId MarvelSourceScalarId;
typedef struct MarvelSourceScalarAction MarvelSourceScalarAction;
typedef struct MarvelSourceScalarRepeatMap MarvelSourceScalarRepeatMap;

typedef struct MarvelSourceScalarNullableFloat {
    bool has_value;
    float value; /* ignored when has_value is false, source nullable default */
} MarvelSourceScalarNullableFloat;

typedef enum MarvelSourceScalarIdBody {
    MARVEL_SOURCE_SCALAR_ID_BASE = 1,
    MARVEL_SOURCE_SCALAR_ID_STANDARD = 2
} MarvelSourceScalarIdBody;
enum { MARVEL_SOURCE_SCALAR_CUSTOM_PLATFORM = 13 };

/* Every successful callback must supply data from precisely the actual
 * receiver and key. A genuine zero/null/false is a completed source value;
 * false status means unavailable owner or failed operation. Map references
 * are actual ID's retained Dictionary<ParisInputType, Nullable<Single>>.
 * Virtual dispatch callbacks identify known actual method bodies; never
 * replace an unsupported virtual call with a base assumption. */
typedef struct MarvelSourceInputScalarOps {
    void *ctx;
    bool (*get_controller_type)(void *, const MarvelSourceScalarController *, int32_t *);
    bool (*resolve_id_value_body)(void *, const MarvelSourceScalarId *, MarvelSourceScalarIdBody *);
    bool (*resolve_id_just_body)(void *, const MarvelSourceScalarId *, MarvelSourceScalarIdBody *);
    bool (*read_id_action)(void *, const MarvelSourceScalarId *, const MarvelSourceScalarAction **);
    bool (*read_repeat_map)(void *, const MarvelSourceScalarId *, MarvelSourceScalarRepeatMap **);
    bool (*repeat_contains)(void *, MarvelSourceScalarRepeatMap *, int32_t, bool *);
    bool (*repeat_get)(void *, MarvelSourceScalarRepeatMap *, int32_t, MarvelSourceScalarNullableFloat *);
    bool (*repeat_set)(void *, MarvelSourceScalarRepeatMap *, int32_t, MarvelSourceScalarNullableFloat);
    bool (*action_is_held_class)(void *, const MarvelSourceScalarAction *, bool *);
    /* Actual HeldInputAction cast and exact field getter: a wrong type is
     * operational failure, not a default delay or source false. */
    bool (*get_held_initial_delay)(void *, const MarvelSourceScalarAction *, float *);
    bool (*get_held_repeat_delay)(void *, const MarvelSourceScalarAction *, float *);
    /* Complete actual virtual InputAction method providers, including source
     * subclasses. Neither is a Controller/ID held-query shortcut. */
    bool (*action_is_just_triggered)(void *, const MarvelSourceScalarAction *, int32_t, bool *);
    bool (*action_get_value)(void *, const MarvelSourceScalarAction *, int32_t, bool, bool, float *);
    bool (*get_was_just_reset)(void *, const MarvelSourceScalarAction *, bool *);
    bool (*read_id_current_pressed)(void *, const MarvelSourceScalarId *, bool *);
    bool (*read_id_previous_pressed)(void *, const MarvelSourceScalarId *, bool *);
} MarvelSourceInputScalarOps;

/* Direct body APIs presume exact actual source receiver/method qualified.
 * Success writes source result; failure leaves result unchanged. Original
 * source writes completed before a later failure remain completed (no rollback
 * or inferred state). These methods create no input and bind no actual root. */
bool marvel_source_scalar_id_base_is_just_triggered(const MarvelSourceInputScalarOps *, const MarvelSourceScalarId *, int32_t, bool *);
bool marvel_source_scalar_id_standard_is_just_triggered(const MarvelSourceInputScalarOps *, const MarvelSourceScalarId *, int32_t, bool *);
bool marvel_source_scalar_id_virtual_is_just_triggered(const MarvelSourceInputScalarOps *, const MarvelSourceScalarId *, int32_t, bool *);
bool marvel_source_scalar_id_base_get_value(const MarvelSourceInputScalarOps *, const MarvelSourceScalarId *, int32_t, bool, bool, float *);
bool marvel_source_scalar_id_virtual_get_value(const MarvelSourceInputScalarOps *, const MarvelSourceScalarId *, int32_t, bool, bool, float *);
bool marvel_source_scalar_controller_get_value(const MarvelSourceInputScalarOps *, const MarvelSourceScalarController *, const MarvelSourceScalarId *, bool, bool, float *);
#endif
