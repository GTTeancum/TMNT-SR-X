#ifndef MARVEL_STAGE01_SOURCE_STORY_FRONTEND_H
#define MARVEL_STAGE01_SOURCE_STORY_FRONTEND_H
#include "marvel_stage01_source_selection_panel.h"
#include "cooked_story_stage01.h"
typedef struct MarvelSourceStoryFrontendRead {
    uint64_t context,controller,local_host,container,visit;
    bool current,story,network_connected,is_host,multidash_focus,disable_input,prologue;
    unsigned fsm_state;
    int32_t difficulty;
    MarvelCookedBytes selected_stage; /* actual GameInfo.CurrentStageData.ID, genuinely empty if null */
    MarvelCookedBytes first_stage; /* actual GameSettings.FirstStageName */
} MarvelSourceStoryFrontendRead;
typedef struct MarvelSourceStoryFrontendOps {
    void *ctx;
    bool (*read_actual_frontend)(void *,MarvelSourceStoryFrontendRead *);
    /* Actual MenuContext accepted input visit, dispatching CharacterSelect.Accept.
     * The callback qualifies active source UI, not whether a key was ever pressed. */
    bool (*owns_context_accept_visit)(void *,const MarvelSourceStoryFrontendRead *);
    bool (*read_actual_panel)(void *,unsigned panel_index,uint64_t *participant,bool *ready);
    /* Source CharacterSelect.LaunchGame #1648 after StartLevel returns:
     * CreateContextMessage(9), write actual selected stage string and packet14. */
    bool (*launch_packet14)(void *,uint64_t container,MarvelCookedBytes stage);
    /* Retained real native context and actual live illustration CutsceneContext
     * has reached post menu/dialog/player/HoldToSkip Tick, as required by Story. */
    bool (*owns_actual_illustration_tail)(void *,uint64_t context,uint64_t visit);
} MarvelSourceStoryFrontendOps;
typedef struct MarvelSourceStoryFrontend {
    MarvelSourcePlayerManager *players;
    MarvelSourceSelectionPanel *panel;
    MarvelNYStoryStartup *story;
    const MarvelSourceMenuCatalog *menu;
    const MarvelSourceMenuInputOps *input;
    const MarvelSourceStoryFrontendOps *ops;
    MarvelSourceStoryFrontendRead reached;
    char actor_template[2][256];
    uint64_t last_accept,last_illustration;
    bool launch_confirmed,accepting,failed;
} MarvelSourceStoryFrontend;
/* Only actual source Story/CharacterSelect accepted input after the two
 * panel choices. Does not create CharacterSelect context or select HeroInfo.
 * Source normal third MenuAccept required; successful queue isn't entered. */
bool marvel_source_story_frontend_accept(MarvelSourceStoryFrontend *,uint64_t source_visit,bool *launched);
/* Adapter for real StoryOps.observe_selection; belongs to this same actual
 * source owner and synchronous accepted CharacterSelect.LaunchGame visit. */
bool marvel_source_story_frontend_observe(void *,MarvelStage01Id,MarvelNYStorySelection *);
/* Called at real native CutsceneContext Tick tail, after real runner. */
bool marvel_source_story_frontend_illustration_tail(MarvelSourceStoryFrontend *,uint64_t context,uint64_t source_visit);
#endif
