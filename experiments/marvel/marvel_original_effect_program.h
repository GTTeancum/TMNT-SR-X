#ifndef MARVEL_ORIGINAL_EFFECT_PROGRAM_H
#define MARVEL_ORIGINAL_EFFECT_PROGRAM_H
#include "cooked_scene_read.h"
/* Original retained D3D9 SM3 vertex/pixel source programs. CPU execution
 * is mathematical shader-model translation; not a claim of bit-identical
 * proprietary GPU transcendental precision, driver rasterization or DSP. */
enum {MARVEL_SOURCE_EFFECT_COUNT=9,MARVEL_SOURCE_SHADER_CONST=32,MARVEL_SOURCE_SHADER_INPUT=16,MARVEL_SOURCE_SHADER_OUTPUT=16,MARVEL_SOURCE_SHADER_PARAMS=12};
typedef struct {float c[4];} MarvelShaderVec;
typedef struct {const char*name;uint16_t register_set,index,count;} MarvelShaderParameter;
typedef struct {
    MarvelCookedBytes bytecode;
    MarvelShaderParameter parameters[MARVEL_SOURCE_SHADER_PARAMS];size_t parameter_count,instructions;
    uint8_t input_mask[MARVEL_SOURCE_SHADER_INPUT],output_mask[MARVEL_SOURCE_SHADER_OUTPUT];
    uint8_t input_semantic[MARVEL_SOURCE_SHADER_INPUT],input_semantic_index[MARVEL_SOURCE_SHADER_INPUT];
    uint8_t output_semantic[MARVEL_SOURCE_SHADER_OUTPUT],output_semantic_index[MARVEL_SOURCE_SHADER_OUTPUT];
    uint8_t sampler_mask;
    bool pixel,accepted;
} MarvelSourceShaderProgram;
typedef struct {
    MarvelShaderVec input[MARVEL_SOURCE_SHADER_INPUT],constants[MARVEL_SOURCE_SHADER_CONST];
    uint8_t input_mask[MARVEL_SOURCE_SHADER_INPUT],constant_mask[MARVEL_SOURCE_SHADER_CONST];
    uint8_t samplers;
    void *sample_ctx;
    bool (*sample)(void*,unsigned,float,float,MarvelShaderVec*);
} MarvelSourceShaderInvocation;
typedef struct {
    MarvelShaderVec output[MARVEL_SOURCE_SHADER_OUTPUT];
    uint8_t mask[MARVEL_SOURCE_SHADER_OUTPUT];
    bool discarded;
} MarvelSourceShaderResult;
typedef struct {
    MarvelCookedBytes raw;
    MarvelSourceShaderProgram vertex,pixel;
    bool accepted;
} MarvelOriginalEffectProgram;
bool marvel_original_effect_decode(MarvelOriginalEffectProgram*,MarvelCookedBytes);
bool marvel_source_shader_bind_constant(const MarvelSourceShaderProgram*,MarvelSourceShaderInvocation*,const char*,const MarvelShaderVec*,size_t);
bool marvel_source_shader_bind_sampler(const MarvelSourceShaderProgram*,MarvelSourceShaderInvocation*,const char*);
bool marvel_source_shader_execute(const MarvelSourceShaderProgram*,const MarvelSourceShaderInvocation*,MarvelSourceShaderResult*);
/* Original point-clamp sampler for an actual retained native RGBA8 source
 * surface, normalized shader texture coordinates (no interpolation guess). */
typedef struct {const uint32_t *rgba;size_t width,height,stride;} MarvelSourceShaderSurface;
bool marvel_source_shader_point_clamp(const MarvelSourceShaderSurface*,float,float,MarvelShaderVec*);
#endif
