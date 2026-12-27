#ifndef MARVEL_STAGE01_PRODUCT_BOOT_RENDERER_H
#define MARVEL_STAGE01_PRODUCT_BOOT_RENDERER_H
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_stage01_product_global_services.h"
#include "marvel_native_boot_texture_owner.h"
#include <SDL_mutex.h>
#include <SDL_thread.h>

/* Real native source renderer owner. No independent fake source context.
 * Prefix accepts exact original Global/pixel and Circle content, tail
 * requires actual typed priorities and authentic native effect adapters.
 * External source operations remain mandatory where the actual original
 * Renderer.Init reaches them. */
typedef struct MarvelProductBootRendererPriority {
    MarvelCookedBytes name,description;
    bool background;
} MarvelProductBootRendererPriority;
typedef struct MarvelProductBootRendererOps {
    void *ctx;
    bool (*owns_actual_epoch)(void*,uint64_t,MarvelCookedBytes);
    bool (*owns_actual_renderer_visit)(void*,const MarvelProductGlobalServices*);
    bool (*owns_actual_context_manager_init)(void*,const MarvelProductGlobalServices*);
    bool (*read_actual_priorities)(void*,MarvelCookedBytes*);
    bool (*owns_actual_priorities)(void*,MarvelCookedBytes,uint64_t);
    bool (*read_actual_display_mode)(void*,int*);
    bool (*set_actual_backbuffer)(void*,bool,unsigned,unsigned);
    /* Exact original named Effect resource and source-equivalent native
     * behavior. No source effect can be marked installed by a name alone. */
    bool (*install_actual_effect)(void*,const char*,uint64_t*);
    bool (*owns_actual_effect)(void*,const char*,uint64_t);
    bool (*install_actual_sampler_and_alpha_test)(void*,uint64_t*);
    bool (*owns_sampler_and_alpha_test)(void*,uint64_t);
    bool (*owns_actual_outer_tick)(void*,uint64_t,float);
    /* Actual original ContextManager.Render route (source PostShader,
     * actual display effect enabled, source thread/Fader/current gate).
     * No guessed shader or original render authority. */
    bool (*read_original_render_plan)(void*,uint64_t*,bool*,bool*,bool*,bool*);
    bool (*compose_actual_post_shader)(void*,C3D_RenderTarget*,C3D_RenderTarget*,uint64_t);
    bool (*owns_display_shader_identity_copy)(void*,uint64_t);
    bool (*finish_original_context_composition)(void*,C3D_RenderTarget*,uint64_t,bool);
    bool (*finish_original_display_effect_and_debug)(void*,C3D_RenderTarget*,uint64_t,bool);
} MarvelProductBootRendererOps;
struct MarvelProductPostbootRegistry;
struct MarvelProductPostbootRegistrySnapshot;
typedef struct MarvelProductBootRenderer {
    const MarvelProductBootRendererOps *ops;
    MarvelStage01NativeBootRuntime *boot;
    const struct MarvelProductPostbootRegistry *postboot_registry;
    MarvelProductGlobalServices *services;
    MarvelCookedBytes engine,priorities_source;
    MarvelCookedBootEngineSettings settings;
    MarvelNativeBootTextureOwner *textures;
    const MarvelControllerOriginalContent *texture_content;
#ifdef TMNX_MARVEL_PROLOGUE_PRIORITY_SOURCE
    struct MarvelProductPrioritySource *priority_source;
#endif
    MarvelProductBootRendererPriority priorities[256];
    size_t priority_count;
    C3D_RenderTarget *post,*display,*context_target,*custom_output;
    /* Actual source Renderer.LoadFonts global manager; pinned through
     * every reached native subpass of the same original source frame. */
    MarvelNativeFontManager *font_frame;
    SDL_mutex *mutex;
    uint32_t owner_thread,worker_thread;
    uint64_t generation,*serial,prefix,tail,effect[5],sampler_alpha;
    uint64_t outer_visit,completed_frame,completed_context,cleared_context;
    uint64_t completed_outer_visit;
    uint64_t last_rendered_current_frame,last_rendered_current_context;
    uint32_t completed_checksum,completed_pixels;
    float outer_dt,game_scale;
    unsigned device_width,device_height,viewport_width,viewport_height;
    int display_mode,render_target_usage;
    bool prepared,failed,prefix_ready,tail_ready,outer_live,worker_live,in_frame,display_frame;
    bool original_context_targets,outer_lock,original_post_shader,original_display_shader,render_current,original_custom_pass,completed_rendered_current;
    uint64_t frame_context;
} MarvelProductBootRenderer;
bool marvel_product_boot_renderer_prepare(MarvelProductBootRenderer*,const MarvelProductBootRendererOps*,
    MarvelStage01NativeBootRuntime*,MarvelProductGlobalServices*,MarvelNativeBootTextureOwner*,const MarvelControllerOriginalContent*,MarvelCookedBytes,uint64_t,uint64_t*);
