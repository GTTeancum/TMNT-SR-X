#ifndef MARVEL_SOURCE_BASE_INPUT_ACTION_METADATA_H
#define MARVEL_SOURCE_BASE_INPUT_ACTION_METADATA_H
#include "marvel_source_input_action_base_constructors.h"
typedef struct MarvelSourceInputActionChangedHandler MarvelSourceInputActionChangedHandler;
typedef struct MarvelSourceInputActionChangedArgs MarvelSourceInputActionChangedArgs;
typedef enum MarvelSourceBaseInputProperty {
    MARVEL_SOURCE_BASE_INPUT_NAME, /* "Name" */
    MARVEL_SOURCE_BASE_INPUT_ACTION_TYPE, /* "ActionType" */
    MARVEL_SOURCE_BASE_INPUT_ALTERNATE_GLYPH_NAME /* "AlternateActionGlyphName" */
} MarvelSourceBaseInputProperty;
typedef struct MarvelSourceBaseInputActionMetadataOps {
    const MarvelSourceBaseInputActionCtorOps *base;
    bool (*read_name)(void *,const MarvelSourceBaseInputAction *,const MarvelSourceInputSetName **);
    bool (*write_name)(void *,const MarvelSourceBaseInputAction *,const MarvelSourceInputSetName *);
    bool (*read_name_loc_id)(void *,const MarvelSourceBaseInputAction *,const MarvelSourceInputActionLocId **);
    /* Actual String.Concat("input",name), including actual null argument. */
    bool (*concat_input_name)(void *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName **);
    bool (*virtual_set_loc_id)(void *,const MarvelSourceInputActionLocId *,const MarvelSourceInputSetName *);
    bool (*read_type)(void *,const MarvelSourceBaseInputAction *,int32_t *);
    bool (*write_type)(void *,const MarvelSourceBaseInputAction *,int32_t);
    bool (*read_alternate)(void *,const MarvelSourceBaseInputAction *,const MarvelSourceInputSetName **);
    bool (*write_alternate)(void *,const MarvelSourceBaseInputAction *,const MarvelSourceInputSetName *);
    bool (*read_property_changed)(void *,const MarvelSourceBaseInputAction *,const MarvelSourceInputActionChangedHandler **);
    bool (*get_property_literal)(void *,MarvelSourceBaseInputProperty,const MarvelSourceInputSetName **);
    bool (*construct_args)(void *,const MarvelSourceInputSetName *,const MarvelSourceInputActionChangedArgs **);
    bool (*invoke)(void *,const MarvelSourceInputActionChangedHandler *,const MarvelSourceBaseInputAction *,const MarvelSourceInputActionChangedArgs *);
} MarvelSourceBaseInputActionMetadataOps;
bool marvel_source_base_input_action_notify(const MarvelSourceBaseInputActionMetadataOps *,const MarvelSourceBaseInputAction *,const MarvelSourceInputSetName *);
bool marvel_source_base_input_action_get_name(const MarvelSourceBaseInputActionMetadataOps *,const MarvelSourceBaseInputAction *,const MarvelSourceInputSetName **);
bool marvel_source_base_input_action_set_name(const MarvelSourceBaseInputActionMetadataOps *,const MarvelSourceBaseInputAction *,const MarvelSourceInputSetName *);
bool marvel_source_base_input_action_get_name_loc_id(const MarvelSourceBaseInputActionMetadataOps *,const MarvelSourceBaseInputAction *,const MarvelSourceInputActionLocId **);
bool marvel_source_base_input_action_get_type(const MarvelSourceBaseInputActionMetadataOps *,const MarvelSourceBaseInputAction *,int32_t *);
bool marvel_source_base_input_action_set_type(const MarvelSourceBaseInputActionMetadataOps *,const MarvelSourceBaseInputAction *,int32_t);
bool marvel_source_base_input_action_get_alternate(const MarvelSourceBaseInputActionMetadataOps *,const MarvelSourceBaseInputAction *,const MarvelSourceInputSetName **);
bool marvel_source_base_input_action_set_alternate(const MarvelSourceBaseInputActionMetadataOps *,const MarvelSourceBaseInputAction *,const MarvelSourceInputSetName *);
#endif
