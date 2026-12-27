
#ifndef MARVEL_ORIGINAL_SPRITE_PROGRAMS_H
#define MARVEL_ORIGINAL_SPRITE_PROGRAMS_H
#include "marvel_original_sprite_effect.h"
/* Direct mathematical implementation of ONLY the two actual original FNA
 * embedded SpriteEffect SM2 routines. No general SM2 or GPU raster claim. */
typedef struct {
 MarvelCookedBytes bytecode;
 const char *parameter_name;
 uint64_t identity;
 unsigned object_index,register_set,register_index,register_count,instructions;
 bool vertex,accepted;
} MarvelSpriteRoutine;
/* Structural source decode/validation, no native effect/install authority. */
bool marvel_original_sprite_programs_decode(const MarvelSpriteEffectMetadata*,MarvelSpriteRoutine*pixel,MarvelSpriteRoutine*vertex);
typedef struct {
 unsigned type,object_index;
 const uint32_t *object_value;
 const MarvelSpriteRoutine *program;
} MarvelSpriteNativeRenderState;
typedef struct {unsigned type,object_index;const char *mapping;} MarvelSpriteNativeSamplerState;
typedef struct {
 const char *name;unsigned sampler_register,sampler_state_count;
 const MarvelSpriteNativeSamplerState *sampler_states;
} MarvelSpriteNativeSamplerRegister;
typedef struct {
 /* Original #3634 DrawIndexedPrimitives baseVertex=start*4, startIndex0,
    primitiveCount=count*2. Root proves actual current source target and
    slot0 texture/sampler, no custom effect. */
 const void *batch,*device,*vertex_buffer,*index_buffer,*target,*texture,*sampler;
 uint64_t apply_visit,draw_visit,vertex_identity,index_identity,target_identity,texture_identity,sampler_identity;
 unsigned start_sprite,count;
} MarvelSpriteDrawScope;
typedef struct {float clip[4],color[4],uv[2];} MarvelSpriteVertexOutput;
typedef struct {float color[4],uv[2];} MarvelSpriteFragment;
typedef struct MarvelOriginalSpritePrograms MarvelOriginalSpritePrograms;
typedef struct {
 void *ctx;
 /* Actual reached #2810 native creation on same real source device and
    backend. Source metadata/host fixtures alone cannot satisfy this. */
 bool (*owns_create)(void*,const MarvelOriginalSpritePrograms*,const MarvelOriginalSpriteEffect*,uint64_t);
 /* Retain source physical program objects in actual original large-object
    order (pixel then vertex), exact supplied bytes/routine identity. */
 bool (*retain_shader)(void*,MarvelOriginalSpritePrograms*,const MarvelSpriteRoutine*,uint64_t*);
 bool (*owns_shader)(void*,const MarvelOriginalSpritePrograms*,const MarvelSpriteRoutine*,uint64_t);
 bool (*owns_native)(void*,const MarvelOriginalSpritePrograms*,const MarvelOriginalSpriteEffect*,uint64_t);
 bool (*owns_select)(void*,const MarvelOriginalSpritePrograms*,const MarvelOriginalSpriteEffect*,const MarvelOriginalEffectTechnique*);
 /* Original #3633 actual viewport read after state and buffer writes, same
    real SpriteBatch transform. This callback authenticates exact source operands. */
 bool (*owns_matrix_write)(void*,const MarvelOriginalSpritePrograms*,const void*,uint64_t,const float*,unsigned,unsigned);
 /* #2923 actual parent pass/current technique, same source matrix visit,
    source plain Effect.OnApply literal-ret, actual native apply occurrence. */
 bool (*owns_apply)(void*,const MarvelOriginalSpritePrograms*,const MarvelOriginalSpriteEffect*,const MarvelOriginalEffectPass*,uint64_t matrix_visit,uint64_t apply_visit);
 /* Native backend binds these exact source routines/constants and retains
    actual current source state (not a flag pretending a GPU submission). */
 bool (*activate)(void*,MarvelOriginalSpritePrograms*,const MarvelOriginalEffectStateChanges*,const uint32_t*,uint64_t);
 bool (*owns_active)(void*,const MarvelOriginalSpritePrograms*,uint64_t);
 /* Original #3634 real Texture[0] set, current built-in pass (customEffect
    NULL), actual same source DrawIndexedPrimitives/VB/IB/target authority. */
 bool (*owns_draw)(void*,const MarvelOriginalSpritePrograms*,const MarvelSpriteDrawScope*);
 bool (*owns_vertex)(void*,const MarvelOriginalSpritePrograms*,const MarvelSpriteDrawScope*,unsigned,const uint8_t*,size_t);
 bool (*owns_fragment)(void*,const MarvelOriginalSpritePrograms*,const MarvelSpriteDrawScope*,const MarvelSpriteFragment*);
 /* Actual current device sampler0 and texture0 physical source sample.
    No guessed filter or synthetic texture data in these routines. */
 bool (*sample)(void*,const MarvelOriginalSpritePrograms*,const MarvelSpriteDrawScope*,float,float,float rgba[4]);
} MarvelOriginalSpriteProgramOps;
struct MarvelOriginalSpritePrograms {
 const MarvelOriginalSpriteProgramOps *ops;
 MarvelOriginalSpriteEffect *effect;
 const MarvelSpriteEffectMetadata *metadata;
 uint64_t native_identity,generation,source_identity,device_identity,batch_identity;
 MarvelSpriteRoutine pixel,vertex;
 uint32_t texture_object,matrix_words[16],applied_matrix[16],shader_objects[2];
 MarvelSpriteNativeRenderState render_states[2];
 MarvelSpriteNativeSamplerState sampler_state;
 MarvelSpriteNativeSamplerRegister sampler_register;
 const MarvelOriginalEffectTechnique *current_technique;
 uint64_t matrix_visit,applied_matrix_visit,apply_visit,pending_apply;
 bool preparing,prepared,selected,applying,applied,failed;
};
/* Native CreateEffect provider; root returns p and same actual id to R122. */
bool marvel_original_sprite_programs_prepare(MarvelOriginalSpritePrograms*,const MarvelOriginalSpriteProgramOps*,MarvelOriginalSpriteEffect*,uint64_t);
bool marvel_original_sprite_programs_owns(const MarvelOriginalSpritePrograms*,const MarvelOriginalSpriteEffect*,uint64_t);
bool marvel_original_sprite_programs_read_values(MarvelOriginalSpritePrograms*,const MarvelOriginalSpriteEffect*,unsigned,uint32_t**,size_t*);
bool marvel_original_sprite_programs_owns_values(const MarvelOriginalSpritePrograms*,const MarvelOriginalSpriteEffect*,unsigned,const uint32_t*,size_t);
bool marvel_original_sprite_programs_select(MarvelOriginalSpritePrograms*,MarvelOriginalSpriteEffect*,const MarvelOriginalEffectTechnique*);
/* Exact source #3633 writes direct MatrixTransform values, not SetValue. */
bool marvel_original_sprite_programs_write_matrix(MarvelOriginalSpritePrograms*,const void*batch,uint64_t,const float transform[16],unsigned width,unsigned height);
bool marvel_original_sprite_programs_apply(MarvelOriginalSpritePrograms*,MarvelOriginalSpriteEffect*,const MarvelOriginalEffectPass*,uint64_t matrix_visit,uint64_t apply_visit);
/* Source stage outputs only; renderer's actual clipping/raster/blending and
    physical presentation remain independent source-authorized work. */
bool marvel_original_sprite_programs_vertex(const MarvelOriginalSpritePrograms*,const MarvelSpriteDrawScope*,unsigned vertex_index,const uint8_t packed_vertex[24],size_t,MarvelSpriteVertexOutput*);
bool marvel_original_sprite_programs_pixel(const MarvelOriginalSpritePrograms*,const MarvelSpriteDrawScope*,const MarvelSpriteFragment*,float rgba[4]);
#endif
