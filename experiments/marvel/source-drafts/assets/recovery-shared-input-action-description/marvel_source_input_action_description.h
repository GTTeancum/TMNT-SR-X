#ifndef MARVEL_SOURCE_INPUT_ACTION_DESCRIPTION_H
#define MARVEL_SOURCE_INPUT_ACTION_DESCRIPTION_H
#include "marvel_source_input_data_description.h"
#include "marvel_source_input_action_retained_metadata.h"
#include "marvel_source_held_action_constructors.h"
typedef struct MarvelSourceHeldDescriptionEnumerator MarvelSourceHeldDescriptionEnumerator;
typedef struct MarvelSourceHeldDescriptionArgs MarvelSourceHeldDescriptionArgs;
typedef enum MarvelSourceActionDescriptionLiteral {
    MARVEL_SOURCE_ACTION_DESC_EMPTY, /* "" */
    MARVEL_SOURCE_ACTION_DESC_SPACE, /* " " */
    MARVEL_SOURCE_ACTION_DESC_NO_NAME, /* "NO_NAME" */
    MARVEL_SOURCE_ACTION_DESC_FORMAT, /* "{0} ({1}) {2}" */
    MARVEL_SOURCE_HELD_DESC_FORMAT, /* "{0} ({1}, Delay:{2} - Repeat:{3}) {4}" */
    MARVEL_SOURCE_HELD_DESC_N2 /* "N2" */
} MarvelSourceActionDescriptionLiteral;
typedef struct MarvelSourceInputActionDescriptionOps {
    const MarvelSourceActionDefaultControllerOps *defaults;
    const MarvelSourceInputActionRetainedMetadataOps *retained;
    const MarvelSourceBaseInputActionMetadataOps *base;
    const MarvelSourceHeldActionCtorOps *held;
    const MarvelSourceInputDataDescriptionOps *row;
    const MarvelSourceInputDirectionOps *scalar_list;
    bool (*get_literal)(void *,MarvelSourceActionDescriptionLiteral,const MarvelSourceInputSetName **);
    bool (*concat_three)(void *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName **);
    bool (*string_is_null_or_empty)(void *,const MarvelSourceInputSetName *,bool *);
    /* Actual scalar String.Format(format, name, boxed enum, text). */
    bool (*format_scalar)(void *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName *,int32_t,const MarvelSourceInputSetName *,const MarvelSourceInputSetName **);
    /* Original distinct generic interface enumeration of DefaultInputs
     * wrapper on HeldInputAction, not GetInputs(default controller). */
    bool (*begin_held)(void *,const MarvelSourceActionDefaultInputCollection *,MarvelSourceHeldDescriptionEnumerator **);
    bool (*move_held)(void *,MarvelSourceHeldDescriptionEnumerator *,bool *);
    bool (*current_held)(void *,MarvelSourceHeldDescriptionEnumerator *,const MarvelSourceDirectionInputData **);
    bool (*dispose_held)(void *,MarvelSourceHeldDescriptionEnumerator *);
    bool (*construct_args)(void *,int32_t,MarvelSourceHeldDescriptionArgs **);
    bool (*store_string_arg)(void *,MarvelSourceHeldDescriptionArgs *,int32_t,const MarvelSourceInputSetName *);
    bool (*store_boxed_type_arg)(void *,MarvelSourceHeldDescriptionArgs *,int32_t,int32_t);
    bool (*single_to_string)(void *,float,const MarvelSourceInputSetName *,const MarvelSourceInputSetName **);
    bool (*format_held)(void *,const MarvelSourceInputSetName *,MarvelSourceHeldDescriptionArgs *,const MarvelSourceInputSetName **);
} MarvelSourceInputActionDescriptionOps;
bool marvel_source_input_action_description(const MarvelSourceInputActionDescriptionOps *,const MarvelSourceScalarAction *,const MarvelSourceInputSetName **);
bool marvel_source_held_action_description(const MarvelSourceInputActionDescriptionOps *,const MarvelSourceScalarAction *,const MarvelSourceInputSetName **);
#endif
