#ifndef MARVEL_STAGE01_NATIVE_FRONTEND_PRESENTER_H
#define MARVEL_STAGE01_NATIVE_FRONTEND_PRESENTER_H
#include "marvel_stage01_native_menu_owner.h"
#include "anim.h"
typedef struct MarvelFrontendAnimLease {
    uint64_t resource,lease,source_generation;
    AnimSet *view;
    unsigned texture_variant,palette;
} MarvelFrontendAnimLease;
typedef struct MarvelFrontendPresenterOps {
    void *ctx;
    /* Actual source typed Animator2dData and exact converted native set
     * receipt/texture variant/palette, independent resource identity. */
    bool (*acquire_animation)(void *,MarvelCookedBytes source_key,MarvelCookedBytes texture_id,
        int32_t source_palette,MarvelFrontendAnimLease *);
    bool (*owns_animation)(void *,MarvelCookedBytes source_key,const MarvelFrontendAnimLease *);
    bool (*release_animation)(void *,const MarvelFrontendAnimLease *);
    bool (*resolve_depth)(void *,MarvelCookedBytes source_render_priority,float *);
    /* Actual live original MenuObject subtype owners; not generic stock
     * text/texture substitutes. Text gets full typed data and source native
     * paged font/localization/controller owner. Nested SubMenu actual
     * retained GameMenu instance independently renders. */
    bool (*draw_text)(void *,const MarvelNativeMenuControl *,float,float,float);
    bool (*draw_ninepatch)(void *,const MarvelNativeMenuControl *,float,float,float);
    bool (*draw_selection)(void *,const MarvelNativeMenuControl *,float,float,float);
    bool (*draw_submenu)(void *,const MarvelNativeMenuControl *,float,float,float);
    bool (*tick_submenu)(void *,const MarvelNativeMenuControl *,float);
    /* Original ColoredBoxControl.OverrideColor runtime and outline. */
    bool (*read_box_rgba)(void *,const MarvelNativeMenuControl *,uint32_t *fill,uint32_t *outline);
    bool (*draw_render_step)(void *,const MarvelNativeMenuControl *,float,float,float);
    /* Actual source MenuObject.Render scoped inherited force-color and
     * flashing settings, no hidden control side effects. */
    bool (*render_children_scope)(void *,const MarvelNativeMenuControl *,bool enter);
} MarvelFrontendPresenterOps;
typedef struct MarvelFrontendPresentedControl {
    const MarvelNativeMenuControl *node;
    MarvelCookedBytes source_anim;
    MarvelFrontendAnimLease animation;
    Animator animator;
    float scale;
    uint32_t color;
    bool flip,animated,ready;
} MarvelFrontendPresentedControl;
typedef struct MarvelFrontendPresenter {
    const MarvelFrontendPresenterOps *ops;
    MarvelNativeMenuTree *tree;
    MarvelFrontendPresentedControl nodes[MARVEL_NATIVE_MENU_NODES];
    bool ready,failed;
} MarvelFrontendPresenter;
bool marvel_frontend_presenter_bind(MarvelFrontendPresenter *,MarvelNativeMenuTree *,const MarvelFrontendPresenterOps *);
bool marvel_frontend_presenter_play(MarvelFrontendPresenter *,uint64_t control,MarvelCookedBytes clip);
bool marvel_frontend_presenter_change_animation(MarvelFrontendPresenter *,uint64_t control,MarvelCookedBytes original_key,
    MarvelCookedBytes texture_id,int32_t palette,MarvelCookedBytes clip);
bool marvel_frontend_presenter_tick(MarvelFrontendPresenter *,float source_dt);
bool marvel_frontend_presenter_draw(MarvelFrontendPresenter *,float source_offset_x,float source_offset_y);
#endif
