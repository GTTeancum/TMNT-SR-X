#ifndef MARVEL_PRODUCT_GLOBAL_PROVIDER_H
#define MARVEL_PRODUCT_GLOBAL_PROVIDER_H
#include "marvel_product_native_platform_ctor.h"
#include "marvel_product_settings_ctor.h"
#include "marvel_product_boot_render_registration.h"
#include "marvel_original_product_audio.h"
#include "marvel_product_source_singletons.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_product_boot_overlays.h"
#include "marvel_product_achievement_owner.h"
#include "marvel_product_debug_owner.h"
#include "marvel_product_animation_message_owner.h"
#include "marvel_product_attack_load_owner.h"
#include "marvel_native_spawn_sequence_owner.h"
#include <SDL_atomic.h>
/* Actual source GlobalServices registration. Explicit remaining source
 * ctor leaf owners are individually bound; no catch-all external success. */
typedef struct MarvelProductCtorLeaf {
 void *ctx;
 bool (*visit)(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
 bool (*owns)(void*,MarvelProductCtorStep,uint64_t);
} MarvelProductCtorLeaf;
#include "marvel_product_engine_initialize.h"
typedef struct MarvelProductGlobalProviderOps {
 void *ctx;
 bool (*owns_actual_application)(void*,uint64_t);
 bool (*read_settings_identity)(void*,uint64_t*);
 bool (*read_actual_animation_message_singleton)(void*,uint64_t*);
 bool (*owns_actual_cursor_visit)(void*,uint64_t,MarvelCookedBytes);
 const AnimMarvelMessageOps*(*cursor_actual_messages)(void*,const Animator*);
 /* Actual source original per-step ctor provider, not a default fallback. */
 MarvelProductCtorLeaf ctor[MARVEL_CTOR_COUNT];
} MarvelProductGlobalProviderOps;
typedef struct MarvelProductGlobalProvider {
 const MarvelProductGlobalProviderOps *source;
 MarvelProductGlobalServices *globals;
 MarvelProductGlobalServicesOps ops;
 MarvelProductNativePlatformCtor *platform;
 MarvelProductSettingsCtor *settings;
 MarvelProductPlatformController *controllers;
 MarvelProductBootRenderRegistration *render;
 MarvelOriginalProductAudio *audio;
 MarvelProductSourceSingletons *singletons;
 MarvelProductPlayerSaveRegistry *saves;
 MarvelProductLocalServices *local;
 MarvelProductBootOverlays *overlays;
 MarvelProductAchievementOwner *achievements;
 MarvelProductDebugOwner *debug;
 MarvelProductAnimationMessageOwner *animation_message;
 const MarvelProductAnimationMessageOwnerOps *animation_ops;
 MarvelProductAttackLoadOwner *attack;
 MarvelNativeSpawnSequenceOwner *spawn;
 const MarvelNativeSpawnSequenceOps *spawn_ops;
 MarvelProductEngineInitialize engine_initialize;
 MarvelFrontendAnimLease cursor_lease;
 MarvelCookedBytes cursor_key,spawn_source;
 Animator cursor;
 uint64_t cursor_id;
 SDL_atomic_t spawn_published; /* actual source singleton publication */
 bool prepared,failed,ctor_bound,renderer_prefix_bound,context_prefix_bound,start_prefix_bound,source_bound,cursor_ready;
} MarvelProductGlobalProvider;
bool marvel_product_global_provider_prepare(MarvelProductGlobalProvider*,const MarvelProductGlobalProviderOps*,MarvelProductGlobalServices*,MarvelProductNativePlatformCtor*,MarvelProductSettingsCtor*,MarvelProductPlatformController*,MarvelProductBootRenderRegistration*,MarvelOriginalProductAudio*,MarvelProductSourceSingletons*,MarvelProductPlayerSaveRegistry*,MarvelProductLocalServices*,MarvelProductBootOverlays*,MarvelProductAchievementOwner*,MarvelProductDebugOwner*,MarvelProductAnimationMessageOwner*,const MarvelProductAnimationMessageOwnerOps*,MarvelProductAttackLoadOwner*,MarvelNativeSpawnSequenceOwner*,const MarvelNativeSpawnSequenceOps*);
bool marvel_product_global_provider_bind_ctors(MarvelProductGlobalProvider*);
bool marvel_product_global_provider_bind_renderer_prefix(MarvelProductGlobalProvider*);
bool marvel_product_global_provider_bind_context_prefix(MarvelProductGlobalProvider*);
bool marvel_product_global_provider_bind_start_prefix(MarvelProductGlobalProvider*);
bool marvel_product_global_provider_bind_source(MarvelProductGlobalProvider*);
bool marvel_product_global_provider_read_singleton(void*,MarvelOriginalPreloadRole,bool*);
bool marvel_product_global_provider_cursor_hidden(const MarvelProductGlobalProvider*);
#endif
