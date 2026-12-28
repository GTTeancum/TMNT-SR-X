#ifndef MARVEL_SOURCE_DIRECTION_ACTION_DESCRIPTION_H
#define MARVEL_SOURCE_DIRECTION_ACTION_DESCRIPTION_H
#include "marvel_source_direction_init.h"

/* Actual ephemeral Object[] used by original String.Format, not a guessed
 * text formatter or source gameplay object. Genuine managed provider
 * handles boxed enum and String formatting/current-culture semantics. */
typedef struct MarvelSourceDirectionDescriptionArgs MarvelSourceDirectionDescriptionArgs;
typedef enum MarvelSourceDirectionDescriptionLiteral {
    MARVEL_SOURCE_DIRECTION_DESCRIPTION_FORMAT, /* "{0} ({1}) Up={2} Down={3} Left={4} Right={5}" */
    MARVEL_SOURCE_DIRECTION_DESCRIPTION_NO_NAME, /* "NO_NAME" */
    MARVEL_SOURCE_DIRECTION_DESCRIPTION_NOT_SET /* "NOT_SET" */
} MarvelSourceDirectionDescriptionLiteral;
typedef struct MarvelSourceDirectionDescriptionOps {
    const MarvelSourceDirectionInitOps *direction;
    bool (*get_literal)(void *,MarvelSourceDirectionDescriptionLiteral,const MarvelSourceInputSetName **);
    bool (*construct_args)(void *,int32_t,MarvelSourceDirectionDescriptionArgs **);
    bool (*string_is_null_or_empty)(void *,const MarvelSourceInputSetName *,bool *);
    bool (*store_string_arg)(void *,MarvelSourceDirectionDescriptionArgs *,int32_t,const MarvelSourceInputSetName *);
    bool (*store_boxed_action_type_arg)(void *,MarvelSourceDirectionDescriptionArgs *,int32_t,int32_t);
    bool (*format)(void *,const MarvelSourceInputSetName *,MarvelSourceDirectionDescriptionArgs *,const MarvelSourceInputSetName **);
} MarvelSourceDirectionDescriptionOps;

/* Original #11815 actual description metadata only. No controller/axis
 * input query, current pressed value, physical device, or rendering. */
bool marvel_source_direction_action_description(const MarvelSourceDirectionDescriptionOps *,const MarvelSourceDirectionAction *,const MarvelSourceInputSetName **);
#endif
