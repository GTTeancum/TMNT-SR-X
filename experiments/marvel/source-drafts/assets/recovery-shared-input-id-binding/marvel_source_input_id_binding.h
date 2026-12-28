#ifndef MARVEL_SOURCE_INPUT_ID_BINDING_H
#define MARVEL_SOURCE_INPUT_ID_BINDING_H
#include "marvel_source_input_action_lookup.h"

/* Exact source literal names used by #9673/#11832/#11836/#9158, not authored
 * controls or string-processing guesses. These distinguish actual virtual
 * RaisePropertyChanged source visits; they do not synthesize event delivery. */
typedef enum MarvelSourceInputIdProperty {
    MARVEL_SOURCE_INPUT_PROPERTY_ID,
    MARVEL_SOURCE_INPUT_PROPERTY_IS_EMPTY,
    MARVEL_SOURCE_INPUT_PROPERTY_SET
} MarvelSourceInputIdProperty;
typedef enum MarvelSourceInputRaiseBody {
    MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING=1 /* #9158 */
} MarvelSourceInputRaiseBody;
typedef enum MarvelSourceInputSetIdBody {
    MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE=1 /* #11836 */
} MarvelSourceInputSetIdBody;

/* Same retained scalar ID, Action, Set, actual names, list and manager as
 * the previous lookup/scalar/lifecycle modules. Callbacks supply actual
 * current values and perform exact source reads/writes, no new allocation,
 * ID registration, platform/Steam work or fake input. */
typedef struct MarvelSourceInputIdBindingOps {
    const MarvelSourceInputActionLookupOps *lookup;
    bool (*write_id_name)(void *,const MarvelSourceScalarId *,const MarvelSourceInputSetName *);
    bool (*resolve_raise_body)(void *,const MarvelSourceScalarId *,MarvelSourceInputIdProperty,MarvelSourceInputRaiseBody *);
    bool (*get_empty_id_string)(void *,const MarvelSourceInputSetName **); /* actual source literal "" */
    bool (*resolve_set_id_body)(void *,const MarvelSourceScalarId *,MarvelSourceInputSetIdBody *);
    bool (*get_action_manager_singleton)(void *,const MarvelSourceInputActionManager **);
    bool (*cast_to_input_action_id)(void *,const MarvelSourceScalarId *);
    bool (*write_id_action)(void *,const MarvelSourceScalarId *,const MarvelSourceScalarAction *);
    bool (*write_id_set)(void *,const MarvelSourceScalarId *,const MarvelSourceInputActionSet *);
} MarvelSourceInputIdBindingOps;

/* Direct receiver/method must already be genuine. True means actual source
 * completion; false means unavailable/failed provider, not a successful
 * null binding. Earlier completed original writes remain committed. */
bool marvel_source_scalar_id_set_set(const MarvelSourceInputIdBindingOps *,const MarvelSourceScalarId *,const MarvelSourceInputActionSet *);
bool marvel_source_scalar_id_base_set_id(const MarvelSourceInputIdBindingOps *,const MarvelSourceScalarId *,const MarvelSourceInputSetName *);
bool marvel_source_scalar_id_virtual_set_id(const MarvelSourceInputIdBindingOps *,const MarvelSourceScalarId *,const MarvelSourceInputSetName *);
#endif
