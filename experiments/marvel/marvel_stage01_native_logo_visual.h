#ifndef MARVEL_STAGE01_NATIVE_LOGO_VISUAL_H
#define MARVEL_STAGE01_NATIVE_LOGO_VISUAL_H
#include "marvel_stage01_source_boot_frontend.h"
#include "marvel_frontend_retained_anim_owner.h"
#include "marvel_native_logo_texture.h"
/* Native visual adapter for the actual original entered LogoScreen.
 * Actual boot ContextManager, source logo audio, fades and normal input
 * are separate and must be owned; this never switches or accepts input. */
typedef struct MarvelStage01NativeLogoGeometry {
    float logical_width,logical_height,game_scale,device_width,device_height;
    int32_t viewport_width,viewport_height;
} MarvelStage01NativeLogoGeometry;
typedef struct MarvelStage01NativeLogoVisualOps {
    void *ctx;
    bool (*owns_logo_context)(void*,uint64_t);
    bool (*owns_texture_update)(void*,uint64_t);
    bool (*read_actual_render_geometry)(void*,uint64_t,MarvelStage01NativeLogoGeometry*);
    bool (*owns_animated_retired)(void*,uint64_t);
} MarvelStage01NativeLogoVisualOps;
typedef struct MarvelStage01NativeLogoProductAnimOps {
 void *ctx;
 bool (*begin_load)(void*,uint64_t,const MarvelSourceLogoInfo*,unsigned source_ordinal);
 bool (*end_load)(void*,uint64_t,const MarvelSourceLogoInfo*,unsigned source_ordinal,bool success);
 bool (*acquire)(void*,MarvelCookedBytes,MarvelFrontendAnimLease*);
 bool (*owns)(void*,MarvelCookedBytes,const MarvelFrontendAnimLease*);
 bool (*prepare_clip)(void*,const MarvelFrontendAnimLease*,unsigned);
 bool (*release)(void*,const MarvelFrontendAnimLease*);
 uint64_t *native_static_serial; /* actual scope-owned native lease identity, not process source singleton serial */
} MarvelStage01NativeLogoProductAnimOps;
typedef struct MarvelStage01NativeLogoVisual {
    const MarvelStage01NativeLogoVisualOps *ops;
    MarvelFrontendRetainedAnimOwner *animations;
    const MarvelStage01NativeLogoProductAnimOps *product;
    MarvelNativeLogoTextureOwner *static_texture;
    const MarvelControllerOriginalContent *static_source;
    const MarvelSourceLogoInfo *current;
    MarvelFrontendAnimLease animation;
    MarvelCookedBytes animation_key;
    Animator animator;
    uint64_t context,*serial;
    unsigned loads,draws;
    bool prepared,failed,static_visible,animated_owned;
} MarvelStage01NativeLogoVisual;
bool marvel_stage01_native_logo_visual_prepare(MarvelStage01NativeLogoVisual *,
    const MarvelStage01NativeLogoVisualOps *,MarvelFrontendRetainedAnimOwner *,
    MarvelNativeLogoTextureOwner *,const MarvelControllerOriginalContent *,uint64_t, uint64_t *);
bool marvel_stage01_native_logo_visual_prepare_product(MarvelStage01NativeLogoVisual*,const MarvelStage01NativeLogoVisualOps*,const MarvelStage01NativeLogoProductAnimOps*,MarvelNativeLogoTextureOwner*,const MarvelControllerOriginalContent*,uint64_t,uint64_t*);
bool marvel_stage01_native_logo_visual_clear(MarvelStage01NativeLogoVisual *,uint64_t);
bool marvel_stage01_native_logo_visual_load(MarvelStage01NativeLogoVisual *,uint64_t,const MarvelSourceLogoInfo*,int);
bool marvel_stage01_native_logo_visual_tick(MarvelStage01NativeLogoVisual *,uint64_t,float);
bool marvel_stage01_native_logo_visual_draw(MarvelStage01NativeLogoVisual *,uint64_t);
bool marvel_stage01_native_logo_visual_retire(MarvelStage01NativeLogoVisual *,uint64_t);
#endif
