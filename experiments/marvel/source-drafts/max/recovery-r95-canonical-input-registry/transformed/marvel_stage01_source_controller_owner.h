#ifndef MARVEL_STAGE01_SOURCE_CONTROLLER_OWNER_H
#define MARVEL_STAGE01_SOURCE_CONTROLLER_OWNER_H
#include "marvel_stage01_xbox_menu_input.h"
typedef struct MarvelSourceControllerAction {
    uint64_t id;
    const MarvelSourceMenuAction *source;
    const MarvelSourceMenuAction *prioritized;
    MarvelSourceMenuRepeat repeat;
    bool just_reset;
} MarvelSourceControllerAction;
typedef struct MarvelSourceControllerOwnerOps {
    void *ctx;
    /* Exact original input settings/active global action sets owner,
     * not assumed default remap. Actual Xbox default list requires
     * source custom binding list empty for actual family0. */
    bool (*owns_menu_catalog)(void *,const MarvelSourceMenuCatalog *);
    bool (*read_custom_input_count)(void *,uint64_t controller,const MarvelSourceMenuAction *,size_t *);
    bool (*read_override_present)(void *,uint64_t controller,const MarvelSourceMenuAction *,bool *);
    bool (*read_priority_absent)(void *,uint64_t controller,const MarvelSourceMenuAction *,bool *);
    /* Actual source current ContextManager registry and retained input visit. */
    bool (*owns_context_visit)(void *,uint64_t context,uint64_t visit);
    /* Real original FNA conversions over actual SDL sample owner (Xbox lane). */
    bool (*virtual_buttons)(void *,const MarvelXboxMenuVisit *,const TmnxOriginalPadRaw *,bool,uint32_t *);
    bool (*axis_just)(void *,const MarvelXboxMenuVisit *,const TmnxOriginalPadSample *,int32_t,float,bool *);
    /* Actual source InputAction.IsTriggered (held), same accepted source
     * input store, including original priority/WasJustReset/GetInputs. */
    bool (*held_value)(void *,const MarvelXboxMenuInputOwner *,const MarvelSourceMenuAction *,bool just,float *);
    bool (*owns_keyboard_without_backend)(void*);
    bool (*owns_player_tick_visit)(void *,uint64_t actual_manager,uint64_t controller,uint64_t visit);
    bool (*read_actual_shared_reset)(void *,uint64_t,const MarvelSourceMenuAction *,bool *);
    bool (*tick_actual_shared_action)(void *,uint64_t,const MarvelSourceMenuAction *);
} MarvelSourceControllerOwnerOps;
typedef struct MarvelSourceControllerOwner {
    uint64_t id,context,visit,attachment_generation;
    unsigned native_seat;
    const MarvelSourceMenuCatalog *catalog;
    const MarvelSourceControllerOwnerOps *ops;
    MarvelSourceControllerAction actions[MARVEL_SOURCE_MENU_ACTIONS];
    /* Original InputDirectionAction.MenuMove owns four independent
     * InputActionID timers, distinct from MenuController.MenuUp/Down/etc.
     * Underlying InputAction.WasJustReset remains shared. */
    MarvelSourceMenuRepeat direction_repeat[4];
    uint64_t last_source_tick;
    MarvelXboxMenuSourceOps source;
    MarvelXboxMenuInputOwner input;
    bool live,failed,frame_active,logical_keyboard;
    uint64_t player_tick_manager;
    const MarvelSourceMenuAction *shared_read_action,*shared_tick_action;
    bool shared_tick_source_live;
} MarvelSourceControllerOwner;
/* Actual original MenuController.Reset #19937 after source local AddPlayer
 * accepted device, sets retained MenuActionIDs; no controller guessing. */
bool marvel_source_controller_create(MarvelSourceControllerOwner *,uint64_t *durable_serial,unsigned native_seat,
    uint64_t attachment_generation,const MarvelSourceMenuCatalog *,const MarvelSourceControllerOwnerOps *);
bool marvel_source_controller_create_keyboard(MarvelSourceControllerOwner*,uint64_t*,const MarvelSourceMenuCatalog*,const MarvelSourceControllerOwnerOps*);
bool marvel_source_controller_begin(MarvelSourceControllerOwner *,uint64_t context,uint64_t visit);
bool marvel_source_controller_begin_player_tick(MarvelSourceControllerOwner *,uint64_t manager,uint64_t visit);
void marvel_source_controller_end(MarvelSourceControllerOwner *);
/* Actual source Action.Reset and ActionID.Tick timing; source owner
 * invokes once per reached actual ActionID tick in original order. */
bool marvel_source_controller_action_reset(MarvelSourceControllerOwner *,const MarvelSourceMenuAction *);
bool marvel_source_controller_action_tick(MarvelSourceControllerOwner *,const MarvelSourceMenuAction *,float dt);
/* Actual MenuController.Tick tail after original BaseController.ActiveSet
 * and disconnection check, during PlayerManager.UpdatePlayers, not before
 * current ContextManager.Tick. No Tick of source MenuMoveSecondary here. */
bool marvel_source_controller_source_tick(MarvelSourceControllerOwner *,uint64_t visit,float dt);
bool marvel_source_controller_menu_move(MarvelSourceControllerOwner *,uint64_t visit,float *x,float *y);
/* Original GameMenu.Tick uses MenuMove.GetDirection(false,false) for
 * SetInputDirection independently of its earlier just-direction visit. */
bool marvel_source_controller_menu_move_held(MarvelSourceControllerOwner *,uint64_t visit,float *x,float *y);
#endif
