#ifndef MARVEL_PRODUCT_EFFECT_DISC_OWNER_H
#define MARVEL_PRODUCT_EFFECT_DISC_OWNER_H
#include "marvel_original_effect_owner.h"
#include "marvel_stage01_product_boot_renderer.h"
/* Stable actual original raw FXB resources retained by the actual source
 * global ContentManager. The source effect program owner decodes the
 * authentic programs, not a fabricated native shader identity. */
typedef struct MarvelProductEffectDiscOps {
    void *ctx;
    bool (*owns_global_source_manager)(void*,uint64_t generation,const char *canonical_key);
    bool (*owns_actual_shader_invocation)(void*,const MarvelProductBootRenderer*,const char*,uint64_t,
        const MarvelSourceShaderInvocation*,bool pixel);
} MarvelProductEffectDiscOps;
typedef struct MarvelProductEffectDiscOwner {
    const MarvelProductEffectDiscOps *ops;
    MarvelProductGlobalServices *globals;
    MarvelProductBootRenderer *renderer;
    MarvelOriginalEffectOwner effect;
    MarvelCookedBytes manifest,raw[MARVEL_SOURCE_EFFECT_COUNT];
    uint64_t generation,*serial;
    bool ready,failed;
} MarvelProductEffectDiscOwner;
bool marvel_product_effect_disc_prepare(MarvelProductEffectDiscOwner*,const MarvelProductEffectDiscOps*,
    MarvelProductGlobalServices*,MarvelProductBootRenderer*,uint64_t,uint64_t*,const char *approved_msfx_sha);
bool marvel_product_effect_disc_install(void*,const char*,uint64_t*);
bool marvel_product_effect_disc_owns(void*,const char*,uint64_t);
bool marvel_product_effect_disc_sampler(void*,uint64_t*);
bool marvel_product_effect_disc_owns_sampler(void*,uint64_t);
#endif
