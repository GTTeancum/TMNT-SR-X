#ifndef MARVEL_ORIGINAL_BOOT_COMPOSITION_H
#define MARVEL_ORIGINAL_BOOT_COMPOSITION_H
#include "marvel_original_effect_owner.h"
#include "marvel_stage01_product_boot_renderer.h"
/* Source ordinary noneditor Logo/Video/Main native ContextManager.Render.
 * Keeps original source PostShader null (no setters reached in these
 * assemblies), source DisplayShaderEnabled and actual ApplyDisplayFilter
 * mode, exact current/fade/load owner. Nondefault CRT physical viewport
 * effect requires actual separately owned native renderer path. */
typedef struct {
    void *ctx;
    bool (*owns_actual_manager)(void*,const MarvelStage01NativeBootRuntime*,const MarvelProductBootRenderer*);
    bool (*owns_actual_display_toggle)(void*,uint64_t,bool);
    bool (*owns_actual_filter_apply)(void*,unsigned); /* same source Settings.ApplyDisplayFilter */
    bool (*owns_actual_outer_render)(void*,const MarvelProductBootRenderer*,uint64_t);
    bool (*read_actual_noneditor_no_custom_render)(void*,const MarvelStage01NativeBootRuntime*,bool*,bool*);
    /* Actual source current Scene2d.Active absent during boot, native
     * Renderer.Offset=Zero before source RenderOverDrapes. */
    bool (*restore_actual_renderer_offset)(void*,const MarvelStage01NativeBootRuntime*);
    bool (*draw_original_continue)(void*,uint64_t); /* source loading state2 only */
    bool (*draw_original_multidash)(void*,uint64_t);
    bool (*draw_original_ui)(void*,uint64_t); /* Popup/Cursor/Loading/Save/Network */
    bool (*draw_original_debug_tail)(void*,C3D_RenderTarget*,uint64_t,bool);
} MarvelOriginalBootCompositionOps;
typedef struct {
    MarvelStage01NativeBootRuntime *boot;MarvelProductBootRenderer *renderer;
    MarvelOriginalEffectOwner *effects;
    MarvelOriginalBootCompositionOps ops;
    uint64_t context,outer,crt;
    unsigned display_filter;
    SDL_atomic_t display_enabled;
    bool prepared,failed,planned,current,composed,filter_applied;
    size_t plans,fade_passes,ui_passes,debug_passes;
} MarvelOriginalBootComposition;
bool marvel_original_boot_composition_prepare(MarvelOriginalBootComposition*,MarvelStage01NativeBootRuntime*,MarvelProductBootRenderer*,
   MarvelOriginalEffectOwner*,MarvelOriginalBootCompositionOps);
bool marvel_original_boot_display_toggle(void*,uint64_t,bool);
bool marvel_original_boot_display_filter(MarvelOriginalBootComposition*,unsigned);
bool marvel_original_boot_read_render_plan(void*,uint64_t*,bool*,bool*,bool*);
bool marvel_original_boot_compose_post_shader(void*,C3D_RenderTarget*,C3D_RenderTarget*,uint64_t);
bool marvel_original_boot_owns_identity_copy(void*,uint64_t);
bool marvel_original_boot_finish_composition(void*,C3D_RenderTarget*,uint64_t,bool);
bool marvel_original_boot_finish_display_debug(void*,C3D_RenderTarget*,uint64_t,bool);
#endif
