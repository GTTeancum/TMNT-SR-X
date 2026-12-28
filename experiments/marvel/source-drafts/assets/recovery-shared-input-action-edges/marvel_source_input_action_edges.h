#ifndef MARVEL_SOURCE_INPUT_ACTION_EDGES_H
#define MARVEL_SOURCE_INPUT_ACTION_EDGES_H
#include "marvel_source_controller_actionset_lifecycle.h"
#include "marvel_source_input_direction.h"

typedef struct MarvelSourceRecordedInputData MarvelSourceRecordedInputData;
typedef enum MarvelSourceActionEdgeMode {
    MARVEL_SOURCE_ACTION_JUST_TRIGGERED,
    MARVEL_SOURCE_ACTION_JUST_RELEASED
} MarvelSourceActionEdgeMode;
typedef enum MarvelSourceActionEdgeBody {
    MARVEL_SOURCE_ACTION_EDGE_BASE=1,     /* #11788 or #11790 */
    MARVEL_SOURCE_ACTION_EDGE_RECORDABLE=2 /* #11664, just-triggered only */
} MarvelSourceActionEdgeBody;
typedef enum MarvelSourceActionModifier {
    MARVEL_SOURCE_ACTION_CTRL, MARVEL_SOURCE_ACTION_ALT, MARVEL_SOURCE_ACTION_SHIFT
} MarvelSourceActionModifier;
/* Actual ParisInputType and InputSource metadata values. */
enum {
    MARVEL_SOURCE_ACTION_KEYBOARD=6,
    MARVEL_SOURCE_ACTION_NETWORK=8,
    MARVEL_SOURCE_ACTION_DEBUG=9,
    MARVEL_SOURCE_ACTION_INPUT_BUTTON=0,
    MARVEL_SOURCE_ACTION_INPUT_AXIS=1,
    MARVEL_SOURCE_ACTION_INPUT_KEY=2,
    MARVEL_SOURCE_ACTION_INPUT_MOUSE=3
};

/* Actual source owner only. Existing scalar/manager/trigger provider and
 * shared direction InputData List<T> enumeration callbacks are reused. The
 * scalar action GetInputs callback is distinct typed dispatch to actual
 * #11776 (custom/alternate/default), not fabricated input data. All actual
 * manager query callbacks refer to already-qualified source methods; this
 * module performs no physical input scan, device access or input synthesis. */
typedef struct MarvelSourceInputActionEdgeOps {
    const MarvelSourceControllerActionSetOps *owner;
    const MarvelSourceInputDirectionOps *input_collections;
    bool (*resolve_action_edge_body)(void *,const MarvelSourceScalarAction *,MarvelSourceActionEdgeMode,MarvelSourceActionEdgeBody *);
    bool (*read_prioritized_action)(void *,const MarvelSourceScalarAction *,const MarvelSourceScalarAction **);
    bool (*get_inputs)(void *,const MarvelSourceScalarAction *,int32_t,const MarvelSourceDirectionInputs **);
    bool (*get_input_source)(void *,const MarvelSourceDirectionInputData *,int32_t *);
    bool (*get_input_id)(void *,const MarvelSourceDirectionInputData *,int32_t *);
    bool (*get_input_deadzone)(void *,const MarvelSourceDirectionInputData *,float *);
    bool (*get_preswapped_input_id)(void *,const MarvelSourceDirectionInputData *,int32_t,int32_t *);
    bool (*get_combo_group)(void *,const MarvelSourceDirectionInputData *,int32_t *);
    bool (*manager_axis)(void *,const MarvelSourceInputManager *,int32_t,int32_t,float,bool,bool,bool,float *);
    bool (*manager_button_edge)(void *,const MarvelSourceInputManager *,int32_t,int32_t,MarvelSourceActionEdgeMode,bool *);
    bool (*manager_modifier_pressed)(void *,const MarvelSourceInputManager *,MarvelSourceActionModifier,bool *);
    bool (*manager_key_edge)(void *,const MarvelSourceInputManager *,int32_t,bool,MarvelSourceActionEdgeMode,bool *);
    bool (*manager_mouse_edge)(void *,const MarvelSourceInputManager *,int32_t,MarvelSourceActionEdgeMode,bool *);
    bool (*get_use_recorded_data)(void *,const MarvelSourceScalarAction *,bool *);
    bool (*get_recorded_data)(void *,const MarvelSourceScalarAction *,const MarvelSourceRecordedInputData **);
    bool (*get_recorded_just_triggered)(void *,const MarvelSourceRecordedInputData *,bool *);
    bool (*resolve_id_just_released_body)(void *,const MarvelSourceScalarId *,MarvelSourceScalarIdBody *);
} MarvelSourceInputActionEdgeOps;

/* True operational status writes exact source result, even false; failure
 * leaves output unchanged. Direct body entry requires actual source method
 * and receiver qualification, no unsupported virtual fallback. */
bool marvel_source_action_base_edge(const MarvelSourceInputActionEdgeOps *,const MarvelSourceScalarAction *,int32_t,MarvelSourceActionEdgeMode,bool *);
bool marvel_source_action_virtual_edge(const MarvelSourceInputActionEdgeOps *,const MarvelSourceScalarAction *,int32_t,MarvelSourceActionEdgeMode,bool *);
bool marvel_source_action_recordable_just_triggered(const MarvelSourceInputActionEdgeOps *,const MarvelSourceScalarAction *,int32_t,bool *);
bool marvel_source_scalar_id_base_is_just_released(const MarvelSourceInputActionEdgeOps *,const MarvelSourceScalarId *,int32_t,bool *);
bool marvel_source_scalar_id_standard_is_just_released(const MarvelSourceInputActionEdgeOps *,const MarvelSourceScalarId *,int32_t,bool *);
bool marvel_source_scalar_id_virtual_is_just_released(const MarvelSourceInputActionEdgeOps *,const MarvelSourceScalarId *,int32_t,bool *);
bool marvel_source_scalar_controller_is_just_released(const MarvelSourceInputActionEdgeOps *,const MarvelSourceScalarController *,const MarvelSourceScalarId *,bool *);
#endif
