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
 bool (*begin_actual_source_control)(void*,const MarvelNativeMenuControl*,bool constructor);
 bool (*end_actual_source_control)(void*,const MarvelNativeMenuControl*,bool constructor);
 bool (*construct_actual_control)(void*,MarvelNativeMenuTree*,const MarvelNativeMenuControl*);
 bool (*init_actual_base)(void*,const MarvelNativeMenuControl*);
 bool (*owns_actual_base)(void*,const MarvelNativeMenuControl*);
 bool (*init_actual_subtype)(void*,const MarvelNativeMenuControl*);
 bool (*owns_actual_subtype)(void*,const MarvelNativeMenuControl*);
 bool (*tick_actual_subtype)(void*,const MarvelNativeMenuControl*,float);
 bool (*reset_actual_subtype)(void*,const MarvelNativeMenuControl*);
 bool (*set_actual_position)(void*,const MarvelNativeMenuControl*,float,float);
 const AnimMarvelMessageOps *(*actual_animator_messages)(void*,const MarvelFrontendAnimLease*,const Animator*);
 /* Exact renderer/submenu/selection/box/control ownership. */
 const MarvelFrontendPresenterOps *draw;
 const MarvelNativeFrontendTextOps *text;
 bool (*allocate_source_identity)(void*,uint64_t*);
} MarvelProductMenuPresenterOps;
typedef struct MarvelProductSavingAnimRoute {
 void *ctx;
 bool(*acquire)(void*,MarvelCookedBytes,MarvelCookedBytes,int32_t,MarvelFrontendAnimLease*);
 bool(*owns)(void*,MarvelCookedBytes,const MarvelFrontendAnimLease*);
 bool(*release)(void*,const MarvelFrontendAnimLease*);
 bool(*clip)(void*,const MarvelFrontendAnimLease*,unsigned);
} MarvelProductSavingAnimRoute;
typedef struct MarvelProductMenuPresenterOwner{
 const MarvelProductMenuPresenterOps *ops;
 MarvelProductFrontendContentOwner *content;
 MarvelNativeMenuTree *tree;
 MarvelNativeMenuArtOps art;
 MarvelFrontendPresenterOps presenter_ops;
 MarvelFrontendPresenter presenter;
 bool constructed[MARVEL_NATIVE_MENU_NODES],base[MARVEL_NATIVE_MENU_NODES],derived[MARVEL_NATIVE_MENU_NODES];
 unsigned reset_visits[MARVEL_NATIVE_MENU_NODES],reset_trace,reset_ordinal;
 const MarvelProductSavingAnimRoute *saving_route;
 bool prepared,failed,ready;
} MarvelProductMenuPresenterOwner;
bool marvel_product_menu_presenter_prepare(MarvelProductMenuPresenterOwner*,const MarvelProductMenuPresenterOps*,MarvelProductFrontendContentOwner*,MarvelNativeMenuTree*);
bool marvel_product_menu_presenter_bind_saving_route(MarvelProductMenuPresenterOwner*,const MarvelProductSavingAnimRoute*);
bool marvel_product_menu_presenter_finish(MarvelProductMenuPresenterOwner*);
bool marvel_product_menu_presenter_reset_control(MarvelProductMenuPresenterOwner*,const MarvelNativeMenuControl*);
bool marvel_product_menu_presenter_draw(MarvelProductMenuPresenterOwner*,float,float);
bool marvel_product_menu_presenter_tick(MarvelProductMenuPresenterOwner*,float);
#endif
