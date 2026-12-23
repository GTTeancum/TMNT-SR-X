#ifndef MARVEL_STAGE01_SOURCE_MENU_H
#define MARVEL_STAGE01_SOURCE_MENU_H
#include "cooked_player_input_catalog.h"
#include "marvel_stage01_source_players.h"

enum { MARVEL_SOURCE_MENU_ACTIONS=32,MARVEL_SOURCE_MENU_INPUTS=128,MARVEL_SOURCE_MENU_DIRECTIONS=4 };
typedef struct MarvelSourceMenuAction {
    MarvelCookedPlayerInputAction base;
    bool held;
    float initial_delay,repeat_delay;
} MarvelSourceMenuAction;
typedef struct MarvelSourceMenuCatalog {
    MarvelCookedBytes source;
    MarvelSourceMenuAction actions[MARVEL_SOURCE_MENU_ACTIONS];
    MarvelCookedPlayerInputData inputs[MARVEL_SOURCE_MENU_INPUTS];
    MarvelCookedPlayerInputDirection directions[MARVEL_SOURCE_MENU_DIRECTIONS];
    size_t action_count,input_count,direction_count;
} MarvelSourceMenuCatalog;
bool marvel_source_menu_catalog_read(MarvelCookedBytes,MarvelSourceMenuCatalog *,size_t *failed_offset);
const MarvelSourceMenuAction *marvel_source_menu_action(const MarvelSourceMenuCatalog *,const char *name);
typedef struct MarvelSourceMenuButtonSample {
    uint64_t visit,controller,attachment_generation,scan_epoch;
    uint32_t previous,current; /* actual accepted native InputManager stores */
    bool connected,previous_connected,swap_accept_cancel;
} MarvelSourceMenuButtonSample;
typedef struct MarvelSourceMenuInputOps {
    void *ctx;
    /* Actual global effective action set and controller, exact ActionID
     * ref property at reached original MenuController getter. */
    bool (*owns_actual_action)(void *,uint64_t,const MarvelSourceMenuCatalog *,const MarvelSourceMenuAction *);
    /* Actual IsJustTriggered WasJustReset / prioritized-action branch
     * and original GetInputs selected list. This supports authored list
     * only. No inferred native remap, family or suppressed action. */
    bool (*read_action_gate)(void *,uint64_t,const MarvelSourceMenuAction *,
        bool *was_reset,bool *prioritized_triggered,const MarvelCookedPlayerInputData **,size_t *);
    bool (*read_actual_xbox_sample)(void *,uint64_t,MarvelSourceMenuButtonSample *);
    /* Actual ParisButtonToFNAButton mapping from normal Xbox source family
     * code to native raw key bit. Never cast original source enum. */
    bool (*xbox_button_mask)(void *,uint64_t,int32_t source_button,uint32_t *);
    bool (*axis_just_triggered)(void *,uint64_t,const MarvelSourceMenuButtonSample *,int32_t,float,bool *);
} MarvelSourceMenuInputOps;
/* InputAction::IsJustTriggered source #11788. Held action wrapper
 * #11839 actual timer logic supplied only by its real action ID owner. */
bool marvel_source_menu_just_triggered(const MarvelSourceMenuCatalog *,const MarvelSourceMenuInputOps *,
    uint64_t controller,const char *action,MarvelSourceMenuButtonSample *,bool *);
typedef struct MarvelSourceMenuRepeat {
    float timer;
    bool active;
} MarvelSourceMenuRepeat;
/* Original InputActionIDBase.IsJustTriggered held timer branch #11839;
 * actual ticking/invalidating owner controls lifetime and elapsed time. */
bool marvel_source_menu_repeat_trigger(const MarvelSourceMenuAction *,MarvelSourceMenuRepeat *,bool just,bool *out);
#endif
