#ifndef MARVEL_SOURCE_ACTIONSET_GENERIC_INDEX_H
#define MARVEL_SOURCE_ACTIONSET_GENERIC_INDEX_H
#include "marvel_source_input_wrapper_generic_composition.h"
typedef struct MarvelSourceActionSetGenericIndexOps {
    const MarvelSourceInputActionLookupOps *lookup;
    const MarvelSourceInputWrapperGenericCompositionOps *wrappers;
    bool (*project_scalar)(void *,const MarvelSourceObservableValue *,const MarvelSourceObservableCollectionType *,const MarvelSourceScalarAction **);
    bool (*project_direction)(void *,const MarvelSourceObservableValue *,const MarvelSourceObservableCollectionType *,const MarvelSourceDirectionAction **);
} MarvelSourceActionSetGenericIndexOps;
bool marvel_source_input_set_get_action_index_generic(const MarvelSourceActionSetGenericIndexOps *,const MarvelSourceInputActionSet *,int32_t,const MarvelSourceScalarAction **);
bool marvel_source_input_set_get_direction_index_generic(const MarvelSourceActionSetGenericIndexOps *,const MarvelSourceInputActionSet *,int32_t,const MarvelSourceDirectionAction **);
#endif
