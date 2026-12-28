#ifndef MARVEL_SOURCE_INPUT_ID_PROVIDER_METADATA_H
#define MARVEL_SOURCE_INPUT_ID_PROVIDER_METADATA_H
#include "marvel_source_menu_controller_named_id_composition.h"
typedef struct MarvelSourceInputIdValueList MarvelSourceInputIdValueList;
typedef struct MarvelSourceInputIdProvider MarvelSourceInputIdProvider;
typedef struct MarvelSourceGenericCollectionId MarvelSourceGenericCollectionId;
typedef struct MarvelSourceInputIdRuntimeType MarvelSourceInputIdRuntimeType;
typedef struct MarvelSourceInputIdProviderMetadataOps {
    const MarvelSourceInputIdBindingOps *binding;
    const MarvelSourceInputDirectionOps *direction;
    const MarvelSourceInputActionIdCtorOps *ctor;
    const MarvelSourceScalarLogicalHandleUpdateOps *logical_update;
    bool (*read_set)(void *,const MarvelSourceScalarId *,const MarvelSourceInputActionSet **);
    bool (*construct_values)(void *,MarvelSourceInputIdValueList **);
    bool (*add_value)(void *,MarvelSourceInputIdValueList *,const MarvelSourceInputSetName *);
    bool (*reserve_scalar_id)(void *,const MarvelSourceScalarId **);
    bool (*is_input_action_id)(void *,const MarvelSourceGenericCollectionId *,bool *);
    bool (*cast_input_action_id)(void *,const MarvelSourceGenericCollectionId *,const MarvelSourceScalarId **);
    bool (*get_input_action_id_type)(void *,const MarvelSourceInputIdRuntimeType **);
    bool (*is_assignable_from)(void *,const MarvelSourceInputIdRuntimeType *,const MarvelSourceInputIdRuntimeType *,bool *);
    bool (*object_ctor_provider)(void *,const MarvelSourceInputIdProvider *);
} MarvelSourceInputIdProviderMetadataOps;
bool marvel_source_scalar_id_get_action(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceScalarId *,const MarvelSourceScalarAction **);
bool marvel_source_scalar_id_get_valid(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceScalarId *,bool *);
bool marvel_source_scalar_id_get_set(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceScalarId *,const MarvelSourceInputActionSet **);
bool marvel_source_direction_id_get_action(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceDirectionId *,const MarvelSourceDirectionAction **);
bool marvel_source_direction_id_get_valid(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceDirectionId *,bool *);
bool marvel_source_scalar_id_get_values(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceScalarId *,MarvelSourceInputIdValueList **);
bool marvel_source_input_id_provider_create(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceInputIdProvider *,const MarvelSourceGenericCollectionId *,const MarvelSourceInputSetName *,const MarvelSourceScalarId **);
bool marvel_source_input_id_provider_get_values(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceInputIdProvider *,const MarvelSourceGenericCollectionId *,MarvelSourceInputIdValueList **);
bool marvel_source_input_id_provider_is_type_supported(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceInputIdProvider *,const MarvelSourceInputIdRuntimeType *,bool *);
bool marvel_source_input_id_provider_ctor(const MarvelSourceInputIdProviderMetadataOps *,const MarvelSourceInputIdProvider *);
#endif
