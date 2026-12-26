#ifndef MARVEL_PRODUCT_POSTBOOT_ROOT_BINDING_H
#define MARVEL_PRODUCT_POSTBOOT_ROOT_BINDING_H
#include "marvel_product_postboot_registry.h"
#include "marvel_product_main_boot_owner.h"
/* One application, one existing source ContextManager, one retained Main.
 * Concrete registry create/kill/finish/read and asynchronous manager Tick
 * routes are provided here. Actual subtype/content/render/network/input
 * source providers remain mandatory and cannot be replaced by test stubs. */
typedef struct MarvelProductPostbootRootSource {
 void *ctx;
 bool (*owns_actual_application)(void*,const MarvelStage01ProductApplicationOwner*);
 bool (*fade_original_music)(void*,float);
 bool (*owns_frontend_switch)(void*,const MarvelNYNativeCurrentContext*,const MarvelNYNativeFrontendSwitch*,MarvelStage01Id);
 bool (*enter_actual_frontend)(void*,MarvelNYNativeContextKind,MarvelStage01Id,MarvelStage01Id);
 bool (*owns_actual_fixed_context_visit)(void*,const MarvelNYNativeCurrentContext*,uint64_t,float);
 bool (*tick_actual_frontend)(void*,const MarvelNYNativeCurrentContext*,uint64_t,float);
 bool (*tick_actual_illustration_prefix)(void*,const MarvelNYNativeCurrentContext*,uint64_t,float);
 /* These leaf operations are real same-root source occurrences.
    Registry operations below are installed directly by binding, not here. */
 MarvelProductPostbootSourceOps loader;
 MarvelProductPostbootRegistryOps registry;
} MarvelProductPostbootRootSource;
typedef struct MarvelProductPostbootRootBinding {
 const MarvelProductPostbootRootSource *source;
 MarvelStage01ProductApplicationOwner *app;
 MarvelProductMainBootOwner *main;
 MarvelProductPostbootLoader loader;
 MarvelProductPostbootRegistry registry;
 MarvelProductPostbootSourceOps loader_ops;
 bool prepared,bound,failed;
} MarvelProductPostbootRootBinding;
/* Invoke on actual main thread outside active Context.Tick, after current
 * original Main is loaded and actual source global readiness is known.
 * The first following actual Context.Tick may perform the existing
 * ApplicationOwner handoff, never this registration itself. */
bool marvel_product_postboot_root_bind(MarvelProductPostbootRootBinding*,MarvelStage01ProductApplicationOwner*,
 MarvelStage01ProductApplicationSourceOps*,MarvelProductMainBootOwner*,const MarvelProductPostbootRootSource*,
 MarvelNYStoryStartup*,MarvelNYStoryOps*,MarvelNYStoryBuffers*,MarvelSourceStoryFrontend*,
 MarvelStage01ProductStageContextOwner*,MarvelStage01ProductStageFrame*);
#endif
