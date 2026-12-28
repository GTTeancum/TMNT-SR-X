#ifndef MARVEL_SOURCE_ACTIONSET_GENERIC_MEMBERSHIP_H
#define MARVEL_SOURCE_ACTIONSET_GENERIC_MEMBERSHIP_H
#include "marvel_source_input_wrapper_generic_composition.h"
/* Original distinct closed scalar/direction wrapper and element source
 * representations; no new actual list, object or registry. */
typedef struct MarvelSourceActionSetGenericMembershipOps {
    const MarvelSourceActionSetMembershipOps *membership;
    const MarvelSourceInputWrapperGenericCompositionOps *wrappers;
    bool (*qualify_scalar_value)(void *,const MarvelSourceScalarAction *,const MarvelSourceObservableCollectionType *,const MarvelSourceObservableValue **);
    bool (*qualify_direction_value)(void *,const MarvelSourceDirectionAction *,const MarvelSourceObservableCollectionType *,const MarvelSourceObservableValue **);
} MarvelSourceActionSetGenericMembershipOps;
bool marvel_source_input_set_add_action_generic(const MarvelSourceActionSetGenericMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceScalarAction *);
bool marvel_source_input_set_remove_action_generic(const MarvelSourceActionSetGenericMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceScalarAction *);
bool marvel_source_input_set_add_direction_generic(const MarvelSourceActionSetGenericMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceDirectionAction *);
bool marvel_source_input_set_remove_direction_generic(const MarvelSourceActionSetGenericMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceDirectionAction *);
#endif
