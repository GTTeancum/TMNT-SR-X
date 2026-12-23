#ifndef MARVEL_STAGE01_SOURCE_FRONTEND_FLOW_H
#define MARVEL_STAGE01_SOURCE_FRONTEND_FLOW_H
#include "marvel_stage01_native_menu_owner.h"
#include "marvel_stage01_source_menu.h"
#include "marvel_ny_native_context_owner.h"
#include "marvel_stage_data_catalog_owner.h"
typedef enum MarvelFrontendMainState {
    MARVEL_MAIN_FADE_TO_SECTION=0,MARVEL_MAIN_TITLE=1,MARVEL_MAIN_WAIT_SAVE=2,
    MARVEL_MAIN_MENU=3,MARVEL_MAIN_STORY=4,MARVEL_MAIN_POPUP=8,MARVEL_MAIN_SLIDE=9
} MarvelFrontendMainState;
typedef struct MarvelFrontendMissionItem {
    const MarvelStageDataObject *stage;
    uint64_t control,item;
    float x,y,z;
    bool locked,live;
} MarvelFrontendMissionItem;
typedef struct MarvelFrontendTitlePress {
    uint64_t visit,attachment_generation;
    unsigned native_seat;
    int32_t input_type;
    bool pressed;
} MarvelFrontendTitlePress;
typedef struct MarvelFrontendFlowOps {
    void *ctx;
    /* Real source MainMenu title SomeonePressedSomething raw device visit,
     * actual current source context, no preselected controller/participant. */
    bool (*read_title_press)(void *,uint64_t context,uint64_t visit,MarvelFrontendTitlePress *);
    /* Exact original PlayerManager.AddPlayer precursor: RemoveAllPlayers,
     * controller construction+Reset+SetInputType, actual loaded SaveGame
     * owner, available ID, MarkSaveUsed; concrete records must stay live. */
    bool (*prepare_title_join)(void *,const MarvelFrontendTitlePress *,unsigned *player_id,uint64_t *controller,uint64_t *save);
    /* Actual original AddPlayer ordered SetReady/MarkSaveUsed, then
     * actual MenuContext.set_Controller + PressAnyButton source opacity. */
    bool (*add_actual_title_player)(void *,uint64_t visit,unsigned player_id,uint64_t controller,uint64_t save,MarvelSourcePlayer **);
    bool (*set_title_controller)(void *,uint64_t context,const MarvelSourcePlayer *);
    bool (*controller_ready)(void *,uint64_t controller,uint64_t save,bool *save_loaded,bool *eula_valid);
    /* Actual source MenuContext control owner and real focus/cursor visual
     * entry; no automated acceptance. */
    bool (*set_visibility)(void *,MarvelNativeMenuControl *,bool);
    bool (*set_focus)(void *,uint64_t context,uint64_t control);
    bool (*add_text_selection_item)(void *,uint64_t control,const char *loc_id,unsigned source_index,bool notification);
    bool (*set_selection)(void *,uint64_t control,unsigned source_index);
    bool (*read_menu_direction)(void *,uint64_t controller,uint64_t visit,float *x,float *y);
    bool (*update_main_description)(void *,uint64_t context,unsigned index,bool story);
    bool (*update_main_notifications)(void *,uint64_t context);
    bool (*read_context_input_enabled)(void *,uint64_t context,bool *);
    bool (*read_host_save)(void *,uint64_t save,bool *has_story_progression,MarvelCookedBytes *last_story);
    /* Actual source Popup.Show #1848, not direct script. Popup selection
     * must live in actual typed source control + real accepted edges. */
    bool (*show_eula_prompt)(void *,uint64_t context,uint64_t controller,
        const char *title,const char *message,const char *accept,const char *refuse,uint64_t *popup);
    /* Actual user's explicit consent, separately authenticated from
     * diagnostics/automation; never infer legal consent from a test edge. */
    bool (*user_eula_consent)(void *,uint64_t popup,uint64_t visit,bool *);
    bool (*write_eula_accepted)(void *,uint64_t save);
    bool (*request_main_fade)(void *,bool fade_out,float duration);
    bool (*read_main_fade_state)(void *,unsigned *source_state);
    bool (*show_prologue_prompt)(void *,uint64_t context,uint64_t controller,const char *message,
        const char *first_yes,const char *second_no,uint64_t *popup);
    bool (*read_popup_cursor)(void *,uint64_t popup,unsigned *);
    bool (*popup_move)(void *,uint64_t popup,float x,float y);
    bool (*finish_popup_choice)(void *,uint64_t popup,unsigned source_choice);
    /* Actual source MenuSettings SoundID owner and music source events. */
    bool (*play_menu_sound)(void *,const char *exact_source_setting);
    bool (*ensure_menu_music)(void *,const char *exact_source_setting);
    bool (*set_story_game_mode)(void *);
    bool (*clear_current_stage)(void *);
    bool (*set_current_stage)(void *,const MarvelStageDataObject *);
    bool (*read_original_stage_lock)(void *,uint64_t save,const MarvelStageDataObject *,bool *);
    bool (*construct_mission_item)(void *,const MarvelStageDataObject *,MarvelNativeMenuControl *,uint64_t *actual_item);
    bool (*set_mission_item_selected)(void *,const MarvelFrontendMissionItem *,bool selected);
    bool (*update_mission_stage_info)(void *,uint64_t context,const MarvelFrontendMissionItem *);
    /* Exact original saved cursor center before selection change and
     * source #1906 per-tick EaseInOut/map/cursor position update. */
    bool (*begin_mission_move)(void *,const MarvelFrontendMissionItem *previous,float duration);
    bool (*tick_mission_view)(void *,const MarvelFrontendMissionItem *current,float source_time_remaining);
    bool (*mission_set_bg)(void *,uint64_t context,bool animated);
    bool (*mission_packet14)(void *,uint64_t context,unsigned source_message,MarvelCookedBytes stage_id);
} MarvelFrontendFlowOps;
typedef struct MarvelFrontendFlow {
    const MarvelFrontendFlowOps *ops;
    MarvelSourcePlayerManager *players;
    MarvelNYNativeContextOwner *contexts;
    MarvelStageDataCatalogOwner *stages;
    const MarvelSourceMenuCatalog *menu;
    const MarvelSourceMenuInputOps *input;
    MarvelNativeMenuTree *tree;
    MarvelNYNativeCurrentContext current;
    MarvelFrontendMainState main_state;
    uint64_t participant,controller,save,visit,popup;
    uint64_t main_selection,story_selection;
    unsigned main_index,story_index;
    float transition_timer,mission_move_remaining;
    MarvelFrontendMissionItem items[64];
    size_t item_count,selected;
    const MarvelStageDataObject *chosen_stage; /* actual MissionSelect.CurrentStageData */
    MarvelNYNativeFrontendSwitch requested;
    MarvelStage01Id requested_ticket;
    bool request_live,failed,main_items_initialized,eula_prompt,fade_in_requested;
} MarvelFrontendFlow;
/* Registers one actual entered source MainMenu tree. The context registry
 * and source tree lifetimes are owned by product, not fabricated here. */
bool marvel_frontend_flow_main_enter(MarvelFrontendFlow *,uint64_t context,MarvelNativeMenuTree *);
bool marvel_frontend_flow_title_tick(MarvelFrontendFlow *,uint64_t visit,float dt);
bool marvel_frontend_flow_main_tick(MarvelFrontendFlow *,uint64_t visit,float dt);
/* Actual native black-frame source MissionSelect Init/Reset + dynamic map
 * item owner; authentic source stage catalog and host save current selection. */
bool marvel_frontend_flow_mission_enter(MarvelFrontendFlow *,uint64_t context,MarvelNativeMenuTree *,MarvelCookedBytes first_stage);
bool marvel_frontend_flow_mission_tick(MarvelFrontendFlow *,uint64_t visit,float dt);
bool marvel_frontend_flow_owns_switch(void *,const MarvelNYNativeCurrentContext *,const MarvelNYNativeFrontendSwitch *,MarvelStage01Id pending_ticket);
bool marvel_frontend_flow_character_enter(MarvelFrontendFlow *,uint64_t context,MarvelNativeMenuTree *);
#endif
