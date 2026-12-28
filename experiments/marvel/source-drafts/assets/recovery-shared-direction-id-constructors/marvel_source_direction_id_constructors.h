#ifndef MARVEL_SOURCE_DIRECTION_ID_CONSTRUCTORS_H
#define MARVEL_SOURCE_DIRECTION_ID_CONSTRUCTORS_H
#include "marvel_source_input_id_binding.h"
/* Actual original SteamInputHandle object only as retained logical
 * metadata; neither get_Handle nor get_Valid is implemented here. */
typedef struct MarvelSourceLogicalSteamInputHandle MarvelSourceLogicalSteamInputHandle;
typedef struct MarvelSourceLogicalSteamInputHandleOps {
    const MarvelSourceInputDirectionIdBindingOps *owner;
    bool (*object_ctor)(void *,const MarvelSourceLogicalSteamInputHandle *);
    bool (*string_to_lower)(void *,const MarvelSourceInputSetName *,const MarvelSourceInputSetName **);
    bool (*read_action_name)(void *,const MarvelSourceLogicalSteamInputHandle *,const MarvelSourceInputSetName **);
    bool (*write_action_name)(void *,const MarvelSourceLogicalSteamInputHandle *,const MarvelSourceInputSetName *);
    bool (*read_handle_source)(void *,const MarvelSourceLogicalSteamInputHandle *,int32_t *);
    bool (*write_handle_source)(void *,const MarvelSourceLogicalSteamInputHandle *,int32_t);
} MarvelSourceLogicalSteamInputHandleOps;
typedef struct MarvelSourceDirectionIdCtorOps {
    const MarvelSourceInputDirectionIdBindingOps *base;
    const MarvelSourceLogicalSteamInputHandleOps *logical_handle;
    bool (*get_vector2_zero)(void *,MarvelSourceDirectionVector *);
    bool (*write_previous_direction)(void *,const MarvelSourceDirectionId *,MarvelSourceDirectionVector);
    bool (*write_current_direction)(void *,const MarvelSourceDirectionId *,MarvelSourceDirectionVector);
    bool (*write_deadzone)(void *,const MarvelSourceDirectionId *,float);
    bool (*reserve_logical_handle)(void *,const MarvelSourceLogicalSteamInputHandle **);
    bool (*write_logical_handle)(void *,const MarvelSourceDirectionId *,const MarvelSourceLogicalSteamInputHandle *);
} MarvelSourceDirectionIdCtorOps;
bool marvel_source_logical_steam_handle_ctor(const MarvelSourceLogicalSteamInputHandleOps *,const MarvelSourceLogicalSteamInputHandle *,const MarvelSourceInputSetName *,int32_t);
bool marvel_source_logical_steam_handle_get_action_name(const MarvelSourceLogicalSteamInputHandleOps *,const MarvelSourceLogicalSteamInputHandle *,const MarvelSourceInputSetName **);
bool marvel_source_logical_steam_handle_set_action_name(const MarvelSourceLogicalSteamInputHandleOps *,const MarvelSourceLogicalSteamInputHandle *,const MarvelSourceInputSetName *);
bool marvel_source_logical_steam_handle_get_source(const MarvelSourceLogicalSteamInputHandleOps *,const MarvelSourceLogicalSteamInputHandle *,int32_t *);
bool marvel_source_logical_steam_handle_set_source(const MarvelSourceLogicalSteamInputHandleOps *,const MarvelSourceLogicalSteamInputHandle *,int32_t);
bool marvel_source_direction_id_ctor(const MarvelSourceDirectionIdCtorOps *,const MarvelSourceDirectionId *);
bool marvel_source_direction_id_ctor_string(const MarvelSourceDirectionIdCtorOps *,const MarvelSourceDirectionId *,const MarvelSourceInputSetName *);
#endif
