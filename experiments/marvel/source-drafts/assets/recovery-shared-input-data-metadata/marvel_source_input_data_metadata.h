#ifndef MARVEL_SOURCE_INPUT_DATA_METADATA_H
#define MARVEL_SOURCE_INPUT_DATA_METADATA_H
#include "marvel_source_input_button_mapping.h"
#include "marvel_source_input_action_manager_ctor.h"

/* Actual retained InputData logical editor fields; source Source enum
 * ordinals align with button0/axis1/key2/mouse3, but this is metadata only. */
typedef enum MarvelSourceInputDataEditorField {
    MARVEL_SOURCE_INPUT_DATA_BUTTON=0,
    MARVEL_SOURCE_INPUT_DATA_AXIS=1,
    MARVEL_SOURCE_INPUT_DATA_KEY=2,
    MARVEL_SOURCE_INPUT_DATA_MOUSE=3
} MarvelSourceInputDataEditorField;
typedef struct MarvelSourceInputDataMetadataOps {
    const MarvelSourceInputButtonMappingOps *mapping;
    const MarvelSourceInputActionManagerCtorOps *manager;
    bool (*get_editor_mode)(void *,const MarvelSourceDirectionContextManager *,bool *);
    bool (*write_source)(void *,const MarvelSourceDirectionInputData *,int32_t);
    bool (*write_input_id)(void *,const MarvelSourceDirectionInputData *,int32_t);
    bool (*read_editor_field)(void *,const MarvelSourceDirectionInputData *,MarvelSourceInputDataEditorField,int32_t *);
    bool (*write_editor_field)(void *,const MarvelSourceDirectionInputData *,MarvelSourceInputDataEditorField,int32_t);
} MarvelSourceInputDataMetadataOps;

/* Exact original logical field methods #11927/#11929/#11957 and
 * #11947/#11949/#11951/#11953/#11964/#11965; no physical device,
 * live input, editor setting mutation or action dispatch. */
bool marvel_source_input_data_set_input_id(const MarvelSourceInputDataMetadataOps *,const MarvelSourceDirectionInputData *,int32_t);
bool marvel_source_input_data_set_source(const MarvelSourceInputDataMetadataOps *,const MarvelSourceDirectionInputData *,int32_t);
bool marvel_source_input_data_apply_source_to_editor(const MarvelSourceInputDataMetadataOps *,const MarvelSourceDirectionInputData *);
bool marvel_source_input_data_set_editor_field(const MarvelSourceInputDataMetadataOps *,const MarvelSourceDirectionInputData *,MarvelSourceInputDataEditorField,int32_t);
bool marvel_source_input_data_apply_keyboard(const MarvelSourceInputDataMetadataOps *,const MarvelSourceDirectionInputData *);
bool marvel_source_input_data_apply_mouse(const MarvelSourceInputDataMetadataOps *,const MarvelSourceDirectionInputData *);
#endif
