#ifndef MARVEL_STAGE01_POPUP_NATIVE_DRAW_H
#define MARVEL_STAGE01_POPUP_NATIVE_DRAW_H
#include "marvel_stage01_title_native_draw.h"
#include "marvel_native_popup_content.h"
#include "marvel_native_original_ui_blend.h"
typedef struct MarvelPopupNativeDraw {
 MarvelTitleNativeDraw *title;
 MarvelCookedBytes source;
 MarvelFrontendMenu typed;
 MarvelNativeMenuTree tree;
 MarvelNativeMenuTextureOwner textures;
 MarvelControllerOriginalContent texture_source;
 MarvelNativePopupContent popup;
 MarvelFrontendAnimLease cursor_lease;
 Animator cursor;
 uint64_t serial;
 unsigned step,drawn_dialogs,drawn_boxes,drawn_labels,drawn_cursor,nonclear_pixels,rgba_checksum;
 /* Optional diagnostic progress word, actual source milestones only. */
 volatile uint32_t *guest_progress;
 bool accepted,failed;
} MarvelPopupNativeDraw;
/* Diagnostic-only actual source visual overlay, genuine prior title
 * framebuffer and exact source Popup tree, native art/font/texture read.
 * Original initial selected index0 is VISUAL FOCUS ONLY, never pressed.
 * No input, consent, save write, MenuContext or live Popup.Init claimed.
 * Manifest must be loaded by actual source builder and independently
 * verified exact private native source conversion SHA before this call. */
bool marvel_stage01_popup_native_draw(MarvelPopupNativeDraw*,MarvelTitleNativeDraw*,MarvelCookedBytes actual_verified_texture_manifest);
#endif
