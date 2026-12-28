#ifndef MARVEL_SOURCE_ACTIONSET_SCALAR_ENUMERATOR_H
#define MARVEL_SOURCE_ACTIONSET_SCALAR_ENUMERATOR_H
#include "marvel_source_input_wrapper_generic_composition.h"
typedef struct MarvelSourceActionSetScalarEnumeratorOps {
    const MarvelSourceInputActionLookupOps *lookup;
    const MarvelSourceInputWrapperGenericCompositionOps *wrappers;
    bool (*project_scalar_enumerator)(void *,const MarvelSourceObservableListInterfaceEnumerator *,const MarvelSourceObservableCollectionType *,MarvelSourceInputActionEnumerator **);
    bool (*dispose_unprojected)(void *,const MarvelSourceObservableListInterfaceEnumerator *);
} MarvelSourceActionSetScalarEnumeratorOps;
bool marvel_source_input_set_get_action_name_generic(const MarvelSourceActionSetScalarEnumeratorOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *,const MarvelSourceScalarAction **);
bool marvel_source_input_manager_get_action_name_generic(const MarvelSourceActionSetScalarEnumeratorOps *,const MarvelSourceInputActionManager *,const MarvelSourceInputSetName *,const MarvelSourceScalarAction **);
bool marvel_source_input_manager_get_action_id_generic(const MarvelSourceActionSetScalarEnumeratorOps *,const MarvelSourceInputActionManager *,const MarvelSourceScalarId *,const MarvelSourceScalarAction **);
bool marvel_source_input_manager_get_set_action_generic(const MarvelSourceActionSetScalarEnumeratorOps *,const MarvelSourceInputActionManager *,const MarvelSourceScalarAction *,const MarvelSourceInputActionSet **);
#endif
