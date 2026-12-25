#ifndef MARVEL_ORIGINAL_BOOT_COMPOSITION_ROOT_H
#define MARVEL_ORIGINAL_BOOT_COMPOSITION_ROOT_H
#include "marvel_product_native_outer_frame.h"
#include "marvel_product_process_ctor.h"
#include "marvel_original_effect_source_operands.h"
#include "marvel_product_boot_overlay_runtime.h"
/* Concrete root original ContextManager.Render routing, same application,
 * platform renderer registration and native outer frame. Actual overlay
 * source leaf state/providers are mandatory; no hidden synthetic screen. */
typedef struct {
    void *ctx;
    /* Source loadingState2 only; not reached by ordinary boot path. */
    bool (*draw_actual_continue)(void*,const MarvelStage01NativeBootRuntime*,uint64_t outer);
} MarvelOriginalBootCompositionRootSourceOps;
typedef struct {
    MarvelStage01ProductApplicationOwner *app;
    MarvelProductBootRenderRegistration *render;
    MarvelProductNativeOuterFrame *outer;
    MarvelProductProcessCtor *process;
    MarvelProductGlobalProvider *provider;
    MarvelProductBootOverlayRuntime *overlays;
    const MarvelOriginalBootCompositionRootSourceOps *source;
    MarvelOriginalBootCompositionOps ops;
    uint64_t generation,manager;
    uint64_t offset_visit,ui_visit,debug_visit,splash_counter_visits,splash_hide_visits,effect_visits,source_filter_visits;
    float source_renderer_offset[2];
    const MarvelOriginalEffectSourceOperands *effect_operands;
    const MarvelOriginalEffectSourceOperandOps *effect_operand_ops;
    const MarvelSourceShaderInvocation *effect_invocation;
    const char *effect_key;
    uint64_t effect_identity,effect_outer;
    bool effect_pixel,prepared,failed,filter_bound,filter_adopting,early_filter_adopted;
} MarvelOriginalBootCompositionRoot;
/* Before true render_registration_prepare; ops pointer stays actual root. */
bool marvel_original_boot_composition_root_prepare(MarvelOriginalBootCompositionRoot*,MarvelStage01ProductApplicationOwner*,
    MarvelProductBootRenderRegistration*,MarvelProductNativeOuterFrame*,MarvelProductProcessCtor*,
    MarvelProductBootOverlayRuntime*,const MarvelOriginalBootCompositionRootSourceOps*);
/* After registration prepared, adopt actual early Settings.ApplyFilter
 * already performed in original Paris constructor. Not a new source write. */
bool marvel_original_boot_composition_root_adopt_initial_filter(MarvelOriginalBootCompositionRoot*);
bool marvel_original_boot_composition_root_owns_ui_render(void*,uint64_t);
bool marvel_original_boot_composition_root_display_shader(void*,uint64_t,bool);
bool marvel_original_boot_composition_root_owns_shader(void*,const MarvelProductBootRenderer*,const char*,uint64_t,const MarvelSourceShaderInvocation*,bool);
/* The actual render leaf owns source geometry/parameter/sampler state. Bind
 * real source constants to an actual source interpreter invocation only
 * within same live native draw; never a preview or generic clip replay. */
bool marvel_original_boot_composition_root_effect(MarvelOriginalBootCompositionRoot*,const char*,uint64_t,bool,
    const MarvelOriginalEffectSourceOperands*,const MarvelOriginalEffectSourceOperandOps*,
    MarvelSourceShaderInvocation*,MarvelSourceShaderResult*);
#endif
