#ifndef MARVEL_SOURCE_ACTIONSET_GENERIC_ENUMERATOR_H
#define MARVEL_SOURCE_ACTIONSET_GENERIC_ENUMERATOR_H
#include "marvel_source_input_wrapper_generic_composition.h"
/* Actual closed direction wrapper, actual generic interface enumerator
 * projected to same typed identity; no re-enumeration or copied list.
 * Rejected projection requires genuine unprojected interface retirement. */
typedef struct MarvelSourceActionSetGenericEnumeratorOps {
    const MarvelSourceInputActionLookupOps *lookup;
    const MarvelSourceInputWrapperGenericCompositionOps *wrappers;
    bool (*project_direction_enumerator)(void *,const MarvelSourceObservableListInterfaceEnumerator *,const MarvelSourceObservableCollectionType *,MarvelSourceInputDirectionEnumerator **);
    bool (*dispose_unprojected)(void *,const MarvelSourceObservableListInterfaceEnumerator *);
} MarvelSourceActionSetGenericEnumeratorOps;
bool marvel_source_input_set_get_direction_name_generic(const MarvelSourceActionSetGenericEnumeratorOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *,const MarvelSourceDirectionAction **);
bool marvel_source_input_set_init_generic_enumerator(const MarvelSourceActionSetGenericEnumeratorOps *,const MarvelSourceInputActionInitOps *,const MarvelSourceInputActionSet *,void *,MarvelSourceDirectionInitVisit);
bool marvel_source_input_manager_init_generic_enumerator(const MarvelSourceActionSetGenericEnumeratorOps *,const MarvelSourceInputActionInitOps *,const MarvelSourceInputActionManager *,void *,MarvelSourceDirectionInitVisit);
#endif
