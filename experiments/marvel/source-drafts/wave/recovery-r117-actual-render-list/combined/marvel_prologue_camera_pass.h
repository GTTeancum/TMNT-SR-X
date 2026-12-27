#ifndef MARVEL_PROLOGUE_CAMERA_PASS_H
#define MARVEL_PROLOGUE_CAMERA_PASS_H
#include "marvel_prologue_scene_lifecycle.h"
#include "marvel_stage01_product_boot_renderer.h"
#include "marvel_prologue_static_draw.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueCameraPass MarvelPrologueCameraPass;
typedef enum MarvelPrologueCameraPassVisit {
 MPCP_START_RENDER=1,MPCP_BEGIN_WORLD,MPCP_END_WORLD,MPCP_RESTORE_PARENT,MPCP_DISPOSE_TARGET,MPCP_BEGIN_PARENT,MPCP_COPY_CAMERA,MPCP_BEGIN_HUD_OUTPUT,MPCP_COPY_HUD_OUTPUT,MPCP_CHECK_WIPE_OUTPUT,MPCP_BEGIN_WIPE_OUTPUT,MPCP_COPY_WIPE_OUTPUT
} MarvelPrologueCameraPassVisit;
typedef enum MarvelPrologueCameraPassPhase {
 MPCP_EMPTY=0,MPCP_TARGET_READY,MPCP_WORLD_OPEN,MPCP_WORLD_ENDED,MPCP_PARENT_RESTORED,MPCP_RETIRED
} MarvelPrologueCameraPassPhase;
typedef struct MarvelPrologueRendererSaved {
 C3D_RenderTarget *target;
 float projection[16];
 int viewport_x,viewport_y,viewport_w,viewport_h;
 uint8_t clear_color[4];
} MarvelPrologueRendererSaved;
typedef struct MarvelPrologueRendererBasis {
 float position_x,position_y,angle;
 bool editor,forced_sampler,actual_simple_effect;
} MarvelPrologueRendererBasis;
typedef struct MarvelPrologueRenderListItem {
 const MarvelProloguePhysicalTexture *actor;
 uint64_t visit;
 float priority;
 bool normal,has_forced_tint;
 uint8_t forced_tint[4];
} MarvelPrologueRenderListItem;
typedef struct MarvelPrologueCameraPassOps {
 void *ctx;
 /* Actual source stage/scene/camera current identities and reached #13228 branch in the same outer.
    Never qualify the standalone #2307 reader-only scope as an initialized active Stage. */
 bool (*owns_visit)(void*,const MarvelPrologueCameraPass*,MarvelPrologueCameraPassVisit,uint64_t);
 bool (*read_start_arguments)(void*,const MarvelPrologueCameraPass*,unsigned*,unsigned*,unsigned*,unsigned*);
 /* Actual saved CurrentRenderTarget/Projection/Viewport at #13228 entry and ClearColor before Scene overrides. */
 bool (*read_saved_renderer)(void*,const MarvelPrologueCameraPass*,MarvelPrologueRendererSaved*);
 /* #12947 property setters in the actual camera; owner retains the physical target through real Uninit. */
 bool (*store_target)(void*,MarvelPrologueCameraPass*,C3D_RenderTarget*,uint64_t*);
 bool (*store_viewport)(void*,MarvelPrologueCameraPass*,int,int,int,int);
 bool (*store_projection)(void*,MarvelPrologueCameraPass*,const float[16]);
 bool (*owns_target)(void*,const MarvelPrologueCameraPass*);
 /* Actual #13228 SetRenderTarget and #15549 Begin source operands and retained simple-effect state.
    publish_world must execute/publish actual renderer Current* / ApplyRenderMatrix / Offset on the real Renderer,
    not simply accept the computed values. Native pass performs direct backend operations once. */
 bool (*read_basis)(void*,const MarvelPrologueCameraPass*,MarvelPrologueRendererBasis*);
 bool (*publish_world)(void*,MarvelPrologueCameraPass*,const MarvelPrologueStaticCameraDraw*,const uint8_t[4]);
 bool (*owns_world)(void*,const MarvelPrologueCameraPass*);
 bool (*publish_end)(void*,MarvelPrologueCameraPass*); /* #15551/#15552 End(false), target is retained */
 /* Real #16540 RenderList currently yielded normal source item, descending Priority/ascending insertion Index.
    Do not infer from actor list index or draw all scene actors outside this source item visit. */
 bool (*read_item)(void*,const MarvelPrologueCameraPass*,const MarvelProloguePhysicalTexture*,MarvelPrologueRenderListItem*);
 bool (*owns_item)(void*,const MarvelPrologueCameraPass*,const MarvelPrologueRenderListItem*);
 /* #13228 later 0x372 ONLY after real camera RenderHUDWrapped/HUD/overlay/wipe and End(true) tail.
    Qualify actual original saved target/projection restore and cleared camera list index. */
 bool (*owns_restore)(void*,const MarvelPrologueCameraPass*);
 bool (*publish_restore)(void*,MarvelPrologueCameraPass*,const MarvelPrologueRendererSaved*);
 /* Actual #12940 GameCamera2d.Uninit target Dispose BEFORE Targets.Clear/HUD=null/base, no active renderer use. */
 bool (*owns_dispose)(void*,const MarvelPrologueCameraPass*,uint64_t completed_frame);
 bool (*clear_target)(void*,MarvelPrologueCameraPass*);
} MarvelPrologueCameraPassOps;
struct MarvelPrologueCameraPass {
 const MarvelPrologueCameraPassOps *ops;
 MarvelProductBootRenderer *renderer;
 MarvelPrologueSceneLifecycle *life;
 MarvelProloguePhysicalCamera *camera;
 C3D_RenderTarget *target; /* actual source camera RenderTarget backing, distinct from parent */
 uint64_t target_identity,outer,visit,world_ends;
 unsigned width,height;
 MarvelPrologueRendererSaved saved;
 MarvelPrologueStaticCameraDraw view;
 MarvelPrologueCameraPassPhase phase;
 bool failed;
};
bool marvel_prologue_camera_pass_start(MarvelPrologueCameraPass*,const MarvelPrologueCameraPassOps*,
    MarvelProductBootRenderer*,MarvelPrologueSceneLifecycle*,MarvelProloguePhysicalCamera*,uint64_t);
