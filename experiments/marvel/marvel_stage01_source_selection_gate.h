#ifndef MARVEL_STAGE01_SOURCE_SELECTION_GATE_H
#define MARVEL_STAGE01_SOURCE_SELECTION_GATE_H
#include "marvel_stage01_selected_template_provider.h"
/* Source-facing admission ONLY at actual CharacterSelectionPanel.StateSelectCharacter
 * #1753 MenuAccept.IsJustTriggered branch. No direct arbitrary hero injection,
 * recommendations/defaults, fabricated cursor or automatic context advance. */
typedef struct MarvelStage01SelectionPanelVisit {
    uint64_t input_visit,panel,container,controller,participant;
    unsigned panel_index,hero_slot;
    int32_t cursor_character_index;
    bool local_player,selecting_main,confirm_callback_present,confirm_blocked;
    bool menu_accept_reached,menu_accept_just_triggered; /* actual source input visit */
} MarvelStage01SelectionPanelVisit;
typedef struct MarvelStage01SourceSelectionOps {
    void *ctx;
    /* Actual current source panel and controller, accepted InputManager
     * history and concrete MenuController.MenuAccept at the reached visit. */
    bool (*owns_actual_confirm_visit)(void *,const MarvelStage01SelectionPanelVisit *);
    /* CharacterManager.Characters actual loaded list; no file order guess. */
    bool (*read_character)(void *,int32_t,MarvelSceneIdentity *,bool *available);
    /* The actual reached CharacterSelectionContainer.ConfirmCharacter
     * #2109 -> SetCharacter #2118 -> panel.SelectCharacter #1723.
     * Original selection writes HeroInfo.CharacterIndex then source other
     * callbacks/rumble/VO, second slot invokes StartGame/StartLevel. */
    bool (*visit_confirm_character)(void *,uint64_t container,unsigned panel_index,unsigned hero_slot);
    bool (*read_panel_started_game)(void *,uint64_t participant,bool *started);
} MarvelStage01SourceSelectionOps;
typedef struct MarvelStage01SourceSelectionGate {
    const MarvelStage01SelectedTemplateOwner *roster;
    const MarvelStage01SourceSelectionOps *ops;
    uint64_t last_input_visit,participant,controller;
    MarvelSceneIdentity hero[2],character[2];
    int32_t selection[2],palette[2];
    bool confirmed[2],ready,failed;
} MarvelStage01SourceSelectionGate;
bool marvel_stage01_source_selection_confirm(MarvelStage01SourceSelectionGate *,const MarvelStage01SelectionPanelVisit *);
bool marvel_stage01_source_selection_ready(const MarvelStage01SourceSelectionGate *,uint64_t participant,uint64_t controller);
#endif
