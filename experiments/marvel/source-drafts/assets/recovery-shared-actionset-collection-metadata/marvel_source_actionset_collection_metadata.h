#ifndef MARVEL_SOURCE_ACTIONSET_COLLECTION_METADATA_H
#define MARVEL_SOURCE_ACTIONSET_COLLECTION_METADATA_H
#include "marvel_source_actionset_constructors.h"
#include "marvel_source_base_input_action_metadata.h"
typedef struct MarvelSourceActionSetScalarList MarvelSourceActionSetScalarList;
typedef struct MarvelSourceActionSetDirectionList MarvelSourceActionSetDirectionList;
typedef struct MarvelSourceActionSetChangedHandler MarvelSourceActionSetChangedHandler;
typedef struct MarvelSourceActionSetCollectionMetadataOps {
    const MarvelSourceActionSetCtorOps *set;
    bool (*get_actions_list)(void *,const MarvelSourceInputActionCollection *,const MarvelSourceActionSetScalarList **);
    bool (*get_directions_list)(void *,const MarvelSourceInputDirectionCollection *,const MarvelSourceActionSetDirectionList **);
    bool (*get_property_name)(void *,const MarvelSourceInputActionChangedArgs *,const MarvelSourceInputSetName **);
    bool (*read_changed_handler)(void *,const MarvelSourceInputActionSet *,const MarvelSourceActionSetChangedHandler **);
    bool (*construct_changed_args)(void *,const MarvelSourceInputSetName *,const MarvelSourceInputActionChangedArgs **);
    bool (*invoke_changed_handler)(void *,const MarvelSourceActionSetChangedHandler *,const MarvelSourceInputActionSet *,const MarvelSourceInputActionChangedArgs *);
} MarvelSourceActionSetCollectionMetadataOps;
bool marvel_source_action_set_get_editor_actions(const MarvelSourceActionSetCollectionMetadataOps *,const MarvelSourceInputActionSet *,const MarvelSourceActionSetScalarObservable **);
bool marvel_source_action_set_get_json_actions(const MarvelSourceActionSetCollectionMetadataOps *,const MarvelSourceInputActionSet *,const MarvelSourceActionSetScalarList **);
bool marvel_source_action_set_get_editor_directions(const MarvelSourceActionSetCollectionMetadataOps *,const MarvelSourceInputActionSet *,const MarvelSourceActionSetDirectionObservable **);
bool marvel_source_action_set_get_json_directions(const MarvelSourceActionSetCollectionMetadataOps *,const MarvelSourceInputActionSet *,const MarvelSourceActionSetDirectionList **);
bool marvel_source_action_set_notify_property(const MarvelSourceActionSetCollectionMetadataOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName *);
bool marvel_source_action_set_forward_property_changed(const MarvelSourceActionSetCollectionMetadataOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputActionChangedArgs *);
#endif
