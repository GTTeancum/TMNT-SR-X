#ifndef MARVEL_STAGE01_PRODUCT_TITLE_INPUT_H
#define MARVEL_STAGE01_PRODUCT_TITLE_INPUT_H
#include "marvel_stage01_product_global_data.h"
#include "marvel_stage01_native_title_join.h"
/* Real one-local original source title-to-PlayerManager controller owner.
 * Same actual normal native controller retained for later gameplay;
 * external owner proves reached context/UI/network/PlayerManager calls.
 * No generated pad, no selected character and no legal acceptance. */
typedef struct MarvelProductTitleInputOps {
    void *ctx;
    bool (*owns_title_visit)(void*,uint64_t,uint64_t,bool*);
    bool (*owns_actual_empty_remove_all)(void*,const MarvelSourcePlayerManager*);
    bool (*read_available_local_id)(void*,unsigned*);
    bool (*register_actual_controller)(void*,MarvelSourceControllerOwner*,MarvelSourceGameplayController*,int32_t,uint64_t);
    bool (*owns_actual_controller)(void*,const MarvelSourceControllerOwner*,const MarvelSourceGameplayController*);
    bool (*set_player_ready_context)(void*,MarvelSourcePlayer*,uint64_t);
    bool (*set_context_controller)(void*,uint64_t,const MarvelSourcePlayer*,MarvelSourceControllerOwner*);
    bool (*context_ready)(void*,uint64_t,bool*);
    bool (*show_eula_popup)(void*,uint64_t,uint64_t,const char*,const char*,const char*,const char*,uint64_t*);
    bool (*popup_cursor)(void*,uint64_t,unsigned*);
    bool (*popup_move)(void*,uint64_t,float,float);
    /* Actual fixed source InputManager.Tick already sampled current XID,
     * InputActionManager.Tick completed; accepts real Context+visit. */
    bool (*owns_fixed_context_visit)(void*,uint64_t,uint64_t);
    /* Real PlayerManager.UpdatePlayers source PlayerInfo.Tick then
     * BaseController.Tick ActivateSet and MenuController disconnection.
     * This leaf owner must handle actual source disconnected popup and
     * source ActiveSet (initial Menu, later true original transition). */
    bool (*visit_player_info_tick)(void*,const MarvelSourcePlayer*,uint64_t,float);
    bool (*visit_base_controller_tick)(void*,MarvelSourceControllerOwner*,uint64_t,float);
    bool (*owns_player_manager_tick)(void*,const MarvelSourcePlayer*,uint64_t,float);
} MarvelProductTitleInputOps;
typedef struct MarvelProductTitleInput {
    const MarvelProductTitleInputOps *ops;
    MarvelStage01ProductGlobalData *globals;
    MarvelNativeTitleJoin join;
    MarvelNativeTitleJoinOps join_ops;
    MarvelSourceControllerOwnerOps menu_ops;
    MarvelSourceGameplayControllerOps game_ops;
    MarvelSourceGameplayController gameplay;
    uint64_t fixed_context,fixed_visit;
    bool prepared,failed,fixed_live,manager_ticked;
} MarvelProductTitleInput;
bool marvel_product_title_input_prepare(MarvelProductTitleInput*,const MarvelProductTitleInputOps*,
    MarvelStage01ProductGlobalData*,MarvelSourceFrontendTitle*,uint64_t actual_main_context);
/* Source flow title input callbacks are already exposed by join; use
 * &input.join for those callbacks, same controller input for future UI. */
bool marvel_product_title_input_begin_context(MarvelProductTitleInput*,uint64_t context,uint64_t visit);
bool marvel_product_title_input_player_manager_tick(MarvelProductTitleInput*,float dt);
bool marvel_product_title_input_end_fixed(MarvelProductTitleInput*);
#endif