bool marvel_prologue_camera_pass_begin(MarvelPrologueCameraPass*,uint64_t);
bool marvel_prologue_camera_pass_end(MarvelPrologueCameraPass*,uint64_t);
bool marvel_prologue_camera_pass_restore(MarvelPrologueCameraPass*,uint64_t);
/* R113 camera view + same actual RenderList item/native state (root still owns actual logical texture join). */
bool marvel_prologue_camera_pass_static_view(void*,const MarvelProloguePhysicalTexture*,MarvelPrologueStaticCameraDraw*);
bool marvel_prologue_camera_pass_owns_static(void*,const MarvelProloguePhysicalTexture*,const MarvelPrologueStaticCameraDraw*,float);
bool marvel_prologue_camera_pass_dispose(MarvelPrologueCameraPass*,uint64_t visit,uint64_t completed_frame);
#endif
#endif

#if defined(TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT) && !defined(MARVEL_PROLOGUE_CAMERA_COMPOSITE_H)
#define MARVEL_PROLOGUE_CAMERA_COMPOSITE_H
typedef struct MarvelPrologueCameraComposite {
 uint64_t outer,begin_visit,copy_visit;
 const void *main_shader,*main_data;
 float world[16],projection[16];
} MarvelPrologueCameraComposite;
typedef struct MarvelPrologueCameraCompositeRead {
 const void *main_shader,*main_data;
 C3D_RenderTarget *source,*destination;
 float world[16],projection[16],total_scale,offset_x,offset_y;
 int camera_index,view_x,view_y,view_w,view_h;
 bool editor,forced_sampler,point_clamp,source_simple,depth,has_forced_tint;
 uint8_t diffuse[4],forced_tint[4];
} MarvelPrologueCameraCompositeRead;
typedef struct MarvelPrologueCameraCompositeOps {
 void *ctx;
 /* Actual #13228 0x3b6 Begin after parent restore, source MainShader and data
    white assigned, source #15541 matrix from retained renderer, viewport. */
 bool (*read_main_basis)(void*,const MarvelPrologueCameraPass*,
                         MarvelPrologueRendererBasis*,const void**,const void**);
 bool (*publish_parent_begin)(void*,const MarvelPrologueCameraPass*,
                               const MarvelPrologueCameraComposite*);
 bool (*owns_parent_begin)(void*,const MarvelPrologueCameraPass*,
                            const MarvelPrologueCameraComposite*);
 /* Actual base.Render + RenderUnderGame completed and current camera index0,
    exact source #13228 0x4ab DrawTexture operands and source effect state. */
 bool (*read_copy)(void*,const MarvelPrologueCameraPass*,
                    const MarvelPrologueCameraComposite*,MarvelPrologueCameraCompositeRead*);
 bool (*owns_copy)(void*,const MarvelPrologueCameraPass*,
                    const MarvelPrologueCameraComposite*,const MarvelPrologueCameraCompositeRead*);
} MarvelPrologueCameraCompositeOps;
bool marvel_prologue_camera_parent_begin(MarvelPrologueCameraPass*,MarvelPrologueCameraComposite*,
                                          const MarvelPrologueCameraCompositeOps*,uint64_t);
