#ifndef MARVEL_SOURCE_CONTROLLER_BASE_METADATA_H
#define MARVEL_SOURCE_CONTROLLER_BASE_METADATA_H
#include "marvel_source_controller_actionset_lifecycle.h"
typedef struct MarvelSourceControllerBaseMetadataOps {
    const MarvelSourceControllerActionSetOps *owner;
    bool (*get_menu_literal)(void *,const MarvelSourceInputSetName **);
    bool (*write_active_set_field)(void *,const MarvelSourceScalarController *,const MarvelSourceInputSetName *);
    bool (*object_ctor)(void *,const MarvelSourceScalarController *);
    /* Actual direct _inputType field for base #19872, not virtual provider. */
    bool (*read_input_type_field)(void *,const MarvelSourceScalarController *,int32_t *);
} MarvelSourceControllerBaseMetadataOps;
bool marvel_source_controller_base_ctor(const MarvelSourceControllerBaseMetadataOps *,const MarvelSourceScalarController *);
bool marvel_source_controller_get_active_set(const MarvelSourceControllerBaseMetadataOps *,const MarvelSourceScalarController *,const MarvelSourceInputSetName **);
bool marvel_source_controller_set_active_set(const MarvelSourceControllerBaseMetadataOps *,const MarvelSourceScalarController *,const MarvelSourceInputSetName *);
bool marvel_source_controller_base_get_type(const MarvelSourceControllerBaseMetadataOps *,const MarvelSourceScalarController *,int32_t *);
bool marvel_source_controller_base_get_button_type(const MarvelSourceControllerBaseMetadataOps *,const MarvelSourceScalarController *,int32_t *);
#endif
