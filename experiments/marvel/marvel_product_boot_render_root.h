#ifndef MARVEL_PRODUCT_BOOT_RENDER_ROOT_H
#define MARVEL_PRODUCT_BOOT_RENDER_ROOT_H
#include "marvel_original_boot_composition_root.h"
#include "marvel_product_native_overlay_boot.h"
/* Concrete normal root Renderer/ContextManager registration table. Actual
 * typed MultiDash source leaf is Max owner; this root never constructs
 * parallel menu contexts, targets or source shader programs. */
typedef struct MarvelProductBootRenderRoot {
 MarvelStage01ProductApplicationOwner *app;
 MarvelProductGlobalProvider *provider;
 MarvelProductBootRenderRegistration *render;
 MarvelProductNativeOuterFrame *outer;
 MarvelOriginalBootCompositionRoot *composition;
 MarvelProductMenuContext *menus[4];
 MarvelProductNativeOverlayBoot *overlays;
 MarvelProductBootRenderRegistrationOps ops;
 uint64_t generation,menu_ctor_visits,derived_visits;
 bool prepared,failed;
} MarvelProductBootRenderRoot;
/* Before actual BootRenderRegistration.prepare, using actual Popup/DLC/
 * MultiDash/Main source menu context storage, not readonly menu preview. */
bool marvel_product_boot_render_root_prepare(MarvelProductBootRenderRoot*,MarvelStage01ProductApplicationOwner*,
 MarvelProductBootRenderRegistration*,MarvelProductNativeOuterFrame*,MarvelOriginalBootCompositionRoot*,
 MarvelProductNativeOverlayBoot*,MarvelProductMenuContext*main);
/* Actual MenuContext constructor shared pixel and secondary target. */
bool marvel_product_boot_render_root_menu_shared(void*,uint64_t,uint64_t*);
bool marvel_product_boot_render_root_owns_menu_shared(void*,uint64_t);
#endif
