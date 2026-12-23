#ifndef MARVEL_STAGE01_SOURCE_FRONTEND_VISUAL_H
#define MARVEL_STAGE01_SOURCE_FRONTEND_VISUAL_H
#include "marvel_stage01_native_menu_owner.h"
/* Retained dynamic source UI state on actual native control occurrence.
 * Scope is source title view and two-option original Popup PreparePopup.
 * No source consent, input injection, or game context entry here. */
typedef struct MarvelSourceFrontendVisualOverride {
    uint64_t control;
    MarvelCookedBytes text_override,loc_id;
    uint32_t color,outline;
    float box_width,box_height,selection_offset_x,selection_offset_y;
    bool has_text,has_loc,has_color,has_outline,has_box,has_selection_offset;
} MarvelSourceFrontendVisualOverride;
typedef struct MarvelSourceFrontendTitle {
    MarvelNativeMenuTree *tree;
    MarvelSourceFrontendVisualOverride press,version,fade;
    float elapsed;
    bool ready,failed;
} MarvelSourceFrontendTitle;
/* Called on actual retained source MainMenu tree, using source version
 * from original executable assembly metadata owner. Scoped diagnostic may
 * invoke visual-only source projection without claiming full Init/audio. */
bool marvel_source_frontend_title_visual(MarvelSourceFrontendTitle *,MarvelNativeMenuTree *,MarvelCookedBytes actual_assembly_version);
bool marvel_source_frontend_title_pressed(MarvelSourceFrontendTitle *);
bool marvel_source_frontend_title_tick(MarvelSourceFrontendTitle *,float dt);
const MarvelSourceFrontendVisualOverride *marvel_source_frontend_title_override(const MarvelSourceFrontendTitle *,uint64_t control);

typedef struct MarvelSourcePopupDialogMeasure {
    float actual_box_width,selection_height,position_x,text_offset_y;
    size_t lines;
} MarvelSourcePopupDialogMeasure;
typedef struct MarvelSourcePopupVisualOps {
    void *ctx;
    /* Original Dialog.Play source localized actual text + GoToEndOfBlock
     * and true GetSelectionZone after native source font wrapping.
     * Requested width is authored original Dialog.BoxSize or original
     * second 264-wide reflow when first line count>=5. */
    bool (*measure_dialog)(void *,const MarvelNativeMenuControl *,MarvelCookedBytes text,
        float requested_width,bool centered,MarvelSourcePopupDialogMeasure *);
    /* Actual two source TextSelectionItems Groundhog Case2, Selection
     * width/height plus child cursor selection zone, not text height guess. */
    bool (*measure_selection)(void *,const MarvelNativeMenuControl *,MarvelCookedBytes labels[2],
        float spacing,float *selection_height,float *max_child_height);
} MarvelSourcePopupVisualOps;
typedef struct MarvelSourcePopupVisual {
    MarvelNativeMenuTree *tree;
    MarvelSourceFrontendVisualOverride box,title,dialog,selection;
    MarvelCookedBytes options[2];
    uint64_t selected_control;
    unsigned selected;
    bool visible,warning,ready,failed;
} MarvelSourcePopupVisual;
/* Actual original Popup #9818/#9828, two source options, exact source
 * retained initial authored coords and measured native source content.
 * Use real localized text strings (not hardcoded translations). */
bool marvel_source_popup_visual_prepare(MarvelSourcePopupVisual *,MarvelNativeMenuTree *,
    const MarvelSourcePopupVisualOps *,float resolution_x,float resolution_y,bool warning,bool centered,
    MarvelCookedBytes title,MarvelCookedBytes message,MarvelCookedBytes options[2]);
const MarvelSourceFrontendVisualOverride *marvel_source_popup_override(const MarvelSourcePopupVisual *,uint64_t);
#endif
