#ifndef MARVEL_STAGE01_FRONTEND_SCOPE_DISPLAY_H
#define MARVEL_STAGE01_FRONTEND_SCOPE_DISPLAY_H
#include "marvel_stage01_frontend_render_scope.h"
#include "marvel_stage01_source_hero_grid_scope.h"
#include "marvel_stage01_source_default_menu_visual.h"
#include "marvel_stage01_native_hero_grid_art.h"
#include "marvel_frontend_retained_anim_owner.h"
#include "marvel_native_frontend_text.h"
/* Real original scoped visual view over retained source trees. No player
 * input, actual menu context navigation, legal/save acceptance or gameplay. */
struct MarvelFrontendScopeDisplay;
typedef struct MarvelFrontendScopeDisplayResources {
    void *ctx;
    MarvelFrontendRetainedAnimOwner *animations;
    MarvelCookedBytes original_priorities;
    bool (*owns_original_priorities)(void *,MarvelCookedBytes);
    MarvelNativePagedFont *(*read_font)(void *,MarvelCookedBytes);
    bool (*read_localized)(void *,MarvelCookedBytes,MarvelCookedBytes *);
    bool (*resolve_color)(void *,MarvelCookedBytes,uint32_t *);
    MarvelNativeMenuTextureOwner *menu_textures;
    const MarvelControllerOriginalContent *texture_source;
    const MarvelNativeControllerOwner *controller;
    const MarvelControllerOriginalContent *controller_source;
    bool (*keep_source_button_in_view)(void *,bool *,float *,float *);
    float game_width,game_height,button_text_offset[2],button_offset_y;
    bool button_vertical_center,source_button_settings_ready,source_original_alpha_blend;
    bool (*draw_source_line)(void *,float,float,float,float,unsigned,uint32_t,float);
} MarvelFrontendScopeDisplayResources;
typedef struct MarvelFrontendScopeDisplaySlot {
    struct MarvelFrontendScopeDisplay *owner;
    MarvelFrontendRenderScope *scope;
    MarvelFrontendPresenter presenter;
    MarvelFrontendPresenterOps presenter_ops;
    MarvelNativeFrontendTextOps text_ops;
    float offset_x,offset_y;
    unsigned depth;
    bool ready;
} MarvelFrontendScopeDisplaySlot;
typedef struct MarvelFrontendScopeDisplay {
    const MarvelFrontendScopeDisplayResources *resources;
    MarvelFrontendScopeDisplaySlot root,panels[4];
    MarvelSourceDefaultMenuVisual *default_visual;
    MarvelSourceHeroGridScope *grid_scope;
    MarvelOriginalActionMarkupOps markup;
    MarvelNativeMenuArtOps grid_ops;
    MarvelNativeHeroGrid grid;
    MarvelNativeHeroGridArtOwner grid_art;
    unsigned panel_count;
    size_t drawn_lines,drawn_text,drawn_animated,drawn_panels;
    bool ready,failed;
} MarvelFrontendScopeDisplay;
/* Before caller's actual native frame: source scope root already projected.
 * Mission accepts no panels/grid/controller. Character scope requires all
 * active nested source panels and actual disconnected default display
 * controller plus independent actual source character grid projection. */
bool marvel_frontend_scope_display_prepare(MarvelFrontendScopeDisplay *,
    const MarvelFrontendScopeDisplayResources *,MarvelFrontendRenderScope *,
    MarvelFrontendRenderScope *const panels[4],MarvelSourceDefaultMenuVisual *,
    MarvelSourceHeroGridScope *,uint64_t *serial);
bool marvel_frontend_scope_display_tick(MarvelFrontendScopeDisplay *,float source_dt);
bool marvel_frontend_scope_display_draw(MarvelFrontendScopeDisplay *);
bool marvel_frontend_scope_display_release(MarvelFrontendScopeDisplay *);
#endif
