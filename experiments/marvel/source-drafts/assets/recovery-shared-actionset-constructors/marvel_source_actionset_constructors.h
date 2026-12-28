#ifndef MARVEL_SOURCE_ACTIONSET_CONSTRUCTORS_H
#define MARVEL_SOURCE_ACTIONSET_CONSTRUCTORS_H
#include "marvel_source_actionset_membership.h"
#include "marvel_source_input_action_base_constructors.h"

typedef struct MarvelSourceActionSetScalarObservable MarvelSourceActionSetScalarObservable;
typedef struct MarvelSourceActionSetDirectionObservable MarvelSourceActionSetDirectionObservable;

/* Actual reserved InputActionSet and its genuine distinct wrapper/observable
 * collections. Original delegates target same set method #11913; providers
 * must construct actual delegates (two source occurrences), no fake events. */
typedef struct MarvelSourceActionSetCtorOps {
    const MarvelSourceActionSetMembershipOps *membership;
    bool (*construct_actions)(void *,const MarvelSourceInputActionCollection **);
    bool (*write_actions)(void *,const MarvelSourceInputActionSet *,const MarvelSourceInputActionCollection *);
    bool (*construct_directions)(void *,const MarvelSourceInputDirectionCollection **);
    bool (*write_directions)(void *,const MarvelSourceInputActionSet *,const MarvelSourceInputDirectionCollection *);
    bool (*object_ctor)(void *,const MarvelSourceInputActionSet *);
    bool (*get_actions_observable)(void *,const MarvelSourceInputActionCollection *,const MarvelSourceActionSetScalarObservable **);
    bool (*get_directions_observable)(void *,const MarvelSourceInputDirectionCollection *,const MarvelSourceActionSetDirectionObservable **);
    bool (*construct_set_collection_handler)(void *,const MarvelSourceInputActionSet *,const MarvelSourceInputCollectionChangedDelegate **);
    bool (*subscribe_actions)(void *,const MarvelSourceActionSetScalarObservable *,const MarvelSourceInputCollectionChangedDelegate *);
    bool (*subscribe_directions)(void *,const MarvelSourceActionSetDirectionObservable *,const MarvelSourceInputCollectionChangedDelegate *);
    bool (*write_name)(void *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *);
} MarvelSourceActionSetCtorOps;

/* Exact #11880/#11881 ctor and #11883 literal Name setter, plus original
 * #11913 collection changed handler; no real subscription/input here. */
bool marvel_source_input_action_set_ctor(const MarvelSourceActionSetCtorOps *,const MarvelSourceInputActionSet *);
bool marvel_source_input_action_set_ctor_name(const MarvelSourceActionSetCtorOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *);
bool marvel_source_input_action_set_set_name(const MarvelSourceActionSetCtorOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *);
bool marvel_source_input_action_set_collection_changed(const MarvelSourceActionSetCtorOps *,const MarvelSourceInputActionSet *);
#endif
