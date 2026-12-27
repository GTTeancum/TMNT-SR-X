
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
