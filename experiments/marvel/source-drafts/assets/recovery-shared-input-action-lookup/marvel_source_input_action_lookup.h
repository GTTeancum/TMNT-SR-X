#ifndef MARVEL_SOURCE_INPUT_ACTION_LOOKUP_H
#define MARVEL_SOURCE_INPUT_ACTION_LOOKUP_H
#include "marvel_source_controller_actionset_lifecycle.h"
#include "marvel_source_input_direction.h"

/* The prior scalar, direction and actionset identity types are shared. The
 * previous SetName opaque type represents any actual source String or null,
 * including an Action/DirectionAction Name, InputActionID.ID and Set.Name. */
typedef struct MarvelSourceInputDirectionCollection MarvelSourceInputDirectionCollection;
typedef struct MarvelSourceInputDirectionEnumerator MarvelSourceInputDirectionEnumerator;

typedef struct MarvelSourceInputActionLookupOps {
    const MarvelSourceControllerActionSetOps *actionset;
    bool (*read_id_name)(void *,const MarvelSourceScalarId *,const MarvelSourceInputSetName **);
    bool (*get_scalar_name)(void *,const MarvelSourceScalarAction *,const MarvelSourceInputSetName **);
    bool (*get_direction_name)(void *,const MarvelSourceDirectionAction *,const MarvelSourceInputSetName **);
    bool (*get_set_name)(void *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName **);
    /* Actual System.String.Compare(left,right,ignoreCase), including current
     * culture/null semantics; actual String.op_Equality separately. No guessed
     * ASCII folding, ordinal substitute, or synthetic authored names. */
    bool (*compare_name)(void *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName *,bool,int32_t *);
    bool (*string_equals)(void *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName *,bool *);
    bool (*get_directions)(void *,const MarvelSourceInputActionSet *,const MarvelSourceInputDirectionCollection **);
    bool (*begin_directions)(void *,const MarvelSourceInputDirectionCollection *,MarvelSourceInputDirectionEnumerator **);
    bool (*move_next_direction)(void *,MarvelSourceInputDirectionEnumerator *,bool *);
    bool (*current_direction)(void *,MarvelSourceInputDirectionEnumerator *,const MarvelSourceDirectionAction **);
    bool (*dispose_directions)(void *,MarvelSourceInputDirectionEnumerator *);
    bool (*get_scalar_count)(void *,const MarvelSourceInputActionCollection *,int32_t *);
    bool (*get_scalar_item)(void *,const MarvelSourceInputActionCollection *,int32_t,const MarvelSourceScalarAction **);
    bool (*get_direction_item)(void *,const MarvelSourceInputDirectionCollection *,int32_t,const MarvelSourceDirectionAction **);
} MarvelSourceInputActionLookupOps;

/* Actual owner/receiver required. Success writes actual result, including null
 * for genuine not found or original rejected index; operational failure leaves
 * result unchanged. No source name, order, action, object or value fabricated. */
bool marvel_source_input_set_get_action_by_name(const MarvelSourceInputActionLookupOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *,const MarvelSourceScalarAction **);
bool marvel_source_input_set_get_direction_by_name(const MarvelSourceInputActionLookupOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *,const MarvelSourceDirectionAction **);
bool marvel_source_input_set_get_action_by_index(const MarvelSourceInputActionLookupOps *,const MarvelSourceInputActionSet *,int32_t,const MarvelSourceScalarAction **);
bool marvel_source_input_set_get_direction_by_index(const MarvelSourceInputActionLookupOps *,const MarvelSourceInputActionSet *,int32_t,const MarvelSourceDirectionAction **);
bool marvel_source_input_manager_get_action_by_name(const MarvelSourceInputActionLookupOps *,const MarvelSourceInputActionManager *,const MarvelSourceInputSetName *,const MarvelSourceScalarAction **);
bool marvel_source_input_manager_get_action_by_id(const MarvelSourceInputActionLookupOps *,const MarvelSourceInputActionManager *,const MarvelSourceScalarId *,const MarvelSourceScalarAction **);
bool marvel_source_input_manager_get_direction_by_name(const MarvelSourceInputActionLookupOps *,const MarvelSourceInputActionManager *,const MarvelSourceInputSetName *,const MarvelSourceDirectionAction **);
bool marvel_source_input_manager_get_set_by_action(const MarvelSourceInputActionLookupOps *,const MarvelSourceInputActionManager *,const MarvelSourceScalarAction *,const MarvelSourceInputActionSet **);
bool marvel_source_input_manager_get_set_by_name(const MarvelSourceInputActionLookupOps *,const MarvelSourceInputActionManager *,const MarvelSourceInputSetName *,const MarvelSourceInputActionSet **);
#endif
