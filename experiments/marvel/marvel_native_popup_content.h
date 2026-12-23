#ifndef MARVEL_NATIVE_POPUP_CONTENT_H
#define MARVEL_NATIVE_POPUP_CONTENT_H
#include "marvel_stage01_source_frontend_visual.h"
#include "marvel_native_dialog_ordinary.h"
#include "marvel_native_font_manager.h"
#include "marvel_native_ninepatch.h"
#include "marvel_original_localization.h"
typedef struct MarvelNativePopupDialog {
 const MarvelNativeMenuControl *control;
 MarvelNativeDialogOrdinary layout;
 MarvelNativeDialogOrdinaryStyle style;
 float original_box_h;
} MarvelNativePopupDialog;
typedef struct MarvelNativePopupContent {
 MarvelNativeFontManager *fonts;
 void *font_ctx;
 MarvelNativePagedFont *(*read_live_font)(void*,MarvelCookedBytes);
 bool scoped_visual_only;
 MarvelNativeMenuTextureOwner *textures;
 const MarvelControllerOriginalContent *texture_source;
 MarvelNativePopupDialog dialogs[2];
 MarvelSourcePopupVisual visual;
 bool ready;
} MarvelNativePopupContent;
/* Source retained typed Popup, real source localization owner, real native
 * font resources. Ordinary English EULA only: later authored multilingual
 * markup/Japanese wrapping requires the full original text walker. Does
 * not accept, refuse, dispatch input, or mutate actual save state. */
bool marvel_native_popup_eula_prepare(MarvelNativePopupContent*,MarvelNativeMenuTree*,MarvelNativeFontManager*,MarvelNativeMenuTextureOwner*,const MarvelControllerOriginalContent*,const MarvelOriginalLocOwner*,const MarvelOriginalLocRuntimeOps*,float rx,float ry,bool centered);
/* Scoped visual-only diagnostic using separately qualified actual live
 * source font views and actual localized strings from retained source
 * content/OS language owner. Does not certify global FontManager, actual
 * Popup.Init, legal state, or consent. */
bool marvel_native_popup_eula_visual_scope(MarvelNativePopupContent*,MarvelNativeMenuTree*,void *font_ctx,MarvelNativePagedFont *(*read_live_font)(void*,MarvelCookedBytes),MarvelNativeMenuTextureOwner*,const MarvelControllerOriginalContent*,float rx,float ry,bool centered,MarvelCookedBytes actual_title,MarvelCookedBytes actual_message,MarvelCookedBytes actual_options[2]);
bool marvel_native_popup_measure_dialog(void*,const MarvelNativeMenuControl*,MarvelCookedBytes,float,bool,MarvelSourcePopupDialogMeasure*);
bool marvel_native_popup_measure_selection(void*,const MarvelNativeMenuControl*,MarvelCookedBytes labels[2],float spacing,float*,float*);
bool marvel_native_popup_draw_text(void*,const MarvelNativeMenuControl*,float x,float y,float depth);
bool marvel_native_popup_draw_ninepatch(void*,const MarvelNativeMenuControl*,float x,float y,float depth);
/* Actual source default dynamic TextSelectionStyle #13867, Groundhog,
 * Case2, black outline, shadow (0,1), source yellow selected/unselected. */
bool marvel_native_popup_draw_label(MarvelNativePopupContent*,MarvelCookedBytes label,float x,float y,float depth,unsigned actual_alignment,bool disabled);
void marvel_native_popup_content_release(MarvelNativePopupContent*);
#endif
