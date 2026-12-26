#ifndef MARVEL_PRODUCT_EULA_POPUP_RUNTIME_H
#define MARVEL_PRODUCT_EULA_POPUP_RUNTIME_H
#include "marvel_product_popup_button_display.h"
/* Retained exact same global Popup MenuContext and Main title player.
 * Root supplies actual ContextManager fixed/modal-render/Exit machinery
 * and actual Audio/Renderer source state, never a synthetic UI. */
typedef struct MarvelProductEulaPopupRuntimeOps {
 void *ctx;
 bool (*owns_actual_popup_tick)(void*,const MarvelProductEulaPopupNative*,uint64_t,float);
 bool (*owns_actual_popup_draw)(void*,const MarvelProductEulaPopupNative*,uint64_t);
 bool (*read_actual_button_flash)(void*,uint64_t,int32_t,float*,bool*,bool*);
 bool (*read_actual_button_keep)(void*,bool*,float*,float*);
 bool (*actual_popup_sound)(void*,const MarvelProductEulaPopupNative*,const char*);
 bool (*read_actual_title_music_matches)(void*,const char*,bool*);
 /* Genuine source title Enter music inequality occurrence, if actually
  * reached. No generic replay. Absent callback fails only inequality. */
 bool (*actual_return_title_music)(void*,const MarvelProductEulaPopupNative*,const char*);
 /* Original ContextManager.Exit #20081 -> RequestFadeOut(1,Black,false)
  * + _exiting=true. Root must own actual same fader/exit lifecycle.
  * Immediate native process exit or fake completion is forbidden. */
 bool (*actual_context_exit)(void*,uint64_t context,uint64_t visit,float,const uint8_t[4],bool fade_music);
 bool (*owns_actual_context_exit)(void*,uint64_t context,uint64_t visit,float,const uint8_t[4],bool fade_music);
} MarvelProductEulaPopupRuntimeOps;
typedef struct MarvelProductEulaPopupRuntime {
 const MarvelProductEulaPopupRuntimeOps *source;
 MarvelProductEulaPopupOwner request;
 MarvelProductEulaPopupNative native;
 MarvelProductPopupButtonDisplay buttons;
 MarvelProductEulaPopupOps request_ops;
 MarvelProductEulaPopupNativeOps native_ops;
 MarvelProductPopupButtonDisplayOps button_ops;
 uint64_t last_cancel,last_refuse,title_music_serial,title_music_visit;
 bool prepared,failed,title_music_pending,title_music_claimed;
} MarvelProductEulaPopupRuntime;
bool marvel_product_eula_popup_runtime_prepare(MarvelProductEulaPopupRuntime*,const MarvelProductEulaPopupRuntimeOps*,MarvelProductNativeTitleInput*);
/* Direct FrontendFlow.show_eula_prompt source callback. */
bool marvel_product_eula_popup_runtime_show(void*,uint64_t context,uint64_t controller,const char*,const char*,const char*,const char*,uint64_t*);
bool marvel_product_eula_popup_runtime_tick(MarvelProductEulaPopupRuntime*,uint64_t,float,bool *tick_base);
bool marvel_product_eula_popup_runtime_draw(MarvelProductEulaPopupRuntime*,uint64_t);
/* Exact one-shot original StateTitleScreen Enter music on real Cancel
 * synchronous callback only if actual current source name differs. */
bool marvel_product_eula_popup_runtime_claim_title_music(MarvelProductEulaPopupRuntime*,const char*,uint64_t*);
/* Read-only actual modal source candidate; NOT an authorization to write
 * consent. Separate explicit real-user/legal and true native persistence
 * must own eventual source ConfirmEULA(32). */
typedef struct MarvelProductEulaAcceptCandidate {
 uint64_t popup,context,save,controller,visit,scan,attachment,completed_frame;
} MarvelProductEulaAcceptCandidate;
bool marvel_product_eula_popup_runtime_read_accept_candidate(const MarvelProductEulaPopupRuntime*,MarvelProductEulaAcceptCandidate*);
#endif
