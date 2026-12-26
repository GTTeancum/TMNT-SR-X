#ifndef MARVEL_PRODUCT_EULA_POPUP_NATIVE_H
#define MARVEL_PRODUCT_EULA_POPUP_NATIVE_H
#include "marvel_product_eula_popup_owner.h"
typedef struct MarvelProductEulaPopupNative MarvelProductEulaPopupNative;
typedef struct MarvelProductEulaPopupNativeOps {
 void *ctx;
 bool (*owns_actual_popup_tick)(void*,const MarvelProductEulaPopupNative*,uint64_t,float);
 bool (*owns_actual_popup_draw)(void*,const MarvelProductEulaPopupNative*,uint64_t);
 /* Existing original source ButtonDisplay active-mask layout / tick / draw.
  * Exact popup prompts 1|32 only; no fallback generic icon. */
 bool (*button_layout)(void*,MarvelProductMenuContext*);
 bool (*button_tick)(void*,MarvelProductMenuContext*,float);
 bool (*button_draw)(void*,MarvelProductMenuContext*);
 /* Original MenuMoveCursor/Confirm/Cancel actual sound occurrence. */
 bool (*source_menu_sound)(void*,const MarvelProductEulaPopupNative*,const char*);
} MarvelProductEulaPopupNativeOps;
typedef struct MarvelProductPopupItem {
 uint64_t id;
 const char *loc_id;
 MarvelCookedBytes localized;
 float x,y;
 int32_t width,height;
} MarvelProductPopupItem;
struct MarvelProductEulaPopupNative {
 const MarvelProductEulaPopupNativeOps *ops;
 MarvelProductEulaPopupOwner *request;
 MarvelProductNativeOverlayBoot *root;
 MarvelNativeMenuControl *shade,*warn,*info,*title,*body,*selection,*cursor;
 MarvelProductMenuSelectionOwner *selection_owner;
 MarvelProductPopupItem items[2];
 uint64_t receipt,last_tick,last_draw,last_draw_visit,result_visit,result_scan,result_attachment;
 unsigned result,selected;
 float spacing;
 bool result_pending,prepared,ready,failed;
};
typedef struct MarvelProductEulaGeometry {float wx,wy,bx,by,ty,sx,sy,spacing;int32_t width,height,body_height;} MarvelProductEulaGeometry;
bool marvel_product_eula_popup_native_geometry(float,float,float,float,float,float,float,float,int32_t,int32_t,float,int32_t,MarvelProductEulaGeometry*);
bool marvel_product_eula_popup_native_prepare(MarvelProductEulaPopupNative*,const MarvelProductEulaPopupNativeOps*,MarvelProductEulaPopupOwner*);
bool marvel_product_eula_popup_native_layout(void*,MarvelProductEulaPopupOwner*,uint64_t*);
bool marvel_product_eula_popup_native_owns(void*,const MarvelProductEulaPopupOwner*,uint64_t);
bool marvel_product_eula_popup_native_draw(MarvelProductEulaPopupNative*,uint64_t);
bool marvel_product_eula_popup_native_tick(MarvelProductEulaPopupNative*,uint64_t,float);
/* Read actual result receipt only. No consent or file writes in this module.
 * A genuine Accept32 requires separate explicit user legal and persistence
 * authority; do not dispatch the receipt from automated fixtures. */
bool marvel_product_eula_popup_native_result(const MarvelProductEulaPopupNative*,uint64_t,unsigned*,uint64_t*,uint64_t*);
#endif