bool marvel_prologue_camera_parent_copy(MarvelPrologueCameraPass*,MarvelPrologueCameraComposite*,
                                         const MarvelPrologueCameraCompositeOps*,uint64_t);
#endif

#if defined(TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT) && !defined(MARVEL_PROLOGUE_CAMERA_OVERLAY_OUTPUT_H)
#define MARVEL_PROLOGUE_CAMERA_OVERLAY_OUTPUT_H
typedef enum {MPCO_HUD=0,MPCO_WIPE=1} MarvelPrologueCameraOutputKind;
typedef struct MarvelPrologueCameraOverlayOutputOps MarvelPrologueCameraOverlayOutputOps;
typedef struct MarvelPrologueCameraOverlayOutput {
 const MarvelPrologueCameraOverlayOutputOps *ops;
 const MarvelPrologueCameraComposite *world;
 const void *alpha_mask;
 uint64_t outer,world_copy,begin[2],copy[2],wipe_visit;
 const void *shader[2],*data[2];
 float matrix[2][16];
 bool wipe_checked;
} MarvelPrologueCameraOverlayOutput;
struct MarvelPrologueCameraOverlayOutputOps {
 void *ctx;
 /* Source #13228 0x4dc/0x64d actual End and HUD/WipeShader getter,
    MainShader fallback iff own shader null; selected real Simple only. */
 bool (*read_basis)(void*,const MarvelPrologueCameraPass*,MarvelPrologueCameraOutputKind,
  MarvelPrologueRendererBasis*,const void**,const void**);
 bool (*publish_begin)(void*,const MarvelPrologueCameraPass*,const MarvelPrologueCameraOverlayOutput*,MarvelPrologueCameraOutputKind);
 bool (*owns_begin)(void*,const MarvelPrologueCameraPass*,const MarvelPrologueCameraOverlayOutput*,MarvelPrologueCameraOutputKind);
 /* Source actual #13228 0x611/0x782, real current array target was rendered
    and End completed in same outer, actual current camera index0. */
 bool (*read_copy)(void*,const MarvelPrologueCameraPass*,const MarvelPrologueCameraOverlayOutput*,MarvelPrologueCameraOutputKind,MarvelPrologueCameraCompositeRead*);
 bool (*owns_copy)(void*,const MarvelPrologueCameraPass*,const MarvelPrologueCameraOverlayOutput*,MarvelPrologueCameraOutputKind,const MarvelPrologueCameraCompositeRead*);
 /* Source exact get_AlphaMaskTexture 0x642 at post-HUD branch, actual null
    means no Wipe Begin/Draw. No invented absence. */
 bool (*read_wipe_mask)(void*,const MarvelPrologueCameraPass*,const void**);
 bool (*owns_wipe_mask)(void*,const MarvelPrologueCameraPass*,const void*);
};
bool marvel_prologue_camera_output_begin(MarvelPrologueCameraPass*,MarvelPrologueCameraOverlayOutput*,const MarvelPrologueCameraComposite*,const MarvelPrologueCameraOverlayOutputOps*,MarvelPrologueCameraOutputKind,uint64_t);
bool marvel_prologue_camera_output_copy(MarvelPrologueCameraPass*,MarvelPrologueCameraOverlayOutput*,MarvelPrologueCameraOutputKind,uint64_t);
bool marvel_prologue_camera_output_wipe_branch(MarvelPrologueCameraPass*,MarvelPrologueCameraOverlayOutput*,uint64_t,bool*);
#endif

