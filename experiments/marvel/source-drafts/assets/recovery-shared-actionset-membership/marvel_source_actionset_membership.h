#ifndef MARVEL_SOURCE_ACTIONSET_MEMBERSHIP_H
#define MARVEL_SOURCE_ACTIONSET_MEMBERSHIP_H
#include "marvel_source_direction_actionset_binding.h"

typedef enum MarvelSourceActionSetMembershipProperty {
    MARVEL_SOURCE_ACTION_SET_ACTIONS,         /* actual literal "Actions" */
    MARVEL_SOURCE_ACTION_SET_DIRECTION_ACTIONS /* "DirectionActions" */
} MarvelSourceActionSetMembershipProperty;

/* Actual current action/set collection/typed member references. Event
 * callbacks must represent actual original delegate construction and
 * subscription to set.ActionSet_PropertyChanged #11914 and actual
 * notifyPropertyChanged #11915 on same set, not synthetic delivery. */
typedef struct MarvelSourceActionSetMembershipOps {
    const MarvelSourceInputActionLookupOps *lookup;
    const MarvelSourceDirectionActionSetBindingOps *direction_set;
    bool (*add_action)(void *,const MarvelSourceInputActionCollection *,const MarvelSourceScalarAction *);
    bool (*remove_action)(void *,const MarvelSourceInputActionCollection *,const MarvelSourceScalarAction *,bool *);
    bool (*add_direction)(void *,const MarvelSourceInputDirectionCollection *,const MarvelSourceDirectionAction *);
    bool (*remove_direction)(void *,const MarvelSourceInputDirectionCollection *,const MarvelSourceDirectionAction *,bool *);
    bool (*subscribe_action)(void *,const MarvelSourceScalarAction *,const MarvelSourceInputActionSet *);
    bool (*subscribe_direction)(void *,const MarvelSourceDirectionAction *,const MarvelSourceInputActionSet *);
    bool (*notify_set_property)(void *,const MarvelSourceInputActionSet *,MarvelSourceActionSetMembershipProperty);
} MarvelSourceActionSetMembershipOps;

bool marvel_source_input_set_has_action(const MarvelSourceActionSetMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *,bool *);
bool marvel_source_input_set_has_direction_action(const MarvelSourceActionSetMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *,bool *);
bool marvel_source_input_set_add_action(const MarvelSourceActionSetMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceScalarAction *);
bool marvel_source_input_set_remove_action(const MarvelSourceActionSetMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceScalarAction *);
bool marvel_source_input_set_add_direction_action(const MarvelSourceActionSetMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceDirectionAction *);
bool marvel_source_input_set_remove_direction_action(const MarvelSourceActionSetMembershipOps *,const MarvelSourceInputActionSet *,const MarvelSourceDirectionAction *);
#endif
