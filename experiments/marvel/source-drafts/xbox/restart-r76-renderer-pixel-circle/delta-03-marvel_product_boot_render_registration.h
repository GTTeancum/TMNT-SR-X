#ifndef MARVEL_PRODUCT_BOOT_RENDER_REGISTRATION_H
#define MARVEL_PRODUCT_BOOT_RENDER_REGISTRATION_H
#include "marvel_product_effect_disc_owner.h"
#include "marvel_original_boot_composition.h"
#include "marvel_boot_raw_texture_content.h"
#include "marvel_product_multidash_owner.h"
/* Direct actual native Renderer/ContextManager source registration. The
 * owning Application still supplies genuine current source Settings,
 * MultiDash menu provider, source CRT data and actual shader invocation
 * operands. No unsupported source service may return a dummy receipt. */
typedef struct {
 void *ctx;
 bool (*read_actual_settings_display)(void*,uint64_t settings,int *mode);
 bool (*owns_actual_native_fullscreen)(void*,int mode,unsigned width,unsigned height);
 bool (*owns_actual_outer_visit)(void*,uint64_t,float);
 bool (*owns_actual_source_effect_invocation)(void*,const MarvelProductBootRenderer*,const char*,uint64_t,const MarvelSourceShaderInvocation*,bool);
 bool (*init_actual_multidash)(void*,MarvelProductMultiDashOwner*);
 bool (*owns_actual_menu_context_ctor)(void*,uint64_t actual_context);
 MarvelOriginalBootCompositionOps composition;
} MarvelProductBootRenderRegistrationOps;
/* Original CRTShaderData constructor: DisplayShaderData game/display
 * resolution zero, GameScale1; ShaderData world-view-projection identity,
 * DiffuseColor white and Timer0; derived WarpEnabled false. */
typedef struct {
 uint64_t identity,effect,generation;
 float game_resolution[2],display_resolution[2],game_scale,world_view_projection[16],diffuse[4],timer;
 bool warp_enabled,created;
} MarvelProductCRTShaderData;
typedef struct {
 const MarvelProductBootRenderRegistrationOps *ops;
 MarvelProductGlobalServices *globals;
 MarvelStage01NativeBootRuntime *boot;
 MarvelProductMultiDashOwner *dash;
 MarvelNativeBootTextureOwner textures;
 MarvelBootRawTextureContent raw;
 MarvelProductEffectDiscOwner effects;
 MarvelProductEffectDiscOps effect_ops;
 MarvelOriginalBootComposition composition;
 MarvelProductBootRenderer renderer;
 MarvelProductBootRendererOps renderer_ops;
 MarvelCookedBytes priorities,texture_manifest;
 MarvelProductCRTShaderData crt;
 C3D_RenderTarget *menu_secondary;
 uint64_t menu_shared,menu_first_context,targets,derived,derived_effect[4];
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 struct MarvelBootGlobalTexture2DOwner *global_transparent_pixel;
#endif
 bool prepared,failed;
} MarvelProductBootRenderRegistration;
bool marvel_product_boot_render_registration_prepare(MarvelProductBootRenderRegistration*,
 const MarvelProductBootRenderRegistrationOps*,MarvelProductGlobalServices*,MarvelStage01NativeBootRuntime*,
 MarvelProductMultiDashOwner*,const uint8_t mbtx_sha[32],const char *approved_msfx_sha);
bool marvel_product_boot_render_registration_prefix(void*,uint64_t*);
bool marvel_product_boot_render_registration_tail(void*,uint64_t*);
bool marvel_product_boot_render_registration_owns_init(void*,uint64_t,uint64_t,uint64_t);
bool marvel_product_boot_render_registration_targets(void*,uint64_t*);
bool marvel_product_boot_render_registration_owns_targets(void*,uint64_t);
bool marvel_product_boot_render_registration_derived(void*,uint64_t*);
bool marvel_product_boot_render_registration_owns_derived(void*,uint64_t audio_class,uint64_t derived);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_product_boot_render_registration_bind_global_texture(MarvelProductBootRenderRegistration*,struct MarvelBootGlobalTexture2DOwner*);
#endif
bool marvel_product_boot_render_registration_menu_shared(MarvelProductBootRenderRegistration*,uint64_t actual_context,uint64_t *receipt);
bool marvel_product_boot_render_registration_owns_menu_shared(const MarvelProductBootRenderRegistration*,uint64_t receipt);
const MarvelProductCRTShaderData *marvel_product_boot_render_registration_crt(const MarvelProductBootRenderRegistration*);
#endif
