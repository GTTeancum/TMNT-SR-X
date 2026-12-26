#ifndef MARVEL_PRODUCT_POPUP_BUTTON_DISPLAY_H
#define MARVEL_PRODUCT_POPUP_BUTTON_DISPLAY_H
#include "marvel_product_eula_popup_native.h"
#include "marvel_native_action_markup.h"
/* Exact original active Info/OkBack Popup ButtonDisplay on the retained
 * physical Xbox participant. No generic fallback icon, no input scan. */
typedef struct MarvelProductPopupButtonDisplayOps {
 void *ctx;
 bool (*read_actual_flash)(void*,uint64_t,int32_t,float*,bool*,bool*);
 bool (*read_actual_keep_in_view)(void*,bool*,float*,float*);
} MarvelProductPopupButtonDisplayOps;
typedef struct MarvelProductPopupButtonPlan {
 MarvelOriginalActionCombo combo[2];
 uint8_t text[2][256];
 size_t text_size[2];
 float width[2],height[2],start[2],size[2];
} MarvelProductPopupButtonPlan;
typedef struct MarvelProductPopupButtonDisplay {
 const MarvelProductPopupButtonDisplayOps *ops;
 MarvelProductEulaPopupNative *popup;
 MarvelProductPopupButtonPlan plan;
 MarvelOriginalActionMarkupOps markup;
 MarvelNativePagedFont *font;
 uint64_t controller,last_tick;
 bool prepared,laid_out;
} MarvelProductPopupButtonDisplay;
bool marvel_product_popup_button_prepare(MarvelProductPopupButtonDisplay*,const MarvelProductPopupButtonDisplayOps*,MarvelProductEulaPopupNative*);
bool marvel_product_popup_button_geometry(const MarvelCookedEngineUISettings*,const float origin[2],const float text_width[2],const float text_height[2],const MarvelOriginalActionCombo combo[2],float start[2],float size[2]);
bool marvel_product_popup_button_layout(void*,MarvelProductMenuContext*);
bool marvel_product_popup_button_tick(void*,MarvelProductMenuContext*,float);
bool marvel_product_popup_button_draw(void*,MarvelProductMenuContext*);
#endif
