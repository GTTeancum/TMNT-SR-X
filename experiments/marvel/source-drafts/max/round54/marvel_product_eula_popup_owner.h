#ifndef MARVEL_PRODUCT_EULA_POPUP_OWNER_H
#define MARVEL_PRODUCT_EULA_POPUP_OWNER_H
#include "marvel_product_native_title_input.h"
/* Actual original Popup.Show #9827 from Main.WaitSave #1875 only.
 * Shall not be prepared from an isolated Popup visual or test input. */
typedef struct MarvelProductEulaPopupOwner MarvelProductEulaPopupOwner;
typedef struct MarvelProductEulaPopupOps {
 void *ctx;
 /* Actual retained Popup.PreparePopup #9828: same pre-existing source
  * Popup MenuContext/tree, two real TextSelectionItem objects, source
  * Dialog.Play/GoToEnd, exact original geometry/styling/ResetSelection,
  * Controller, ButtonDisplay, PauseCurrentContext. */
 bool (*prepare_actual_popup)(void*,MarvelProductEulaPopupOwner*,uint64_t*);
 bool (*owns_actual_popup)(void*,const MarvelProductEulaPopupOwner*,uint64_t);
 /* Actual Popup.Accept/Cancel virtual occurrence and real input proof.
  * Nonaccept result1/8 only; result32 intentionally unsupported here. */
 bool (*owns_actual_nonaccept)(void*,const MarvelProductEulaPopupOwner*,uint64_t,unsigned);
 bool (*actual_refuse_exit_black)(void*,const MarvelProductEulaPopupOwner*,uint64_t);
 bool (*actual_cancel_return_title_delay)(void*,const MarvelProductEulaPopupOwner*,uint64_t);
 bool (*actual_dequeue_and_reset_action)(void*,const MarvelProductEulaPopupOwner*,uint64_t,unsigned);
} MarvelProductEulaPopupOps;
struct MarvelProductEulaPopupOwner {
 const MarvelProductEulaPopupOps *ops;
 MarvelProductNativeTitleInput *title;
 MarvelProductNativeOverlayMenu *popup;
 MarvelProductMenuContext *menu;
 MarvelCookedBytes localized_title,localized_message;
 const char *option_loc[2];
 uint64_t id,main_context,controller,save,show_visit,prepare_receipt;
 /* Exact original #1875 authored args: High/Info/OkBack;
  * tickBaseContext=false, customPrompt=null, playWarningSound=false,
  * centeredText=true. Original two option LocID instances. */
 unsigned priority,type,input_type;
 bool tick_base_context,play_warning_sound,centered_text,prepared,queued,visible,failed;
};
bool marvel_product_eula_popup_prepare(MarvelProductEulaPopupOwner*,const MarvelProductEulaPopupOps*,MarvelProductNativeTitleInput*);
bool marvel_product_eula_popup_show(void*,uint64_t,uint64_t,const char*,const char*,const char*,const char*,uint64_t*);
bool marvel_product_eula_popup_owns(const MarvelProductEulaPopupOwner*);
bool marvel_product_eula_popup_supports_nonaccept(unsigned);
bool marvel_product_eula_popup_nonaccept(MarvelProductEulaPopupOwner*,uint64_t,unsigned);
#endif
