#ifndef MARVEL_PROLOGUE_STATIC_DRAW_H
#define MARVEL_PROLOGUE_STATIC_DRAW_H
#include "marvel_product_prologue_texture.h"
#include "marvel_prologue_first_static_backing.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueStaticCameraDraw {
 const Scene *scene;
 const void *camera;
 C3D_RenderTarget *target;
 uint64_t context,scene_identity,camera_identity,outer,visit;
 unsigned width,height;
 int viewport_x,viewport_y;
 unsigned viewport_width,viewport_height;
 float offset_x,offset_y;
 float source_world[16],source_projection[16]; /* row-major, source matrix before WVP multiply */
 bool has_forced_tint;
 uint8_t forced_tint[4];
} MarvelPrologueStaticCameraDraw;
typedef struct MarvelPrologueStaticDrawOps {
 void *ctx;
 /* Actual source wrapper.Texture getter and same source row's distinct underlying typed cache object.
    No load at render, no physical atlas passed in place of logical source identities. */
 bool (*read_logical)(void*,const MarvelProloguePhysicalTexture*,const MarvelPrologueTextureLease*,
     const MarvelPrologueFirstStaticBacking**,const MarvelPrologueFirstStaticLogical**);
 /* Actual registered current Stage camera render visit after #13228 target/viewport/Begin/Offset. */
 bool (*read_actual_camera_draw)(void*,const MarvelProloguePhysicalTexture*,MarvelPrologueStaticCameraDraw*);
 /* Independent live source registry/actor/lease/same camera target and current reached source RenderList item.
    Verify actual source world/projection/Offset, PointClamp, SimpleShader, opaque normal blend, active depth
    and native reverse-depth GEQUAL write/color masks with clear0; no forced native sampler/palette scope.
    Must prove same scoped draw before and after native flush, not just echo caller's struct. */
 bool (*owns_actual_draw)(void*,const MarvelProloguePhysicalTexture*,const MarvelPrologueTextureLease*,
      const MarvelPrologueFirstStaticBacking*,const MarvelPrologueFirstStaticLogical*,
      const MarvelPrologueStaticCameraDraw*,float priority);
} MarvelPrologueStaticDrawOps;
/* Exact MarvelPrologueTextureOps.draw_texture signature; callback context is the actual source root's ops
   (or an explicit forwarding adapter). This is only a reached leaf, not a target/presenter or frame owner. */
bool marvel_prologue_first_static_draw(void*,MarvelProloguePhysicalTexture*,const MarvelPrologueTextureLease*,
     float,float,float,float,float,float,float,float,float,float,float,unsigned,const uint8_t[4],float);
#endif
#endif
