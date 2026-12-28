#ifndef MARVEL_SOURCE_INPUT_DATA_DESCRIPTION_H
#define MARVEL_SOURCE_INPUT_DATA_DESCRIPTION_H
#include "marvel_source_input_data_metadata.h"

typedef enum MarvelSourceInputDataLiteral {
    MARVEL_SOURCE_INPUT_DATA_LITERAL_UNKNOWN, /* "?" */
    MARVEL_SOURCE_INPUT_DATA_LITERAL_NAME,    /* "InputData" */
    MARVEL_SOURCE_INPUT_DATA_LITERAL_EMPTY   /* "" */
} MarvelSourceInputDataLiteral;
typedef enum MarvelSourceInputDataSourceFormat {
    MARVEL_SOURCE_INPUT_DATA_FORMAT_DESCRIPTION, /* "{0}:" */
    MARVEL_SOURCE_INPUT_DATA_FORMAT_TOSTRING     /* " ({0})" */
} MarvelSourceInputDataSourceFormat;

/* Actual original managed String/enum formatting providers, same raw
 * InputData source/editor fields. No guessed locale, platform name, raw
 * key data, localization or physical input. */
typedef struct MarvelSourceInputDataDescriptionOps {
    const MarvelSourceInputDataMetadataOps *metadata;
    bool (*get_literal)(void *,MarvelSourceInputDataLiteral,const MarvelSourceInputSetName **);
    bool (*format_source)(void *,MarvelSourceInputDataSourceFormat,int32_t,const MarvelSourceInputSetName **);
    bool (*editor_enum_to_string)(void *,MarvelSourceInputDataEditorField,int32_t,const MarvelSourceInputSetName **);
    bool (*concat)(void *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName **);
} MarvelSourceInputDataDescriptionOps;

bool marvel_source_input_data_description(const MarvelSourceInputDataDescriptionOps *,const MarvelSourceDirectionInputData *,const MarvelSourceInputSetName **);
bool marvel_source_input_data_to_string(const MarvelSourceInputDataDescriptionOps *,const MarvelSourceDirectionInputData *,const MarvelSourceInputSetName **);
#endif
