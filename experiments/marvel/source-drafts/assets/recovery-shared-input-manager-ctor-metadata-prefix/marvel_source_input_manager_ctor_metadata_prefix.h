#ifndef MARVEL_SOURCE_INPUT_MANAGER_CTOR_METADATA_PREFIX_H
#define MARVEL_SOURCE_INPUT_MANAGER_CTOR_METADATA_PREFIX_H
#include "marvel_source_direction_id_constructors.h"
/* Actual types of retained arrays. Only abstract source allocation/field
 * providers; no device state, polling, hardware interface or actual input. */
typedef struct MarvelSourceInputButtonPressStateJaggedArray MarvelSourceInputButtonPressStateJaggedArray;
typedef struct MarvelSourceInputRumbleInfoArray MarvelSourceInputRumbleInfoArray;
typedef struct MarvelSourceInputLogicalHandleArray MarvelSourceInputLogicalHandleArray;
typedef struct MarvelSourceInputLogicalActionSetDictionary MarvelSourceInputLogicalActionSetDictionary;
typedef enum MarvelSourceInputManagerCtorName {
    MARVEL_SOURCE_INPUT_MANAGER_MENU_ACCEPT, /* "MenuAccept" */
    MARVEL_SOURCE_INPUT_MANAGER_MENU_CANCEL, /* "MenuCancel" */
    MARVEL_SOURCE_INPUT_MANAGER_MENU_X, /* "MenuActionX" */
    MARVEL_SOURCE_INPUT_MANAGER_MENU_Y, /* "MenuActionY" */
    MARVEL_SOURCE_INPUT_MANAGER_MENU_PAUSE, /* "MenuPause" */
    MARVEL_SOURCE_INPUT_MANAGER_PLAYER_PAUSE /* "PlayerPause" */
} MarvelSourceInputManagerCtorName;
typedef struct MarvelSourceInputManagerCtorMetadataPrefixOps {
    const MarvelSourceControllerActionSetOps *owner;
    const MarvelSourceLogicalSteamInputHandleOps *logical;
    bool (*construct_handles)(void *,int32_t,const MarvelSourceInputPlatformHandleArray **);
    bool (*write_handles)(void *,const MarvelSourceInputManager *,const MarvelSourceInputPlatformHandleArray *);
    bool (*construct_input_states)(void *,int32_t,const MarvelSourceInputButtonPressStateJaggedArray **);
    bool (*write_input_states)(void *,const MarvelSourceInputManager *,const MarvelSourceInputButtonPressStateJaggedArray *);
    bool (*construct_active_sets)(void *,int32_t,const MarvelSourceInputActiveSetArray **);
    bool (*write_active_sets)(void *,const MarvelSourceInputManager *,const MarvelSourceInputActiveSetArray *);
    bool (*construct_rumble_infos)(void *,int32_t,const MarvelSourceInputRumbleInfoArray **);
    bool (*write_rumble_infos)(void *,const MarvelSourceInputManager *,const MarvelSourceInputRumbleInfoArray *);
    bool (*get_literal)(void *,MarvelSourceInputManagerCtorName,const MarvelSourceInputSetName **);
    bool (*reserve_logical_handle)(void *,const MarvelSourceLogicalSteamInputHandle **);
    bool (*write_pressed_a)(void *,const MarvelSourceInputManager *,const MarvelSourceLogicalSteamInputHandle *);
    bool (*construct_logical_array)(void *,int32_t,MarvelSourceInputLogicalHandleArray **);
    bool (*store_logical_at)(void *,MarvelSourceInputLogicalHandleArray *,int32_t,const MarvelSourceLogicalSteamInputHandle *);
    bool (*write_someone_pressed)(void *,const MarvelSourceInputManager *,const MarvelSourceInputLogicalHandleArray *);
    bool (*write_someone_start)(void *,const MarvelSourceInputManager *,const MarvelSourceInputLogicalHandleArray *);
    bool (*construct_action_sets)(void *,const MarvelSourceInputLogicalActionSetDictionary **);
    bool (*write_action_sets)(void *,const MarvelSourceInputManager *,const MarvelSourceInputLogicalActionSetDictionary *);
} MarvelSourceInputManagerCtorMetadataPrefixOps;
/* Bounded #11638 through IL0xc5 ONLY. True proves completed retained
 * source metadata prefix, NOT constructor completion / manager singleton.
 * Original base #12000 begins at IL0xcb and is explicitly excluded. */
bool marvel_source_input_manager_ctor_metadata_prefix(const MarvelSourceInputManagerCtorMetadataPrefixOps *,const MarvelSourceInputManager *);
#endif
