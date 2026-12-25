#ifndef MARVEL_PRODUCT_NATIVE_STARTINIT_SERVICES_H
#define MARVEL_PRODUCT_NATIVE_STARTINIT_SERVICES_H
#include "marvel_product_native_overlay_boot.h"
#include "marvel_product_debug_owner.h"
#include "marvel_product_animation_message_owner.h"
typedef struct MarvelProductNativeDebugRow {
 uint64_t menu,selection,heading_font,main_font,focus;
 MarvelFrontendAnimLease cursor_lease;
 Animator cursor;
 float x,y,offset_y;
 int32_t max_shown;
 bool constructed,initialized,visible,added;
} MarvelProductNativeDebugRow;
typedef struct MarvelProductNativeCheatRow {
 uint64_t identity;
 const MarvelOriginalCheatSpec *source;
 char name[96],display[160];
 float x,y;
 int32_t value;
} MarvelProductNativeCheatRow;
typedef struct MarvelProductNativeStartInitOps {
 void *ctx;
 bool (*owns_actual_application)(void*,uint64_t);
 /* Actual original ContextManager.Tick debug prefix. */
 bool (*owns_actual_debug_tick)(void*,float);
 /* Actual source typed animation-message Parse/retain/release when later
  * gameplay reaches one of the eight registered original classes. */
 bool (*parse_actual_animation_message)(void*,const MarvelProductAnimationMessageClass*,const char*,void**);
 bool (*retain_actual_animation_message)(void*,void*);
 void (*release_actual_animation_message)(void*,void*);
} MarvelProductNativeStartInitOps;
typedef struct MarvelProductNativeStartInitServices {
 const MarvelProductNativeStartInitOps *source;
 MarvelProductGlobalServices *globals;
 MarvelProductProcessCtor *process;
 MarvelProductNativeCoreServices *core;
 MarvelProductGlobalProvider *provider;
 MarvelOriginalProductMessageSystem *messages;
 MarvelProductNativeOverlayBoot *overlays;
 MarvelProductDebugOwner *debug;
 MarvelProductAnimationMessageOwner *animation;
 MarvelProductDebugOwnerOps debug_ops;
 MarvelProductAnimationMessageOwnerOps animation_ops;
 MarvelProductNativeDebugRow debug_rows[4];
 MarvelProductNativeCheatRow cheats[62];
 AnimMarvelMessageOps empty_message_ops;
 MarvelCookedBytes cursor_key;
 SDL_mutex *animation_lock;
 uint64_t animation_id,animation_factory[8],loc_serial;
 const MarvelProductAnimationMessageClass *animation_class[8];
 unsigned debug_inflight,cheat_count,debug_ticks;
 char lobby_code[6];
 bool cursor_requested,debug_save_wants_exit,prepared,failed;
} MarvelProductNativeStartInitServices;
bool marvel_product_native_startinit_prepare(MarvelProductNativeStartInitServices*,const MarvelProductNativeStartInitOps*,MarvelProductGlobalServices*,MarvelProductProcessCtor*,MarvelProductNativeCoreServices*,MarvelProductGlobalProvider*,MarvelOriginalProductMessageSystem*,MarvelProductNativeOverlayBoot*,MarvelProductDebugOwner*,MarvelProductAnimationMessageOwner*);
bool marvel_product_native_startinit_global_load(const MarvelProductNativeStartInitServices*,MarvelCookedBytes);
bool marvel_product_native_startinit_route(void*,const MarvelProductContentContext*,MarvelCookedBytes,MarvelProductFrontendLoadRoute*);
bool marvel_product_native_startinit_native_load(void*,const MarvelProductAnimatorSource*,bool);
bool marvel_product_native_startinit_cursor_visit(void*,uint64_t,MarvelCookedBytes);
const AnimMarvelMessageOps *marvel_product_native_startinit_cursor_messages(void*,const Animator*);
bool marvel_product_native_startinit_language_change(void*,int);
bool marvel_product_native_startinit_set_japanese(void*,bool);
bool marvel_product_native_startinit_language_notice(void*);
bool marvel_product_native_startinit_owns_language_notice(void*);
bool marvel_product_native_startinit_animation_singleton(void*,uint64_t*);
bool marvel_product_native_startinit_debug_tick(void*,float);
#endif
