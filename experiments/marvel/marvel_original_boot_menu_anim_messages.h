#ifndef MARVEL_ORIGINAL_BOOT_MENU_ANIM_MESSAGES_H
#define MARVEL_ORIGINAL_BOOT_MENU_ANIM_MESSAGES_H
#include "marvel_product_native_overlay_boot.h"
#include "marvel_stage01_product_application_owner.h"
/* Narrow original early source no-message Animator2dData owner. It accepts
 * only a genuine v4 native resource with zero authored messages over the
 * complete retained set. Any actual message-bearing resource or unexpected
 * dispatch fails; no fabricated scene gate or skipped source sound. */
typedef struct MarvelOriginalBootMenuAnimSlot {
 const Animator *animator;
 const MarvelNativeMenuControl *control;
 MarvelFrontendAnimLease lease;
 MarvelCookedBytes key;
 bool cursor,used;
} MarvelOriginalBootMenuAnimSlot;
typedef struct MarvelOriginalBootMenuAnimMessages {
 MarvelProductNativeOverlayBoot *overlays;
 MarvelProductGlobalProvider *provider;
 MarvelStage01ProductApplicationOwner *app;
 AnimMarvelMessageOps ops;
 MarvelOriginalBootMenuAnimSlot slot[128];
 size_t count;
 uint64_t generation,qualified,unexpected_dispatch;
 bool prepared,failed;
} MarvelOriginalBootMenuAnimMessages;
bool marvel_original_boot_menu_anim_messages_prepare(MarvelOriginalBootMenuAnimMessages*,MarvelStage01ProductApplicationOwner*,MarvelProductNativeOverlayBoot*);
const AnimMarvelMessageOps*marvel_original_boot_menu_anim_messages_control(void*,const MarvelNativeMenuControl*,const MarvelFrontendAnimLease*,const Animator*);
const AnimMarvelMessageOps*marvel_original_boot_menu_anim_messages_cursor(void*,const Animator*);
#endif
