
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
