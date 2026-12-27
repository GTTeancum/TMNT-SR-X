#ifndef MARVEL_STAGE01_NATIVE_MENU_OWNER_H
#define MARVEL_STAGE01_NATIVE_MENU_OWNER_H
#include "cooked_stage01_frontend_menu.h"
#include "marvel_stage01_source_players.h"
enum { MARVEL_NATIVE_MENU_NODES=128,MARVEL_NATIVE_MENU_PANELS=4 };
typedef struct MarvelNativeMenuControl {
    uint64_t id,parent,menu;
    const MarvelFrontendNode *source;
    const MarvelFrontendMenu *typed;
    size_t ordinal;
    float x,y,z;
    bool visible,live;
} MarvelNativeMenuControl;
typedef struct MarvelNativeMenuTree {
    uint64_t id,content_owner;
    const MarvelFrontendMenu *typed;
    MarvelNativeMenuControl node[MARVEL_NATIVE_MENU_NODES];
    size_t count;
    bool live,failed,source_initialized,constructing_source;
    size_t source_constructed;
} MarvelNativeMenuTree;
typedef struct MarvelNativeHeroGridItem {
    uint64_t item,bg,hero,lock;
    const MarvelStage01CharacterInfo *character;
    float x,y;
    bool disabled,hidden,locked,recommended;
} MarvelNativeHeroGridItem;
typedef struct MarvelNativeHeroGridPanel {
    uint64_t selection_control,cursor_control;
    int32_t selection;
    bool changed;
} MarvelNativeHeroGridPanel;
typedef struct MarvelNativeMenuArtOps {
    void *ctx;
    bool (*owns_loaded_menu)(void *,uint64_t content,const MarvelFrontendMenu *);
    /* Actual native source control Init, retained actual art/font/sound
     * dependency registration; preserve source children and native lease.
     * No callback success until real native resources are owned. */
    bool (*init_control_base)(void *,const MarvelNativeMenuControl *);
    /* Source virtual subtype remainder AFTER recursive child Init.
     * SubMenuControl requires actual nested loaded GameMenu instance Init. */
    bool (*init_control_derived)(void *,const MarvelNativeMenuControl *);
    bool (*owns_control)(void *,const MarvelNativeMenuControl *);
    bool (*set_control_position)(void *,const MarvelNativeMenuControl *,float,float);
    bool (*base_pressed)(void *,uint64_t selection_control,float,float);
    /* Original Game.SaveGame CharacterInfo.IsLocked source and StageData
     * recommended names. Real host save and typed stage recommendation. */
    bool (*read_locked)(void *,uint64_t save,const MarvelStage01CharacterInfo *,bool *);
    bool (*read_recommended)(void *,const MarvelStage01CharacterInfo *,bool *);
    /* Actual dynamic source AnimatedObjectControl BG/hero and optional
     * MenuTextureControl lock at derived source position. Source art keys
     * and clips resolved from retained genuine assets by native owner. */
    bool (*create_grid_item)(void *,uint64_t zone,const MarvelNativeHeroGridItem *,
        const char *anim_set,const char *shadow_clip,const char *lock_path);
    bool (*owns_grid_item)(void *,const MarvelNativeHeroGridItem *);
    /* Actual original typed-control ctor, before source GameMenu.Init. */
    bool (*construct_source_control)(void*,MarvelNativeMenuTree*,const MarvelNativeMenuControl*);
    bool (*allocate_source_identity)(void*,uint64_t*);
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
    /* Exact original GameMenu.Init #14013 tail after every actual
       root Init: current ContextManager.Singleton/EditorMode read. */
    bool (*finish_game_menu_init)(void*,const MarvelNativeMenuTree*);
#endif
} MarvelNativeMenuArtOps;
typedef struct MarvelNativeHeroGrid {
    const MarvelNativeMenuArtOps *ops;
    const MarvelSourceCharacterCatalog *catalog;
    MarvelNativeMenuTree *tree;
    uint64_t zone,save;
    MarvelNativeHeroGridItem items[MARVEL_SOURCE_MAX_CHARACTERS];
    MarvelNativeHeroGridPanel panels[MARVEL_NATIVE_MENU_PANELS];
    size_t count;
    bool live,failed;
} MarvelNativeHeroGrid;
bool marvel_native_menu_tree_construct(MarvelNativeMenuTree*,const MarvelFrontendMenu*,uint64_t,uint64_t*,const MarvelNativeMenuArtOps*);
bool marvel_native_menu_tree_source_init(MarvelNativeMenuTree*,const MarvelNativeMenuArtOps*);
bool marvel_native_menu_tree_init(MarvelNativeMenuTree *,const MarvelFrontendMenu *,uint64_t content,
    uint64_t *durable_serial,const MarvelNativeMenuArtOps *);
MarvelNativeMenuControl *marvel_native_menu_control(MarvelNativeMenuTree *,uint64_t id);
bool marvel_native_hero_grid_init(MarvelNativeHeroGrid *,MarvelNativeMenuTree *,const MarvelSourceCharacterCatalog *,
    uint64_t actual_host_save,uint64_t *durable_serial,const MarvelNativeMenuArtOps *);
bool marvel_native_hero_grid_move(MarvelNativeHeroGrid *,uint64_t selection_control,float x,float y,bool pressed,bool *changed);
bool marvel_native_hero_grid_set(MarvelNativeHeroGrid *,uint64_t selection_control,int32_t selected);
bool marvel_native_hero_grid_available(MarvelNativeHeroGrid *,uint64_t selection_control,int32_t index,bool *);
bool marvel_native_hero_grid_update_enabled(MarvelNativeHeroGrid *,const MarvelSourcePlayer *);
#endif