bool marvel_product_boot_renderer_prefix(void*,uint64_t*);
bool marvel_product_boot_renderer_tail(void*,uint64_t*);
bool marvel_product_boot_renderer_owns_init(void*,uint64_t,uint64_t,uint64_t);
bool marvel_product_boot_renderer_context_targets(MarvelProductBootRenderer*);
/* Main thread actual source Paris outer visit; no fake source clock. */
/* Optional R60 shared postboot registry: bind after actual registry prepare
 * and before the first real source handoff, preserving this renderer. */
bool marvel_product_boot_renderer_bind_postboot(MarvelProductBootRenderer*,const struct MarvelProductPostbootRegistry*);
bool marvel_product_boot_renderer_read_postboot(const MarvelProductBootRenderer*,struct MarvelProductPostbootRegistrySnapshot*);
bool marvel_product_boot_renderer_source_worker(const MarvelProductBootRenderer*,uint64_t*);
bool marvel_product_boot_renderer_owns_current_draw(MarvelProductBootRenderer*,uint64_t);
bool marvel_product_boot_renderer_begin_outer(MarvelProductBootRenderer*,uint64_t,float);
bool marvel_product_boot_renderer_end_outer(MarvelProductBootRenderer*);
/* Source LoadContext worker acquires exclusive native renderer/resource
 * ownership only during actual suspended global load, not while waiting for
 * source preload bit4. The caller finally releases after actual completion. */
bool marvel_product_boot_renderer_begin_worker(MarvelProductBootRenderer*);
bool marvel_product_boot_renderer_end_worker(MarvelProductBootRenderer*);
bool marvel_product_boot_renderer_owns_frame(void*,uint64_t,float);
bool marvel_product_boot_renderer_owns_texture_update(void*,uint64_t);
bool marvel_product_boot_renderer_owns_texture_retired(void*,uint64_t);
bool marvel_product_boot_renderer_logo_geometry(void*,uint64_t,MarvelStage01NativeLogoGeometry*);
bool marvel_product_boot_renderer_video_geometry(void*,uint64_t,float*,float*);
bool marvel_product_boot_renderer_clear(void*,uint64_t,const uint8_t[4]);
bool marvel_product_boot_renderer_read_completed_frame(void*,uint64_t*);
bool marvel_product_boot_renderer_owns_logo_retired(void*,const MarvelStage01NativeLogoContent*,uint64_t);
/* Source actual post target context rendering, then explicit original
 * source display-effect/overlay composition and completed native present.
 * No identity-copy fallback if current authored display shader is unknown. */
bool marvel_product_boot_renderer_begin_context(MarvelProductBootRenderer*,bool *render_current);
bool marvel_product_boot_renderer_end_context(MarvelProductBootRenderer*);
bool marvel_product_boot_renderer_present(MarvelProductBootRenderer*);
#endif
