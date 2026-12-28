#ifndef MARVEL_SOURCE_INPUT_MANAGER_REGISTRATION_H
#define MARVEL_SOURCE_INPUT_MANAGER_REGISTRATION_H
#include "marvel_source_input_action_lookup.h"

/* Actual original List<InputActionSet>.Find invoked with original source
 * #11879 predicate; provider must call synchronously on actual candidates,
 * preserve first-match/order/failure, no enumeration or registry substitute. */
typedef bool (*MarvelSourceInputSetFindPredicate)(void *,const MarvelSourceInputActionSet *,bool *);
typedef struct MarvelSourceInputManagerRegistrationOps {
    const MarvelSourceInputActionLookupOps *lookup;
    bool (*find_set)(void *,const MarvelSourceInputActionSetList *,MarvelSourceInputSetFindPredicate,void *,const MarvelSourceInputActionSet **);
    bool (*remove_set)(void *,const MarvelSourceInputActionSetList *,const MarvelSourceInputActionSet *,bool *);
    bool (*add_set)(void *,const MarvelSourceInputActionSetList *,const MarvelSourceInputActionSet *);
} MarvelSourceInputManagerRegistrationOps;

/* Actual original registry mutation method only. No global/root publication,
 * new set, action/id creation or guessed name comparison. Source earlier
 * writes remain if later original field operation fails. */
bool marvel_source_input_manager_add_action_set(const MarvelSourceInputManagerRegistrationOps *,const MarvelSourceInputActionManager *,const MarvelSourceInputActionSet *);
#endif
