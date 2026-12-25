#ifndef MARVEL_STAGE01_NATIVE_LOGO_CONTENT_H
#define MARVEL_STAGE01_NATIVE_LOGO_CONTENT_H
#include "marvel_stage01_native_logo_visual.h"
/* Actual source media resource registry for original LogoScreen, distinct
 * from ContextManager/consent and unlike frontend overrides limited to
 * exactly the three source-authenticated original logo keys. */
typedef struct MarvelStage01NativeLogoContent {
    uint64_t generation;
    MarvelStage01NativeLogoVisual visual;
    MarvelRetainedAnimOwner masters;
    MarvelFrontendRetainedAnimOwner animations;
    MarvelNativeLogoTextureOwner static_texture;
    MarvelControllerOriginalContent static_source;
    MarvelCookedBytes decoded[2],raw_static;
    const MarvelStage01NativeLogoProductAnimOps *product_animation;
    MarvelNativeLogoTextureOwner *product_static;
    const MarvelControllerOriginalContent *product_static_source;
    void *product_static_ctx;
    bool (*product_static_retire)(void*,MarvelNativeLogoTextureOwner*,uint64_t);
    size_t loaded;
    unsigned phase;
    bool prepared,failed;
} MarvelStage01NativeLogoContent;
/* Actual package manifest paths are relative to native data root; both
 * hashes are independently approved conversion artifacts. Source original
 * data read from actual DVD, never inferred from the converted artwork. */
bool marvel_stage01_native_logo_content_prepare(MarvelStage01NativeLogoContent *,
    const char *animation_manifest,const uint8_t animation_sha[32],
    const char *texture_manifest,const uint8_t texture_sha[32],uint64_t source_generation);
/* Product only: independently verify two-logo manifest metadata against
 * actual shared master, never load a second native master or eagerly read
 * either logo. Root actual source owns static texture route/lifetime. */
bool marvel_stage01_native_logo_content_prepare_product(MarvelStage01NativeLogoContent*,const char*,const uint8_t[32],MarvelRetainedAnimOwner*,const MarvelStage01NativeLogoProductAnimOps*,MarvelNativeLogoTextureOwner*,const MarvelControllerOriginalContent*,void*,bool(*)(void*,MarvelNativeLogoTextureOwner*,uint64_t),uint64_t);
bool marvel_stage01_native_logo_content_bind(MarvelStage01NativeLogoContent *,
    const MarvelStage01NativeLogoVisualOps *,uint64_t actual_logo_context,uint64_t *durable_serial);
/* Only after actual LogoScreen retirement and actual renderer completion.
 * Independent authority proves original context content has no remaining
 * global/shared owner; no automatic eviction of global assets. */
bool marvel_stage01_native_logo_content_retire(MarvelStage01NativeLogoContent *,
    void *authority,uint64_t completed_frame,
    bool (*owns_content_retired)(void*,const MarvelStage01NativeLogoContent*,uint64_t));
#endif
