#ifndef MARVEL_STAGE01_SOURCE_GAMEPLAY_CONTROLLER_H
#define MARVEL_STAGE01_SOURCE_GAMEPLAY_CONTROLLER_H
#include "marvel_stage01_source_controller_owner.h"
#include "marvel_stage01_source_backbuffers.h"
#include "player_stock_pad.h"
/* Original GamePlayerController #3779 subclass of the actual retained
 * MenuController from the very same PlayerInfo. No new controller/seat
 * is allocated at gameplay entry. Normal local Xbox family0 authored
 * source action scope, explicit unavailable for custom/alternate paths. */
typedef struct MarvelSourceGameplayAction {
    uint64_t action_id;
    const MarvelCookedPlayerInputAction *source;
    bool was_just_reset;
} MarvelSourceGameplayAction;
typedef struct MarvelSourceGameplayDirectionRef {
    uint64_t action_id;
    const MarvelCookedPlayerInputDirection *source;
} MarvelSourceGameplayDirectionRef;
typedef struct MarvelSourceGameplayControllerOps {
    void *ctx;
    /* Proves exact live original Global/InputActionSets owner, both
     * source Menu and Player sets, same original GamePlayerController. */
    bool (*owns_original_action_sets)(void *,uint64_t controller,const MarvelSourceMenuCatalog *,const MarvelCookedPlayerInputCatalog *);
    /* Source current PlayerInfo's controller and reached active context
     * same input visit, not a newly moved port/actor. */
    bool (*owns_actual_controller_visit)(void *,uint64_t controller,uint64_t context,uint64_t visit);
    /* Source InputAction.WasJustReset and priority before GetInputs.
     * In one-local scope the retained native Action state is authoritative;
     * if a real prioritized action exists, supply its evaluated source gate.
     * No copied list or unknown priority or reset permitted. */
    bool (*read_priority)(void *,uint64_t controller,const MarvelCookedPlayerInputAction *,bool just,bool *prioritized_triggered);
    /* Exact #11776 GetCustomInputs(family0), then source nullable
     * override Inputs field, then DefaultInputs.List. Current supported
     * branch only true empty custom and genuinely null override. */
    bool (*read_custom_count)(void *,uint64_t controller,const MarvelCookedPlayerInputAction *,size_t *);
    bool (*read_override_present)(void *,uint64_t controller,const MarvelCookedPlayerInputAction *,bool *);
    /* Actual source GamePlayerController.Tick after MenuController.Tick.
     * Original 'PlayerPause' ActionID is not authored in Menu/Player;
     * affirm source global registry missing, not inferred from one set. */
    bool (*source_game_pause_absent)(void *,uint64_t controller);
    bool (*owns_player_controller_tick)(void *,uint64_t controller,uint64_t visit);
    bool (*owns_actual_player_tick_visit)(void *,uint64_t controller,uint64_t manager,uint64_t visit);
    bool (*read_actual_shared_reset)(void *,uint64_t,const MarvelCookedPlayerInputAction *,bool *);
    bool (*tick_actual_shared_action)(void *,uint64_t,const MarvelCookedPlayerInputAction *);
} MarvelSourceGameplayControllerOps;
typedef struct MarvelSourceGameplayController {
    uint64_t controller,game_pause_action_id,last_tick;
    MarvelSourceControllerOwner *menu;
    const MarvelCookedPlayerInputCatalog *catalog;
    const MarvelSourceGameplayControllerOps *ops;
    MarvelSourceGameplayAction action[15];
    MarvelSourceGameplayDirectionRef analog,digital;
    bool live,failed;
    const MarvelCookedPlayerInputAction *shared_read_action,*shared_tick_action;
} MarvelSourceGameplayController;
/* Reached GamePlayerController.Reset #3779 after actual MenuController
 * Reset. Uses same actual controller ID and retained typed source assets. */
bool marvel_source_gameplay_controller_bind(MarvelSourceGameplayController *,MarvelSourceControllerOwner *,
    const MarvelCookedPlayerInputCatalog *,const MarvelSourceGameplayControllerOps *,uint64_t *durable_serial);
/* Actual source InputAction.Reset; source reset is distinct from a
 * native idle pad. Query returns genuine source false until original Tick. */
bool marvel_source_gameplay_action_reset(MarvelSourceGameplayController *,const MarvelCookedPlayerInputAction *);
/* Original GamePlayerController.Tick after actual MenuController.Tick,
 * in exact original direction and action order. Does not scan again. */
bool marvel_source_gameplay_controller_tick(MarvelSourceGameplayController *,uint64_t visit,float dt);
/* High's native source backbuffer adapter. Raw source BaseController
 * trigger, no Player active/HUD/cinematic gate duplicated here. */
bool marvel_source_gameplay_controller_action(void *,uint64_t actual_controller,MarvelSourceBufferAction,bool just,bool *);
/* Raw original BaseController.GetDirection group; first_arg is source
 * just-edge operand, not world normalized. FNA Y-up preserved. */
bool marvel_source_gameplay_raw_direction(MarvelSourceGameplayController *,uint64_t controller,bool analog,bool first_arg,float *x,float *y);
/* Source GamePlayerController.GetDirection(false) combines actual analog+
 * digital. Actual reached Player.GetDirection caller applies world Y
 * flip+Normalize once here, AFTER its other source gates passed. */
bool marvel_source_gameplay_world_direction(MarvelSourceGameplayController *,uint64_t controller,float *x,float *y);
/* Data-only and HOST scope leaf. Evaluates retained exact default actions
 * from actual typed rows and supplied raw sample; no native scan/injection. */
bool marvel_source_gameplay_default_action(const MarvelCookedPlayerInputCatalog *,const MarvelCookedPlayerInputAction *,
    const TmnxOriginalPadSample *,bool just,bool *triggered,float *value);
#endif
