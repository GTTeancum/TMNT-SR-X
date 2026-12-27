#ifndef MARVEL_PRODUCT_CHARACTER_GRID_MOVE_H
#define MARVEL_PRODUCT_CHARACTER_GRID_MOVE_H
#include "marvel_product_character_panel_reset.h"
#include "marvel_product_character_worker_rows_scope.h"
typedef struct MarvelProductCharacterGridMove MarvelProductCharacterGridMove;
typedef enum MarvelCharacterGridMoveOccurrence {
 MARVEL_CHARACTER_GRID_CONTROLLER=1,MARVEL_CHARACTER_GRID_DIRECTION,MARVEL_CHARACTER_GRID_SELECTION_FIRST,
 MARVEL_CHARACTER_GRID_SELECTED_ITEM,MARVEL_CHARACTER_GRID_SELECTION_SECOND,MARVEL_CHARACTER_GRID_POSITION,
 MARVEL_CHARACTER_GRID_COUNT,MARVEL_CHARACTER_GRID_ITEM,MARVEL_CHARACTER_GRID_FLAGS,MARVEL_CHARACTER_GRID_MAX_DISTANCE,MARVEL_CHARACTER_GRID_DOT,
 MARVEL_CHARACTER_GRID_SET,MARVEL_CHARACTER_GRID_CHANGED,MARVEL_CHARACTER_GRID_UPDATE
} MarvelCharacterGridMoveOccurrence;
typedef struct MarvelProductCharacterGridMoveOps {
 void*ctx;
 /* Exact actual #1753 Tick after original source controller, Dash,
    DisableInput, DLC, Popup and panel.Visible gates, AFTER actual
    LB/RB palette source branch has completed. Before MenuAccept.
    The same fresh retained actual Controller frame is mandatory. */
 bool(*owns_actual_visit)(void*,const MarvelProductCharacterGridMove*);
 bool(*read_actual_controller)(void*,const MarvelProductCharacterGridMove*,uint64_t*);
 bool(*read_actual_menu_move)(void*,const MarvelProductCharacterGridMove*,uint64_t,uint64_t,bool,bool,float[2]);
 bool(*read_actual_selection)(void*,const MarvelProductCharacterGridMove*,int*);
 bool(*read_actual_selected_item)(void*,const MarvelProductCharacterGridMove*,const void**);
 bool(*read_actual_count)(void*,const MarvelProductCharacterGridMove*,size_t*);
 bool(*read_actual_item)(void*,const MarvelProductCharacterGridMove*,size_t,const void**);
 bool(*read_actual_disabled)(void*,const MarvelProductCharacterGridMove*,const void*,bool*);
 bool(*read_actual_hidden)(void*,const MarvelProductCharacterGridMove*,const void*,bool*);
 bool(*read_actual_position)(void*,const MarvelProductCharacterGridMove*,const void*,float[2]);
 bool(*read_actual_max_distance)(void*,const MarvelProductCharacterGridMove*,float*);
 bool(*read_actual_dot_restriction)(void*,const MarvelProductCharacterGridMove*,float*);
 /* Actual #14138 same populated native selector setter incl HasChanged
    and actual Cursor position from same actual selected Item. */
 bool(*set_actual_selection)(void*,const MarvelProductCharacterGridMove*,int,const void*);
 bool(*read_actual_has_changed)(void*,const MarvelProductCharacterGridMove*,bool*);
 /* Original #1753 changed tail: clear showingSelectionAnimation,
    actual #1746; only if real local Player and non-null actual
    SelectionChange, reread/invoke it then actual
    CharacterSelectMoveCursorSound(-1). No post-hoc fake cue. */
 bool(*update_actual_changed)(void*,const MarvelProductCharacterGridMove*);
} MarvelProductCharacterGridMoveOps;
struct MarvelProductCharacterGridMove {
 const MarvelProductCharacterGridMoveOps*ops;
 MarvelProductCharacterPanelReset*reset;
 MarvelProductCharacterPanelSource*panel;
 MarvelProductNativeTitleInput*title;
 const MarvelProductParisRuntimeOwner*runtime;
 uint64_t visit,outer,scan,last_visit,last_scan;
 float dt,direction[2];
 int old_selection;
 unsigned occurrence;
 bool prepared,live,changed,failed;
};
bool marvel_product_character_grid_move_prepare(MarvelProductCharacterGridMove*,MarvelProductCharacterPanelReset*,MarvelProductNativeTitleInput*,const MarvelProductCharacterGridMoveOps*);
bool marvel_product_character_grid_move_tick(MarvelProductCharacterGridMove*,MarvelProductCharacterPanelSource*,uint64_t,float);
bool marvel_product_character_grid_move_owns_occurrence(const MarvelProductCharacterGridMove*,MarvelCharacterGridMoveOccurrence);
#endif
