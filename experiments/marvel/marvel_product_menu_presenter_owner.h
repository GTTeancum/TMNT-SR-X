#ifndef MARVEL_PRODUCT_MENU_PRESENTER_OWNER_H
#define MARVEL_PRODUCT_MENU_PRESENTER_OWNER_H
#include "marvel_stage01_native_frontend_presenter.h"
#include "marvel_product_frontend_content_owner.h"
#include "marvel_native_frontend_text.h"
/* Product-only ordered source control owner; source GameMenu.Init and
 * MenuContext.Reset drive actual resources. No diagnostic visual adoption. */
typedef struct MarvelProductMenuPresenterOps{
 void *ctx;
 bool (*owns_actual_loaded_menu)(void*,uint64_t,const MarvelFrontendMenu*);
 bool (*init_actual_base)(void*,const MarvelNativeMenuControl*);
 bool (*owns_actual_base)(void*,const MarvelNativeMenuControl*);
 bool (*init_actual_subtype)(void*,const MarvelNativeMenuControl*);
 bool (*owns_actual_subtype)(void*,const MarvelNativeMenuControl*);
 bool (*reset_actual_subtype)(void*,const MarvelNativeMenuControl*);
 bool (*set_actual_position)(void*,const MarvelNativeMenuControl*,float,float);
 const AnimMarvelMessageOps *(*actual_animator_messages)(void*,const MarvelFrontendAnimLease*,const Animator*);
 /* Exact renderer/submenu/selection/box/control ownership. */
 const MarvelFrontendPresenterOps *draw;
 const MarvelNativeFrontendTextOps *text;
} MarvelProductMenuPresenterOps;
typedef struct MarvelProductMenuPresenterOwner{
 const MarvelProductMenuPresenterOps *ops;
 MarvelProductFrontendContentOwner *content;
 MarvelNativeMenuTree *tree;
 MarvelNativeMenuArtOps art;
 MarvelFrontendPresenterOps presenter_ops;
 MarvelFrontendPresenter presenter;
 bool base[MARVEL_NATIVE_MENU_NODES],derived[MARVEL_NATIVE_MENU_NODES];
 unsigned reset_visits[MARVEL_NATIVE_MENU_NODES];
 bool prepared,failed,ready;
} MarvelProductMenuPresenterOwner;
bool marvel_product_menu_presenter_prepare(MarvelProductMenuPresenterOwner*,const MarvelProductMenuPresenterOps*,MarvelProductFrontendContentOwner*,MarvelNativeMenuTree*);
bool marvel_product_menu_presenter_finish(MarvelProductMenuPresenterOwner*);
bool marvel_product_menu_presenter_reset_control(MarvelProductMenuPresenterOwner*,const MarvelNativeMenuControl*);
bool marvel_product_menu_presenter_draw(MarvelProductMenuPresenterOwner*,float,float);
bool marvel_product_menu_presenter_tick(MarvelProductMenuPresenterOwner*,float);
#endif
