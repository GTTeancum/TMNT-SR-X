#ifndef MARVEL_SOURCE_INPUT_DIRECTION_H
#define MARVEL_SOURCE_INPUT_DIRECTION_H
#include <stdbool.h>
#include <stdint.h>

typedef struct MarvelSourceDirectionController MarvelSourceDirectionController;
typedef struct MarvelSourceDirectionId MarvelSourceDirectionId;
typedef struct MarvelSourceDirectionAction MarvelSourceDirectionAction;
typedef struct MarvelSourceDirectionScalarId MarvelSourceDirectionScalarId;
typedef struct MarvelSourceDirectionScalarAction MarvelSourceDirectionScalarAction;
typedef struct MarvelSourceDirectionInputs MarvelSourceDirectionInputs;
typedef struct MarvelSourceDirectionEnumerator MarvelSourceDirectionEnumerator;
typedef struct MarvelSourceDirectionInputData MarvelSourceDirectionInputData;

typedef struct MarvelSourceDirectionVector { float x, y; } MarvelSourceDirectionVector;
typedef enum MarvelSourceDirectionAxis {
    MARVEL_SOURCE_DIRECTION_RIGHT, MARVEL_SOURCE_DIRECTION_LEFT,
    MARVEL_SOURCE_DIRECTION_UP, MARVEL_SOURCE_DIRECTION_DOWN
} MarvelSourceDirectionAxis;
typedef enum MarvelSourceDirectionIdBody {
    MARVEL_SOURCE_DIRECTION_ID_BASE = 1,     /* #11848 */
    MARVEL_SOURCE_DIRECTION_ID_STANDARD = 2  /* #11599 */
} MarvelSourceDirectionIdBody;

/* Exact source enum values, not authored actions/seat/room data. */
enum {
    MARVEL_SOURCE_DIRECTION_CONTROLLER_1 = 0,
    MARVEL_SOURCE_DIRECTION_NETWORK = 8,
    MARVEL_SOURCE_DIRECTION_DEBUG = 9,
    MARVEL_SOURCE_DIRECTION_CUSTOM_PLATFORM = 13,
    MARVEL_SOURCE_DIRECTION_DIGITAL = 0
};

/* Each successful callback must write the actual value for the exact supplied
 * live identity. True+0/false/null are actual source values; false return is
 * an operational failure, never a fabricated neutral direction. Virtual-body
 * resolution qualifies actual original dispatch, not an extra source getter.
 * Underlying scalar GetValue callback includes original repeat timer/virtual
 * specialization semantics and must not be replaced with raw axis values. */
typedef struct MarvelSourceInputDirectionOps {
    void *ctx;
    bool (*get_controller_type)(void *, const MarvelSourceDirectionController *, int32_t *);
    bool (*read_direction_action)(void *, const MarvelSourceDirectionId *, const MarvelSourceDirectionAction **);
    bool (*resolve_id_body)(void *, const MarvelSourceDirectionId *, MarvelSourceDirectionIdBody *);
    bool (*get_axis_id)(void *, const MarvelSourceDirectionAction *, MarvelSourceDirectionAxis, const MarvelSourceDirectionScalarId **);
    bool (*get_scalar_value)(void *, const MarvelSourceDirectionScalarId *, int32_t, bool, bool, float *);
    bool (*get_action_type)(void *, const MarvelSourceDirectionAction *, int32_t *);
    bool (*read_scalar_action)(void *, const MarvelSourceDirectionScalarId *, const MarvelSourceDirectionScalarAction **);
    bool (*get_inputs)(void *, const MarvelSourceDirectionScalarAction *, int32_t, const MarvelSourceDirectionInputs **);
    bool (*begin_inputs)(void *, const MarvelSourceDirectionInputs *, MarvelSourceDirectionEnumerator **);
    bool (*move_next_input)(void *, MarvelSourceDirectionEnumerator *, bool *);
    bool (*get_current_input)(void *, MarvelSourceDirectionEnumerator *, const MarvelSourceDirectionInputData **);
    bool (*get_input_smooth)(void *, const MarvelSourceDirectionInputData *, bool *);
    bool (*dispose_inputs)(void *, MarvelSourceDirectionEnumerator *);
    /* Original LengthSquared() call on this same actual retained previous vector. */
    bool (*get_previous_length_squared)(void *, const MarvelSourceDirectionId *, float *);
    bool (*read_current_direction)(void *, const MarvelSourceDirectionId *, MarvelSourceDirectionVector *);
} MarvelSourceInputDirectionOps;

/* Body APIs presume the actual receiver and method are qualified. Successful
 * calls return true and write the result; failures leave result unchanged.
 * No actual input, owner, actor, context or normalization is synthesized. */
bool marvel_source_direction_action_is_smooth(const MarvelSourceInputDirectionOps *, const MarvelSourceDirectionAction *, int32_t, bool *);
bool marvel_source_direction_action_get(const MarvelSourceInputDirectionOps *, const MarvelSourceDirectionAction *, int32_t, bool, bool, MarvelSourceDirectionVector *);
bool marvel_source_direction_id_base_get(const MarvelSourceInputDirectionOps *, const MarvelSourceDirectionId *, int32_t, bool, bool, MarvelSourceDirectionVector *);
bool marvel_source_direction_id_get(const MarvelSourceInputDirectionOps *, const MarvelSourceDirectionId *, int32_t, bool, bool, MarvelSourceDirectionVector *);
bool marvel_source_controller_get_direction(const MarvelSourceInputDirectionOps *, const MarvelSourceDirectionController *, const MarvelSourceDirectionId *, bool, bool, MarvelSourceDirectionVector *);
#endif
