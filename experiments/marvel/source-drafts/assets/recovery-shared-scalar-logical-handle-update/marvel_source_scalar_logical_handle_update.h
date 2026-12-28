#ifndef MARVEL_SOURCE_SCALAR_LOGICAL_HANDLE_UPDATE_H
#define MARVEL_SOURCE_SCALAR_LOGICAL_HANDLE_UPDATE_H
#include "marvel_source_direction_id_constructors.h"
typedef struct MarvelSourceInputActionNameModifierMap MarvelSourceInputActionNameModifierMap;
typedef enum MarvelSourceInputModifierLiteral {
    MARVEL_SOURCE_MODIFIER_LEFT,  /* actual "left" */
    MARVEL_SOURCE_MODIFIER_RIGHT, /* "right" */
    MARVEL_SOURCE_MODIFIER_UP,    /* "up" */
    MARVEL_SOURCE_MODIFIER_DOWN   /* "down" */
} MarvelSourceInputModifierLiteral;
typedef struct MarvelSourceScalarLogicalHandleUpdateOps {
    const MarvelSourceInputIdBindingOps *binding;
    const MarvelSourceLogicalSteamInputHandleOps *logical_handle;
    bool (*read_logical_handle)(void *,const MarvelSourceScalarId *,const MarvelSourceLogicalSteamInputHandle **);
    /* Actual CollectionID<String>.get_IsEmpty #9675, not null/length guess. */
    bool (*get_is_empty)(void *,const MarvelSourceScalarId *,bool *);
    bool (*get_alternate_action_name)(void *,const MarvelSourceScalarAction *,const MarvelSourceInputSetName **);
    bool (*string_is_null_or_empty)(void *,const MarvelSourceInputSetName *,bool *);
    bool (*read_modifier_map)(void *,const MarvelSourceInputActionNameModifierMap **);
    bool (*map_contains)(void *,const MarvelSourceInputActionNameModifierMap *,const MarvelSourceInputSetName *,bool *);
    bool (*string_contains_literal)(void *,const MarvelSourceInputSetName *,MarvelSourceInputModifierLiteral,bool *);
    bool (*write_modifier)(void *,const MarvelSourceScalarId *,int32_t);
    bool (*map_get_item)(void *,const MarvelSourceInputActionNameModifierMap *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName **);
    bool (*reserve_logical_handle)(void *,const MarvelSourceLogicalSteamInputHandle **);
    bool (*write_logical_handle)(void *,const MarvelSourceScalarId *,const MarvelSourceLogicalSteamInputHandle *);
} MarvelSourceScalarLogicalHandleUpdateOps;
/* #11587: logical lazy metadata only; no get_Handle/get_Valid or
 * platform/device method. Existing named #11586 ctor provider can compose. */
bool marvel_source_scalar_update_logical_handle(const MarvelSourceScalarLogicalHandleUpdateOps *,const MarvelSourceScalarId *);
#endif