#if defined(TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT) && !defined(MARVEL_PROLOGUE_CAMERA_RENDER_LIST_H)
#define MARVEL_PROLOGUE_CAMERA_RENDER_LIST_H
typedef struct MarvelPrologueRenderList MarvelPrologueRenderList;
typedef struct MarvelPrologueRenderListEntry {
 const void *sublayer;
 MarvelPrologueLayerItem row; /* only actual primary GO rows */
 MarvelPrologueSceneObjectRef actor;
 uint64_t incarnation;
 size_t insertion;
 float priority;
 uint8_t forced_tint[4],type; /* source types 0 normal, 1 flat, 2 shadow */
 bool has_forced_tint,primary;
} MarvelPrologueRenderListEntry;
typedef enum {MPRL_NONE=0,MPRL_COLLECT,MPRL_NORMAL,MPRL_FLAT,MPRL_SHADOW_DRAW,MPRL_SHADOW_BEGIN,MPRL_SHADOW_END,MPRL_SHADOW_COMPOSITE,MPRL_COLLISION,MPRL_RENDER_PREFIX,MPRL_PLAYFIELD_PREFIX} MarvelPrologueRenderListVisit;
typedef struct MarvelPrologueRenderListOps {
 void *ctx;
 /* Actual source Playfield._renderList and _items ownership, source Monitor
    and exact current selected Scene.Render -> Playfield.Render boundary. */
 bool (*owns_list)(void*,const MarvelPrologueRenderList*);
 bool (*owns_render)(void*,const MarvelPrologueRenderList*);
 /* #16540 after Monitor.Enter, actual Renderer.GetSingleton, Paris.EditorMode,
    EngineSettings.GetSingleton discarded reads, BEFORE Clear. */
 bool (*playfield_prefix)(void*,const MarvelPrologueRenderList*);
 /* #16370 Layer.ShouldRender, short circuit Hidden before ForceHidden.
    begin_layer is original SubLayers getter; tint follows getter and before enumeration. */
 bool (*layer_hidden)(void*,const MarvelPrologueRenderList*,const void*,bool force,bool*);
 bool (*begin_layer)(void*,const MarvelPrologueRenderList*,const void*,const void**);
 bool (*layer_tint)(void*,const MarvelPrologueRenderList*,const void*,bool*,uint8_t[4]);
 bool (*open_layer_enumerator)(void*,const MarvelPrologueRenderList*,const void*,const void**);
 bool (*end_layer)(void*,const MarvelPrologueRenderList*,const void*);
 /* #16458 current GameObjectData.GetGameObject then Active, Initialized,
    #16431 actual editor filters and current Scene.ShouldProcess. No Visible filter. */
 bool (*actor_gate)(void*,const MarvelPrologueRenderList*,const MarvelPrologueLayerItem*,const MarvelPrologueSceneObjectRef*,unsigned gate,bool*);
 /* #16458 actual actor.SubLayers after yielding own primary; null getter
    means no enumeration. Actual nonnull children enumerator is consumed in order. */
 bool (*begin_children)(void*,const MarvelPrologueRenderList*,const MarvelPrologueSceneObjectRef*,const void**);
 bool (*next_child)(void*,const MarvelPrologueRenderList*,const void*,const void**,uint64_t*,bool*);
 bool (*end_children)(void*,const MarvelPrologueRenderList*,const void*);
 /* Actual source virtual priority and Is3D reads at #16372, active item lifetime. */
 bool (*owns_sublayer)(void*,const MarvelPrologueRenderList*,const void*,uint64_t);
 bool (*tile_identity)(void*,const MarvelPrologueRenderList*,const void*,uint64_t*);
 bool (*read_is3d)(void*,const MarvelPrologueRenderList*,bool*);
 bool (*read_can_flat)(void*,const MarvelPrologueRenderList*,const void*,bool*);
 bool (*read_priority)(void*,const MarvelPrologueRenderList*,const void*,bool flat,float*);
 bool (*read_shadow_priority)(void*,const MarvelPrologueRenderList*,float*);
 /* #16376 actual render prefix, source editor getter, ignored ForcedTint
    getter, source ShadowRenderTarget same real Playfield shadow. */
 bool (*read_render_editor)(void*,const MarvelPrologueRenderList*,bool*);
 bool (*read_shadow_state)(void*,const MarvelPrologueRenderList*,const void**);
 bool (*set_tint)(void*,const MarvelPrologueRenderList*,const MarvelPrologueRenderListEntry*);
 bool (*read_shadows)(void*,const MarvelPrologueRenderList*,bool*);
 /* Actual source normal/flat/shadow subtype dispatch, or source RenderList
    Push/Pop/DrawTexture at outer shadow marker. No synthetic no-op. */
 bool (*render_entry)(void*,MarvelPrologueRenderList*,const MarvelPrologueRenderListEntry*,MarvelPrologueRenderListVisit);
 /* #16540 CollisionLayer.ColorTint = Color.FromNonPremultiplied(255,255,255,192),
    followed by actual CollisionLayer.Render even when its own branch returns. */
 bool (*collision_tint)(void*,const MarvelPrologueRenderList*,const void*,const uint8_t[4]);
 bool (*collision_render)(void*,MarvelPrologueRenderList*,const void*);
} MarvelPrologueRenderListOps;
struct MarvelPrologueRenderList {
 const MarvelPrologueRenderListOps*ops;
 MarvelPrologueCameraPass*camera;
 MarvelProloguePlayfieldRuntime*playfield;
 const void*source_list;
 SDL_mutex*monitor;
 MarvelPrologueRenderListEntry*items;
 size_t capacity,used;
 const MarvelPrologueRenderListEntry *current,*marker;
 uint64_t outer,serial,current_visit;
 unsigned layer_visits;
 MarvelPrologueRenderListVisit visit;
 bool prepared,locked,refresh,rendering,failed;
};
bool marvel_prologue_render_list_prepare(MarvelPrologueRenderList*,const MarvelPrologueRenderListOps*,MarvelPrologueCameraPass*,MarvelProloguePlayfieldRuntime*,const void*,SDL_mutex*,MarvelPrologueRenderListEntry*,size_t);
bool marvel_prologue_render_list_run(MarvelPrologueRenderList*);
/* R114 direct callback pair, only actual synchronous primary Texture normal entry. */
bool marvel_prologue_render_list_read_static(void*,const MarvelPrologueCameraPass*,const MarvelProloguePhysicalTexture*,MarvelPrologueRenderListItem*);
bool marvel_prologue_render_list_owns_static(void*,const MarvelPrologueCameraPass*,const MarvelPrologueRenderListItem*);
#endif
