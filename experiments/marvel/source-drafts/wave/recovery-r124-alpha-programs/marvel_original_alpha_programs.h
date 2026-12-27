
#ifndef MARVEL_ORIGINAL_ALPHA_PROGRAMS_H
#define MARVEL_ORIGINAL_ALPHA_PROGRAMS_H
#include "marvel_original_alpha_test_effect.h"
/* Only the supplied embedded FNA AlphaTestEffect's 8 shaders and 2 selector
 * preshaders. Native source math, not generic SM2/PRES or GPU rasterization. */
typedef struct {MarvelCookedBytes bytes;uint64_t identity;unsigned object;bool vertex,preshader,accepted;} MarvelAlphaRoutine;
typedef struct {float wvp[16],diffuse[4],fog_vector[4],alpha_test[4],fog_color[3];} MarvelAlphaConstants;
typedef struct {float clip[4],color[4],uv[2],fog;} MarvelAlphaVertexResult;
typedef struct {float color[4],uv[2],fog;} MarvelAlphaFragment;
typedef struct {float rgba[4];bool discarded;} MarvelAlphaPixelResult;
typedef struct MarvelOriginalAlphaPrograms MarvelOriginalAlphaPrograms;
typedef struct {
 void *ctx;
 bool (*owns_create)(void*,const MarvelOriginalAlphaPrograms*,const MarvelOriginalAlphaTestEffect*,uint64_t);
 bool (*retain_program)(void*,MarvelOriginalAlphaPrograms*,const MarvelAlphaRoutine*,uint64_t*);
 bool (*owns_program)(void*,const MarvelOriginalAlphaPrograms*,const MarvelAlphaRoutine*,uint64_t);
 bool (*owns_native)(void*,const MarvelOriginalAlphaPrograms*,const MarvelOriginalAlphaTestEffect*,uint64_t);
 bool (*owns_select)(void*,const MarvelOriginalAlphaPrograms*,const MarvelOriginalAlphaTestEffect*,const MarvelOriginalEffectTechnique*);
 /* Actual source #3008 OnApply completed with real native parameter writes,
    then actual #2815 source Apply occurrence. No invented flags or constants. */
 bool (*owns_apply)(void*,const MarvelOriginalAlphaPrograms*,const MarvelOriginalAlphaTestEffect*,const MarvelOriginalEffectPass*,uint64_t);
 bool (*activate)(void*,MarvelOriginalAlphaPrograms*,const MarvelAlphaRoutine*,const MarvelAlphaRoutine*,const MarvelAlphaConstants*,uint64_t);
 bool (*owns_active)(void*,const MarvelOriginalAlphaPrograms*,uint64_t);
 /* Actual current source custom AlphaTest pass and real native input/target/
    texture/sampler. No draw inferred from shader selection alone. */
 bool (*owns_draw)(void*,const MarvelOriginalAlphaPrograms*,const void*,uint64_t);
 bool (*owns_vertex)(void*,const MarvelOriginalAlphaPrograms*,const void*,const uint8_t*,size_t);
 bool (*owns_fragment)(void*,const MarvelOriginalAlphaPrograms*,const void*,const MarvelAlphaFragment*);
 bool (*sample)(void*,const MarvelOriginalAlphaPrograms*,const void*,float,float,float[4]);
} MarvelOriginalAlphaProgramOps;
struct MarvelOriginalAlphaPrograms {
 const MarvelOriginalAlphaProgramOps *ops;
 MarvelOriginalAlphaTestEffect *effect;
 const MarvelAlphaMetadata *metadata;
 MarvelAlphaRoutine routines[13];
 uint32_t values[12][32]; /* actual native MojoShader source parameter backing */
 const MarvelOriginalEffectTechnique *current_technique;
 const MarvelAlphaRoutine *active_vertex,*active_pixel;
 struct {unsigned type;const MarvelAlphaRoutine *selector;} render[2];
 struct {const char*name,*mapping;unsigned sampler_register,state_type,object_index;} sampler;
 MarvelAlphaConstants constants;
 uint64_t native_identity,generation,source_identity,device_identity,apply_visit,pending_apply;
 bool preparing,prepared,selected,applying,applied,failed;
};
/* Structural validation of exact original resource and all shader/PRES spans. */
bool marvel_original_alpha_programs_decode(const MarvelAlphaMetadata*,MarvelAlphaRoutine out[13]);
/* Source constructor bridge, actual root returns p/native id to R121. */
bool marvel_original_alpha_programs_prepare(MarvelOriginalAlphaPrograms*,const MarvelOriginalAlphaProgramOps*,MarvelOriginalAlphaTestEffect*,uint64_t);
bool marvel_original_alpha_programs_owns(const MarvelOriginalAlphaPrograms*,const MarvelOriginalAlphaTestEffect*,uint64_t);
bool marvel_original_alpha_programs_read_values(MarvelOriginalAlphaPrograms*,const MarvelOriginalAlphaTestEffect*,unsigned,uint32_t**,size_t*);
bool marvel_original_alpha_programs_owns_values(const MarvelOriginalAlphaPrograms*,const MarvelOriginalAlphaTestEffect*,unsigned,const uint32_t*,size_t);
bool marvel_original_alpha_programs_select(MarvelOriginalAlphaPrograms*,MarvelOriginalAlphaTestEffect*,const MarvelOriginalEffectTechnique*);
/* Exact selector PRES math; padded source arrays, actual ShaderIndex word.
 * Structural helper, no source state change. */
bool marvel_original_alpha_variants(const uint32_t vs_array[4],const uint32_t vs_indices[32],const uint32_t ps_array[4],const uint32_t ps_indices[32],uint32_t shader_index,unsigned*vs,unsigned*ps);
/* Pure math for host source fixture; product calls guarded wrappers below. */
bool marvel_original_alpha_vertex_math(unsigned,const MarvelAlphaConstants*,const uint8_t*,size_t,MarvelAlphaVertexResult*);
bool marvel_original_alpha_pixel_math(unsigned,const MarvelAlphaConstants*,const MarvelAlphaFragment*,const float sample[4],MarvelAlphaPixelResult*);
bool marvel_original_alpha_programs_apply(MarvelOriginalAlphaPrograms*,MarvelOriginalAlphaTestEffect*,const MarvelOriginalEffectPass*,uint64_t);
bool marvel_original_alpha_programs_vertex(const MarvelOriginalAlphaPrograms*,const void*actual_draw,uint64_t apply_visit,const uint8_t*,size_t,MarvelAlphaVertexResult*);
bool marvel_original_alpha_programs_pixel(const MarvelOriginalAlphaPrograms*,const void*actual_draw,uint64_t apply_visit,const MarvelAlphaFragment*,MarvelAlphaPixelResult*);
#endif
