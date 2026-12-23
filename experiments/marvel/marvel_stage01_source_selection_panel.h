#ifndef MARVEL_STAGE01_SOURCE_SELECTION_PANEL_H
#define MARVEL_STAGE01_SOURCE_SELECTION_PANEL_H
#include "marvel_stage01_source_menu.h"
#include "marvel_stage01_source_selection_gate.h"

typedef struct MarvelSourcePanelRead {
    uint64_t panel,container,participant,selection_control;
    uint64_t tick_visit;
    unsigned panel_index,mode,state;
    int32_t cursor;
    bool scene_paused,multidash_focus,disable_input,dlc_focus,popup_visible,visible,confirm_callback,confirm_blocked;
    bool selection_change_callback;
} MarvelSourcePanelRead;
typedef enum MarvelSourcePanelEffect {
    MARVEL_PANEL_RUMBLE_SELECTION,
    MARVEL_PANEL_UPDATE_HERO_ICONS,
    MARVEL_PANEL_PLAY_SELECT_ANIM,
    MARVEL_PANEL_UPDATE_CHARACTER_INFO,
    MARVEL_PANEL_PLAY_SELECT_SOUND,
    MARVEL_PANEL_UPDATE_CHARACTER_SELECTION,
    MARVEL_PANEL_QUEUE_CHANGED,
    MARVEL_PANEL_PLAY_CONFIRM_SOUND,
    MARVEL_PANEL_UPDATE_ENABLED,
    MARVEL_PANEL_CURSOR_CHANGED_CALLBACK,
    MARVEL_PANEL_PLAY_CURSOR_SOUND,
    MARVEL_PANEL_CHANGE_PALETTE,
    MARVEL_PANEL_CANCEL
} MarvelSourcePanelEffect;
typedef struct MarvelSourcePanelOps {
    void *ctx;
    /* Actual registered CharacterSelectionContainer.Panel[panel_index]
     * with typed original CharacterSelect/CharacterSelectPanel assets,
     * source active context and native MultiDirectionSelectionMenuControl.
     * Source state1 Tick at accepted controller frame, not diagnostic. */
    bool (*read_actual_panel)(void *,uint64_t,MarvelSourcePanelRead *);
    bool (*read_available)(void *,uint64_t selection_control,int32_t index,bool *available);
    /* Dispatch exact original presenter methods on actual original controls,
     * sound on actual CharacterInfo/MenuSettings SoundID and actual AudioMgr,
     * rumble on actual Controller; no fake success / silent replacement. */
    bool (*effect)(void *,const MarvelSourcePanelRead *,MarvelSourcePanelEffect,int32_t argument,unsigned slot);
    /* Source BaseController.GetDirection(MenuMove,true,false) #19876,
     * actual held InputActionID timers and GetValue; same input sample. */
    bool (*read_menu_move)(void *,uint64_t, uint64_t visit,float *x,float *y);
    /* Actual control PressedRight/Left/Up/Down or Move(Vector2) and HasChanged.
     * Actual source control state determines cursor; no chosen-index injection. */
    bool (*move)(void *,uint64_t selection_control,float x,float y,bool pressed,bool *changed);
    bool (*set_cursor)(void *,uint64_t selection_control,int32_t index);
    /* Actual FSM.ChangeState and state0/1/3 source entry; no guessed cursor. */
    bool (*change_state)(void *,uint64_t panel,unsigned state);
    /* Actual original CreateContextMessage(1) then write bytes before SetCharacter,
     * append post cursor and issue original PacketManager.Write(14,...). */
    bool (*begin_packet14)(void *,uint64_t container,uint8_t panel,uint8_t cursor,uint8_t slot);
    bool (*finish_packet14)(void *,uint64_t container,uint8_t post_cursor);
} MarvelSourcePanelOps;
typedef struct MarvelSourceSelectionPanel {
    MarvelSourcePlayerManager *players;
    const MarvelSourceMenuCatalog *menu;
    const MarvelSourceMenuInputOps *input;
    const MarvelSourcePanelOps *ops;
    uint64_t panel,container,participant,last_tick,active_visit;
    unsigned panel_index;
    MarvelSourcePanelRead active;
    MarvelStage01SourceSelectionOps gates;
    MarvelStage01SourceSelectionGate gate;
    bool confirming,failed;
} MarvelSourceSelectionPanel;
bool marvel_source_panel_bind(MarvelSourceSelectionPanel *,MarvelSourcePlayerManager *,const MarvelSourceMenuCatalog *,
    const MarvelSourceMenuInputOps *,const MarvelSourcePanelOps *,uint64_t panel,uint64_t container,unsigned index,uint64_t participant);
/* Actual source state1 Tick, normal local mode only. Source panel record,
 * controller gates, input edge and concrete selected records joined.
 * Actual Story request is NOT inferred solely from ready panel. */
bool marvel_source_panel_tick(MarvelSourceSelectionPanel *,uint64_t tick_visit);
bool marvel_source_panel_ready(const MarvelSourceSelectionPanel *);
#endif
