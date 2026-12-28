#ifndef MARVEL_SOURCE_ACTIONSET_COMBO_LOOKUP_H
#define MARVEL_SOURCE_ACTIONSET_COMBO_LOOKUP_H
#include "marvel_source_input_action_lookup.h"
#include "marvel_source_input_button_mapping.h"
typedef struct MarvelSourceActionSetComboLookupOps {
    const MarvelSourceInputActionLookupOps *lookup;
    const MarvelSourceInputButtonMappingOps *mapping;
    const MarvelSourceInputSourceBindingOps *source;
    /* Actual List<InputData>.get_Item on caller supplied combo. */
    bool (*get_item)(void *,const MarvelSourceDirectionInputs *,int32_t,const MarvelSourceDirectionInputData **);
} MarvelSourceActionSetComboLookupOps;
/* #11898 metadata only; actual supplied combo and retained source binding
 * lists. Success with null is original not found; failure leaves out alone. */
bool marvel_source_input_set_find_action_by_combo(const MarvelSourceActionSetComboLookupOps *,const MarvelSourceInputActionSet *,int32_t,const MarvelSourceDirectionInputs *,const MarvelSourceScalarAction **);
#endif
