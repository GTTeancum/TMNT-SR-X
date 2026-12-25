#ifndef MARVEL_PRODUCT_MENU_SELECTION_OWNER_H
#define MARVEL_PRODUCT_MENU_SELECTION_OWNER_H
#include "marvel_product_frontend_content_owner.h"
#include "marvel_product_menu_context.h"
/* Original SelectionMenuControl owns independent cursor/off-cursor/up/down
 * animators. Source Selection is visual selection only, not user acceptance. */
typedef struct MarvelProductSelectionAnimator {
 MarvelCookedBytes path,id;
 MarvelFrontendAnimLease lease;
 Animator animator;
 bool align_screen,initialized;
} MarvelProductSelectionAnimator;
typedef struct MarvelProductMenuSelectionOps {
 void *ctx;
 bool (*owns_constructor)(void*,const MarvelNativeMenuTree*,const MarvelNativeMenuControl*);
 bool (*owns_control_visit)(void*,const MarvelNativeMenuControl*,bool reset);
 const AnimMarvelMessageOps *(*animator_messages)(void*,const MarvelNativeMenuControl*,const MarvelFrontendAnimLease*,const Animator*);
 /* The real mutable Items list is owned by MainMenu/MultiDash/Popup.
  * ResetSelection's positioning uses these actual current items. */
 bool (*reset_actual_selection)(void*,const MarvelNativeMenuControl*,int32_t *actual_selection,int32_t *actual_base_position);
} MarvelProductMenuSelectionOps;
typedef struct MarvelProductMenuSelectionOwner {
 const MarvelProductMenuSelectionOps *ops;
 MarvelProductFrontendContentOwner *content;
 const MarvelNativeMenuTree *tree;
 const MarvelNativeMenuControl *control,*cursor_child;
 MarvelProductSelectionAnimator anim[4];
 float cursor_child_offset[2],cursor_icon_to_ninepatch[2];
 uint64_t cursor_child_id;
 int32_t selected,base_position;
 bool cursor_ninepatch,constructed,initialized,reset,changed,scroll_visible,failed;
} MarvelProductMenuSelectionOwner;
bool marvel_product_menu_selection_construct(MarvelProductMenuSelectionOwner*,const MarvelProductMenuSelectionOps*,MarvelProductGlobalServices*,const MarvelNativeMenuTree*,const MarvelNativeMenuControl*);
bool marvel_product_menu_selection_init(MarvelProductMenuSelectionOwner*);
bool marvel_product_menu_selection_reset(MarvelProductMenuSelectionOwner*);
bool marvel_product_menu_selection_owns(const MarvelProductMenuSelectionOwner*,bool reset);
bool marvel_product_menu_selection_tick(MarvelProductMenuSelectionOwner*,float);
#endif
