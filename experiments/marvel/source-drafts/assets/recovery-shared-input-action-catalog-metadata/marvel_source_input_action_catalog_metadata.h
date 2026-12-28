#ifndef MARVEL_SOURCE_INPUT_ACTION_CATALOG_METADATA_H
#define MARVEL_SOURCE_INPUT_ACTION_CATALOG_METADATA_H
#include "marvel_source_input_action_manager_load.h"
typedef struct MarvelSourceInputActionCatalogMetadataOps {
    const MarvelSourceInputActionCatalogLoadOps *load;
    bool (*construct_items)(void *,const MarvelSourceInputActionSetCatalogItems **);
    bool (*write_items)(void *,const MarvelSourceInputActionSetCatalog *,const MarvelSourceInputActionSetCatalogItems *);
    bool (*object_ctor_catalog)(void *,const MarvelSourceInputActionSetCatalog *);
    bool (*write_item_path)(void *,const MarvelSourceInputActionSetCatalogItem *,const MarvelSourceInputSetName *);
    bool (*object_ctor_item)(void *,const MarvelSourceInputActionSetCatalogItem *);
} MarvelSourceInputActionCatalogMetadataOps;
bool marvel_source_input_catalog_get_items(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSetCatalog *,const MarvelSourceInputActionSetCatalogItems **);
bool marvel_source_input_catalog_set_items(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSetCatalog *,const MarvelSourceInputActionSetCatalogItems *);
bool marvel_source_input_catalog_ctor(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSetCatalog *);
bool marvel_source_input_catalog_item_get_path(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSetCatalogItem *,const MarvelSourceInputSetName **);
bool marvel_source_input_catalog_item_set_path(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSetCatalogItem *,const MarvelSourceInputSetName *);
bool marvel_source_input_catalog_item_ctor(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSetCatalogItem *);
bool marvel_source_input_catalog_item_ctor_path(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSetCatalogItem *,const MarvelSourceInputSetName *);
bool marvel_source_input_action_manager_get_action_sets(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionManager *,const MarvelSourceInputActionSetList **);
bool marvel_source_input_action_set_get_name(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputSetName **);
bool marvel_source_input_action_set_get_actions(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputActionCollection **);
bool marvel_source_input_action_set_get_directions(const MarvelSourceInputActionCatalogMetadataOps *,const MarvelSourceInputActionSet *,const MarvelSourceInputDirectionCollection **);
#endif
