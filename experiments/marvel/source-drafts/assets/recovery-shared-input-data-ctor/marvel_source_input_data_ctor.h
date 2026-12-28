#ifndef MARVEL_SOURCE_INPUT_DATA_CTOR_H
#define MARVEL_SOURCE_INPUT_DATA_CTOR_H
#include "marvel_source_input_data_metadata.h"

/* Exact original retained metadata fields, not a physical controller type
 * or a request to apply any device default. */
typedef enum MarvelSourceInputDataDefaultBinding {
    MARVEL_SOURCE_INPUT_DATA_DEFAULT_LEFT_BUTTON,
    MARVEL_SOURCE_INPUT_DATA_DEFAULT_RIGHT_BUTTON,
    MARVEL_SOURCE_INPUT_DATA_DEFAULT_LEFT_AXIS,
    MARVEL_SOURCE_INPUT_DATA_DEFAULT_RIGHT_AXIS
} MarvelSourceInputDataDefaultBinding;
typedef struct MarvelSourceInputDataCtorOps {
    const MarvelSourceInputDataMetadataOps *metadata;
    bool (*write_smooth)(void *,const MarvelSourceDirectionInputData *,bool);
    bool (*write_deadzone)(void *,const MarvelSourceDirectionInputData *,float);
    bool (*write_combo_group)(void *,const MarvelSourceDirectionInputData *,int32_t);
    bool (*write_swap_a_and_b)(void *,const MarvelSourceDirectionInputData *,bool);
    bool (*read_default_binding)(void *,const MarvelSourceDirectionInputData *,MarvelSourceInputDataDefaultBinding,int32_t *);
    bool (*write_default_binding)(void *,const MarvelSourceDirectionInputData *,MarvelSourceInputDataDefaultBinding,int32_t);
    bool (*object_ctor)(void *,const MarvelSourceDirectionInputData *);
} MarvelSourceInputDataCtorOps;

/* Actual #11925 constructor on genuine reserved row; the direct setters
 * are exact literal backing stores, no context/serialization/device work. */
bool marvel_source_input_data_ctor(const MarvelSourceInputDataCtorOps *,const MarvelSourceDirectionInputData *);
bool marvel_source_input_data_set_smooth(const MarvelSourceInputDataCtorOps *,const MarvelSourceDirectionInputData *,bool);
bool marvel_source_input_data_set_deadzone(const MarvelSourceInputDataCtorOps *,const MarvelSourceDirectionInputData *,float);
bool marvel_source_input_data_set_combo_group(const MarvelSourceInputDataCtorOps *,const MarvelSourceDirectionInputData *,int32_t);
bool marvel_source_input_data_set_swap_a_and_b(const MarvelSourceInputDataCtorOps *,const MarvelSourceDirectionInputData *,bool);
bool marvel_source_input_data_get_default_binding(const MarvelSourceInputDataCtorOps *,const MarvelSourceDirectionInputData *,MarvelSourceInputDataDefaultBinding,int32_t *);
bool marvel_source_input_data_set_default_binding(const MarvelSourceInputDataCtorOps *,const MarvelSourceDirectionInputData *,MarvelSourceInputDataDefaultBinding,int32_t);
#endif
