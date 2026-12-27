#ifndef MARVEL_STAGE01_XBOX_MENU_INPUT_H
#define MARVEL_STAGE01_XBOX_MENU_INPUT_H
#include "marvel_stage01_source_menu.h"
#include "tmnx-original-pad.h"
typedef struct MarvelXboxMenuVisit {
    uint64_t visit,controller,source_context,attachment_generation;
    unsigned native_seat;
    bool swap_accept_cancel;
    uint64_t source_player_manager;
} MarvelXboxMenuVisit;
typedef struct MarvelXboxMenuSourceOps {
    void *ctx;
    /* Actual live original MenuController registry and effective settings.
     * Exact source ContextManager visit, never a guessed seat/controller. */
    bool (*read_live_visit)(void *,uint64_t controller,MarvelXboxMenuVisit *);
    bool (*owns_action)(void *,const MarvelXboxMenuVisit *,const MarvelSourceMenuCatalog *,const MarvelSourceMenuAction *);
    /* Original WasJustReset/prioritized branches and effective GetInputs. */
    bool (*read_gate)(void *,const MarvelXboxMenuVisit *,const MarvelSourceMenuAction *,
        bool *,bool *,const MarvelCookedPlayerInputData **,size_t *);
    /* Original FNA digitalized trigger/stick-button semantics and axis
     * deadzone/direction state. Receives exact raw accepted SDL states. */
    bool (*virtual_buttons)(void *,const MarvelXboxMenuVisit *,const TmnxOriginalPadRaw *,
        bool connected,uint32_t *source_mask); /* bits 15..24: trigger L/R, left/right stick U/D/L/R */
    bool (*axis_just)(void *,const MarvelXboxMenuVisit *,const TmnxOriginalPadSample *,int32_t,float,bool *);
    bool (*owns_player_tick_visit)(void *,const MarvelXboxMenuVisit *);
} MarvelXboxMenuSourceOps;
typedef struct MarvelXboxMenuInputOwner {
    const MarvelXboxMenuSourceOps *source;
    const MarvelSourceMenuCatalog *catalog;
    MarvelSourceMenuInputOps menu;
    MarvelXboxMenuVisit active;
    TmnxOriginalPadSample raw;
    MarvelSourceMenuButtonSample sample;
    bool live,failed;
} MarvelXboxMenuInputOwner;
/* Called after actual platform hidScanInput during actual source MenuContext
 * tick. Does not scan, set keys, inject presses, allocate participants or
 * accept/confirm a character; one actual registered visit per native scan. */
bool marvel_stage01_xbox_menu_input_begin(MarvelXboxMenuInputOwner *,const MarvelXboxMenuSourceOps *,
    const MarvelSourceMenuCatalog *,uint64_t actual_controller);
void marvel_stage01_xbox_menu_input_retire(MarvelXboxMenuInputOwner *);
/* Native Xbox family0 FNA state contract: actual original GetState
 * overload mode2 Circular and Paris source #12052/54/55. The FNA public
 * implementation is used as dependency reference, not claimed byte-for-
 * byte original proprietary runtime identity. Hook into sourceOps above. */
/* Actual #11791 normal source Menu GetValue (whole-action button bool per
 * source0 row, absolute axis value sum, clamp). Current effective action
 * list, held timers, current source context and reset/priority owner still
 * authoritative. Callback for MarvelSourceControllerOps. */
bool marvel_stage01_xbox_menu_held_value(void *,const MarvelXboxMenuInputOwner *,
    const MarvelSourceMenuAction *,bool just,float *);
bool marvel_stage01_xbox_fna_virtual_buttons(void *,const MarvelXboxMenuVisit *,
    const TmnxOriginalPadRaw *,bool,uint32_t *);
bool marvel_stage01_xbox_fna_axis_just(void *,const MarvelXboxMenuVisit *,
    const TmnxOriginalPadSample *,int32_t,float,bool *);
#endif
