#ifndef MARVEL_STAGE01_POPUP_SELECTION_GEOMETRY_H
#define MARVEL_STAGE01_POPUP_SELECTION_GEOMETRY_H
#include "marvel_stage01_source_frontend_visual.h"
typedef struct MarvelSourcePopupSelectionMeasure {float width,height;} MarvelSourcePopupSelectionMeasure;
typedef struct MarvelSourcePopupSelectionGeometry {
    float label_x[2],label_y[2];
    int32_t zone[2][4];
    float cursor_x,cursor_y,arrow_x,arrow_y;
    int32_t cursor_size[4];
    MarvelCookedBytes cursor_texture,arrow_animation,arrow_clip;
    uint32_t cursor_left,cursor_right,cursor_top,cursor_bottom,arrow_color;
    bool stretch_middle,draw_arrow_over,visible;
} MarvelSourcePopupSelectionGeometry;
/* Actual source two-option Popup source ResetSelection + RefreshPositioning
 * (#15435/#15442), TextSelectionItem.GetSelectionZone (#15074), native actual
 * measured font from false/unselected source style, cached authored child
 * offset (#15410) and UpdateCursorPosition (#15437). */
bool marvel_source_popup_selection_geometry(const MarvelSourcePopupVisual *,
    const MarvelSourcePopupSelectionMeasure measured[2],bool actual_focused,MarvelSourcePopupSelectionGeometry *);
#endif
