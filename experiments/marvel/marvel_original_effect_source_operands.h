#ifndef MARVEL_ORIGINAL_EFFECT_SOURCE_OPERANDS_H
#define MARVEL_ORIGINAL_EFFECT_SOURCE_OPERANDS_H
#include "marvel_original_effect_owner.h"

/* Actual source renderer supplies the effective matrix after the reached
 * Renderer.Begin / Shader.ApplyData source ordering. These values are not
 * guessed from native surface dimensions or hardcoded shader constants. */
typedef enum MarvelOriginalEffectMatrixSource {
 MARVEL_EFFECT_MATRIX_RENDERER_BEGIN=1,
 MARVEL_EFFECT_MATRIX_SHADER_DATA=2
} MarvelOriginalEffectMatrixSource;
typedef struct MarvelOriginalEffectSampler {
 const void *source_texture,*native_backing;
 uint64_t resource,lease;
 uint32_t source_width,source_height;
} MarvelOriginalEffectSampler;
typedef struct MarvelOriginalEffectSourceOperands {
 const void *actual_shader_data;
 uint64_t effect_generation,apply_generation;
 MarvelOriginalEffectMatrixSource matrix_source;
 float world_view_projection[16]; /* actual FNA Matrix rows M11..M44 */
 uint8_t diffuse_rgba[4],text_rgba[4],text2_rgba[4],text_outline_rgba[4],flash_rgba[4],outline_rgba[4];
 float texture_size[2]; /* actual ShaderData.TextureSize, not native padded slice */
 float gradient_y,game_resolution[2],display_resolution[2],game_scale;
 int32_t palette_id,flash_mode,frame_rect[4]; /* source x,y,width,height */
 bool smooth,is8way,horizontal_flipped,vertical_flipped,warp_enabled;
 MarvelOriginalEffectSampler texture,palette;
} MarvelOriginalEffectSourceOperands;
typedef struct MarvelOriginalEffectSourceOperandOps {
 void *ctx;
 /* Real reached source renderer visit ties exact effective shader data,
  * generation, matrix source and source parameter values to native effect. */
 bool (*owns_apply)(void *,const MarvelOriginalEffectOwner*,const char*,uint64_t,const MarvelOriginalEffectSourceOperands*,bool pixel);
 /* Independently authenticate actual source texture identity, backing and
  * retained lease (including actual source logical texture dimensions). */
 bool (*owns_sampler)(void *,const MarvelOriginalEffectOwner*,const char*,uint64_t,const MarvelOriginalEffectSourceOperands*,unsigned,const MarvelOriginalEffectSampler*);
 bool (*sample)(void*,unsigned,float,float,MarvelShaderVec*);
} MarvelOriginalEffectSourceOperandOps;
/* Source owner prepares real vertex/input registers independently. This
 * binds all and only the actual accepted CTAB constants/samplers into
 * invocation, preserving source data and renderer ownership. No execution,
 * stock shader substitution, or geometry/material fallback. */
bool marvel_original_effect_bind_source_operands(const MarvelOriginalEffectOwner*,const char*,uint64_t,
 const MarvelOriginalEffectSourceOperands*,const MarvelOriginalEffectSourceOperandOps*,bool pixel,MarvelSourceShaderInvocation*);
#endif
