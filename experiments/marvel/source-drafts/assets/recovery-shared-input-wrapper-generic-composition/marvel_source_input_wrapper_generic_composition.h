#ifndef MARVEL_SOURCE_INPUT_WRAPPER_GENERIC_COMPOSITION_H
#define MARVEL_SOURCE_INPUT_WRAPPER_GENERIC_COMPOSITION_H
#include "marvel_source_actionset_constructors.h"
#include "marvel_source_json_observable_collection.h"
/* Genuine closed types from original TypeSpecs1092/1097/1103. The
 * qualification callbacks expose the SAME actual reserved/retained
 * wrapper and observable view, not another wrapper or copied list. */
typedef struct MarvelSourceInputWrapperGenericCompositionOps {
    const MarvelSourceInputActionCtorOps *action;
    const MarvelSourceActionSetCtorOps *set;
    const MarvelSourceJsonObservableCollectionOps *input_data;
    const MarvelSourceJsonObservableCollectionOps *scalar_actions;
    const MarvelSourceJsonObservableCollectionOps *direction_actions;
    bool (*reserve_input_data)(void *,const MarvelSourceActionDefaultInputCollection **);
    bool (*qualify_input_data)(void *,const MarvelSourceActionDefaultInputCollection *,const MarvelSourceObservableCollectionType *,const MarvelSourceObservableCollection **);
    bool (*qualify_input_view)(void *,const MarvelSourceObservableView *,const MarvelSourceObservableCollectionType *,const MarvelSourceActionObservableInputCollection **);
    bool (*reserve_scalar_actions)(void *,const MarvelSourceInputActionCollection **);
    bool (*qualify_scalar_actions)(void *,const MarvelSourceInputActionCollection *,const MarvelSourceObservableCollectionType *,const MarvelSourceObservableCollection **);
    bool (*qualify_scalar_view)(void *,const MarvelSourceObservableView *,const MarvelSourceObservableCollectionType *,const MarvelSourceActionSetScalarObservable **);
    bool (*reserve_direction_actions)(void *,const MarvelSourceInputDirectionCollection **);
    bool (*qualify_direction_actions)(void *,const MarvelSourceInputDirectionCollection *,const MarvelSourceObservableCollectionType *,const MarvelSourceObservableCollection **);
    bool (*qualify_direction_view)(void *,const MarvelSourceObservableView *,const MarvelSourceObservableCollectionType *,const MarvelSourceActionSetDirectionObservable **);
} MarvelSourceInputWrapperGenericCompositionOps;
/* Actual shared #11760 outer ctor with concrete generic #17396 and
 * #17399 bodies for DefaultInputs. Source-only qualifiers required. */
bool marvel_source_input_action_ctor_generic(const MarvelSourceInputWrapperGenericCompositionOps *,const MarvelSourceScalarAction *);
/* Actual #11880/#11881 outer ctor with distinct scalar and direction
 * closed generics, same shared implementation. */
bool marvel_source_input_action_set_ctor_generic(const MarvelSourceInputWrapperGenericCompositionOps *,const MarvelSourceInputActionSet *);
bool marvel_source_input_action_set_ctor_name_generic(const MarvelSourceInputWrapperGenericCompositionOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *);
#endif
