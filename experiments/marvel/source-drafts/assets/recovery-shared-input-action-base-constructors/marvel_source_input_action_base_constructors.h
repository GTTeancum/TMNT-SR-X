#ifndef MARVEL_SOURCE_INPUT_ACTION_BASE_CONSTRUCTORS_H
#define MARVEL_SOURCE_INPUT_ACTION_BASE_CONSTRUCTORS_H
#include "marvel_source_action_input_bindings.h"

typedef struct MarvelSourceBaseInputAction MarvelSourceBaseInputAction;
typedef struct MarvelSourceInputActionLocId MarvelSourceInputActionLocId;
typedef struct MarvelSourceActionObservableInputCollection MarvelSourceActionObservableInputCollection;
typedef struct MarvelSourceInputCollectionChangedDelegate MarvelSourceInputCollectionChangedDelegate;

/* Actual common BaseInputAction reserved source receiver and original
 * LocID child provider. Share across actual scalar/direction classes. */
typedef struct MarvelSourceBaseInputActionCtorOps {
    const MarvelSourceControllerActionSetOps *owner;
    bool (*construct_loc_id)(void *,const MarvelSourceInputActionLocId **);
    bool (*write_name_loc_id)(void *,const MarvelSourceBaseInputAction *,const MarvelSourceInputActionLocId *);
    bool (*object_ctor)(void *,const MarvelSourceBaseInputAction *);
    bool (*notify_inputs_property)(void *,const MarvelSourceBaseInputAction *);
} MarvelSourceBaseInputActionCtorOps;

/* Actual original arrays/lists/default wrapper/observable collection and
 * delegate constructors. No fake list, physical input or subscription
 * simulation; callbacks must supply actual original owner identities. */
typedef struct MarvelSourceInputActionCtorOps {
    const MarvelSourceActionInputBindingsOps *bindings;
    const MarvelSourceBaseInputActionCtorOps *base;
    bool (*qualify_scalar_base)(void *,const MarvelSourceScalarAction *,const MarvelSourceBaseInputAction **);
    bool (*construct_custom_array)(void *,int32_t,const MarvelSourceActionCustomInputArray **);
    bool (*write_custom_array)(void *,const MarvelSourceScalarAction *,const MarvelSourceActionCustomInputArray *);
    bool (*construct_input_list)(void *,const MarvelSourceDirectionInputs **);
    bool (*store_custom_at)(void *,const MarvelSourceActionCustomInputArray *,int32_t,const MarvelSourceDirectionInputs *);
    bool (*construct_default_inputs)(void *,const MarvelSourceActionDefaultInputCollection **);
    bool (*write_default_inputs)(void *,const MarvelSourceScalarAction *,const MarvelSourceActionDefaultInputCollection *);
    bool (*get_default_collection)(void *,const MarvelSourceActionDefaultInputCollection *,const MarvelSourceActionObservableInputCollection **);
    /* Exact original NotifyCollectionChangedEventHandler target #11761. */
    bool (*construct_collection_changed_delegate)(void *,const MarvelSourceScalarAction *,const MarvelSourceInputCollectionChangedDelegate **);
    bool (*subscribe_collection_changed)(void *,const MarvelSourceActionObservableInputCollection *,const MarvelSourceInputCollectionChangedDelegate *);
} MarvelSourceInputActionCtorOps;

bool marvel_source_base_input_action_ctor(const MarvelSourceBaseInputActionCtorOps *,const MarvelSourceBaseInputAction *);
bool marvel_source_input_action_base_ctor(const MarvelSourceInputActionCtorOps *,const MarvelSourceScalarAction *);
bool marvel_source_input_action_on_collection_changed(const MarvelSourceInputActionCtorOps *,const MarvelSourceScalarAction *);
#endif
