#ifndef MARVEL_PRODUCT_POSTBOOT_NATIVE_REGISTRY_BINDING_H
#define MARVEL_PRODUCT_POSTBOOT_NATIVE_REGISTRY_BINDING_H
#include "marvel_product_postboot_frontend.h"
#include "marvel_product_postboot_main_lifecycle.h"
/* Root registry adapter. Build source callback table before R60 Bind, then
 * prepare the same actual Main lifecycle and new frontend allocations before
 * handoff. No native load is performed by configure. Concrete remaining
 * original non-menu, content, network and subtype retirement providers are
 * required; this is not an application activation API. */
typedef struct MarvelProductPostbootNativeRegistryBinding {
 MarvelProductPostbootRootBinding *binding;
 MarvelStage01ProductApplicationOwner *app;
 MarvelProductPostbootMainLifecycle *old_main;
 MarvelProductFrontendDiscProvider *disc;
 MarvelProductPostbootFrontend *mission,*character;
 const MarvelProductPostbootRegistryOps *remaining;
 MarvelProductPostbootRegistryOps ops;
 bool configured,content_bound;
} MarvelProductPostbootNativeRegistryBinding;
bool marvel_product_postboot_native_registry_configure(MarvelProductPostbootNativeRegistryBinding*,MarvelStage01ProductApplicationOwner*,MarvelProductPostbootRootBinding*,MarvelProductPostbootMainLifecycle*,MarvelProductPostbootFrontend*,MarvelProductPostbootFrontend*,MarvelProductFrontendDiscProvider*,const MarvelProductPostbootRegistryOps*);
/* Call after R60 real bind, before any real source handoff. */
bool marvel_product_postboot_native_registry_bind_content(MarvelProductPostbootNativeRegistryBinding*);
bool marvel_product_postboot_native_registry_read_menu(void*,const MarvelProductPostbootInfo*,const char*,uint64_t*,MarvelCookedBytes*);
bool marvel_product_postboot_native_registry_bind_typed(void*,const MarvelProductPostbootInfo*,uint64_t,const MarvelFrontendMenu*);
/* Direct root source enters the actual new frontend after registry
 * ContextInfo.Object assignment. Only exact Mission/Character kinds. */
bool marvel_product_postboot_native_registry_enter_frontend(void*,MarvelNYNativeContextKind,uint64_t,uint64_t);
#endif
