#ifndef MARVEL_PRODUCT_POSTBOOT_CHARACTER_PANELS_H
#define MARVEL_PRODUCT_POSTBOOT_CHARACTER_PANELS_H
#include "marvel_product_postboot_frontend.h"
#include "marvel_product_frontend_disc_provider.h"
/* Original CharacterSelect authored four SubMenu controls retain four
 * separate forced-load GameMenu objects. Native storage is per object;
 * source art/leases and SetMenuPath assignment are real provider calls. */
typedef struct MarvelProductCharacterPanelMenu {
 const MarvelNativeMenuControl *parent;
 uint64_t content;
 MarvelFrontendMenu typed;
 MarvelFrontendNode nodes[18];
 MarvelFrontendField fields[150];
 MarvelNativeMenuTree tree;
 const MarvelNativeMenuArtOps *art;
 bool constructed,initialized;
 unsigned resets;
} MarvelProductCharacterPanelMenu;
typedef struct MarvelProductPostbootCharacterPanels MarvelProductPostbootCharacterPanels;
typedef struct MarvelProductCharacterPanelOps {
 void *ctx;
 /* Source setters are actually reached during Read, original nonempty path
    and actual ContextManager.Serializing=false. No guessed branch. */
 bool (*owns_actual_set_menu_path)(void*,const MarvelProductPostbootCharacterPanels*,const MarvelNativeMenuControl*);
 const MarvelNativeMenuArtOps *(*actual_art)(void*,MarvelProductPostbootCharacterPanels*,MarvelProductCharacterPanelMenu*);
 bool (*assign_actual_submenu)(void*,const MarvelNativeMenuControl*,MarvelNativeMenuTree*);
 bool (*owns_actual_submenu)(void*,const MarvelNativeMenuControl*,const MarvelNativeMenuTree*);
 /* Actual #14408/#14409 derived visits after inherited source base. */
 bool (*owns_actual_init_visit)(void*,const MarvelNativeMenuControl*);
 bool (*owns_actual_reset_visit)(void*,const MarvelNativeMenuControl*);
 bool (*reset_actual_nested_menu)(void*,MarvelProductCharacterPanelMenu*);
} MarvelProductCharacterPanelOps;
struct MarvelProductPostbootCharacterPanels {
 MarvelProductPostbootFrontend *owner;
 MarvelProductFrontendDiscProvider *disc;
 const MarvelProductCharacterPanelOps *ops;
 MarvelProductCharacterPanelMenu panel[4];
 size_t count,initializations,resets;
 bool prepared,failed;
};
bool marvel_product_postboot_character_panels_prepare(MarvelProductPostbootCharacterPanels*,MarvelProductPostbootFrontend*,MarvelProductFrontendDiscProvider*,const MarvelProductCharacterPanelOps*);
/* Native root control constructor's actual source SubMenu setter callback. */
bool marvel_product_postboot_character_panel_construct(MarvelProductPostbootCharacterPanels*,const MarvelNativeMenuControl*);
/* Independent exact source callback for R62 nested setter authentication. */
bool marvel_product_postboot_character_panel_owns_nested_visit(void*,const MarvelProductPostbootFrontend*,const void*,MarvelCookedBytes);
bool marvel_product_postboot_character_panel_init(MarvelProductPostbootCharacterPanels*,const MarvelNativeMenuControl*);
bool marvel_product_postboot_character_panel_reset(MarvelProductPostbootCharacterPanels*,const MarvelNativeMenuControl*);
bool marvel_product_postboot_character_panels_owns(const MarvelProductPostbootCharacterPanels*,bool initialized,bool reset);
#endif
