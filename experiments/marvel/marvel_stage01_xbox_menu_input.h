#ifndef MARVEL_STAGE01_XBOX_MENU_INPUT_H
#define MARVEL_STAGE01_XBOX_MENU_INPUT_H
#include "marvel_stage01_source_menu.h"
#include "tmnx-original-pad.h"
typedef struct MarvelXboxMenuVisit {
    uint64_t visit,controller,source_context,attachment_generation;
    unsigned native_seat;
    bool swap_accept_cancel;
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
#endif
