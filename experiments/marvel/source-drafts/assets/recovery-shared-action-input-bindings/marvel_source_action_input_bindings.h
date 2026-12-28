#ifndef MARVEL_SOURCE_ACTION_INPUT_BINDINGS_H
#define MARVEL_SOURCE_ACTION_INPUT_BINDINGS_H
#include "marvel_source_controller_actionset_lifecycle.h"
#include "marvel_source_input_direction.h"

/* Actual retained InputAction._customInputs array and DefaultInputs
 * collection wrapper, not new lists or physical input sources. */
typedef struct MarvelSourceActionCustomInputArray MarvelSourceActionCustomInputArray;
typedef struct MarvelSourceActionDefaultInputCollection MarvelSourceActionDefaultInputCollection;

typedef struct MarvelSourceActionInputBindingsOps {
    const MarvelSourceControllerActionSetOps *owner;
    /* Actual virtual manager GetButtonType already owned externally. No
     * device or platform lookup is implemented by this module. */
    bool (*get_button_type)(void *,const MarvelSourceInputManager *,int32_t,int32_t *);
    bool (*read_custom_array)(void *,const MarvelSourceScalarAction *,const MarvelSourceActionCustomInputArray **);
    bool (*get_custom_at)(void *,const MarvelSourceActionCustomInputArray *,int32_t,const MarvelSourceDirectionInputs **);
    bool (*list_count)(void *,const MarvelSourceDirectionInputs *,int32_t *);
    bool (*read_alternate)(void *,const MarvelSourceScalarAction *,const MarvelSourceDirectionInputs **);
    bool (*get_default_inputs)(void *,const MarvelSourceScalarAction *,const MarvelSourceActionDefaultInputCollection **);
    bool (*get_default_list)(void *,const MarvelSourceActionDefaultInputCollection *,const MarvelSourceDirectionInputs **);
    bool (*list_clear)(void *,const MarvelSourceDirectionInputs *);
} MarvelSourceActionInputBindingsOps;

/* True means source returned exact value, including a null final list;
 * false means unavailable/failed source operation, output unchanged.
 * All callbacks share preceding actual scalar context and source identity. */
bool marvel_source_action_get_custom_inputs(const MarvelSourceActionInputBindingsOps *,const MarvelSourceScalarAction *,int32_t,const MarvelSourceDirectionInputs **);
bool marvel_source_action_get_inputs_type(const MarvelSourceActionInputBindingsOps *,const MarvelSourceScalarAction *,int32_t,const MarvelSourceDirectionInputs **);
bool marvel_source_action_get_inputs_controller(const MarvelSourceActionInputBindingsOps *,const MarvelSourceScalarAction *,const MarvelSourceScalarController *,const MarvelSourceDirectionInputs **);
bool marvel_source_action_clear_custom_inputs(const MarvelSourceActionInputBindingsOps *,const MarvelSourceScalarAction *,int32_t);
#endif
