
#ifndef MARVEL_ORIGINAL_EFFECT_PARAMETERS_H
#define MARVEL_ORIGINAL_EFFECT_PARAMETERS_H
#include "marvel_original_effect_owner.h"
#define MARVEL_FNA_EFFECT_ROWS 16
#define MARVEL_FNA_EFFECT_ALLOCS 64
/* Actual Effect Framework parameter table, distinct from per-stage CTAB.
 * Narrow nine original effects: one technique/pass, no annotation/array/
 * struct values, numeric float parameters and zero-state sampler2D rows. */
typedef struct MarvelOriginalEffectRawParameter {
 const char *name;
 uint32_t type_offset,value_offset;
 uint8_t source_type,source_class,rows,columns,elements,value_count;
 uint32_t initial_bits[16]; /* source MojoShader padded float values */
 bool sampler;
} MarvelOriginalEffectRawParameter;
typedef struct MarvelOriginalEffectMetadata {
 MarvelCookedBytes raw;
 MarvelOriginalEffectRawParameter params[MARVEL_FNA_EFFECT_ROWS];
 const char *technique_name,*pass_name;
 MarvelCookedBytes vertex,pixel;
 size_t raw_count,visible_count,sampler_count;
 bool complete;
} MarvelOriginalEffectMetadata;
bool marvel_original_effect_metadata_decode(MarvelOriginalEffectMetadata*,const MarvelOriginalEffectProgram*);
typedef struct MarvelOriginalEffectParameterCollection MarvelOriginalEffectParameterCollection;
typedef struct MarvelOriginalEffectParameter {
 const MarvelOriginalEffectRawParameter *source;
 const char *name,*semantic; /* FNA normalizes actual NULL semantic to empty */
 uint64_t identity,value_identity,annotation_list,annotations;
 float values[16]; /* same actual mutable native parameter storage */
 size_t value_bytes,writes;
 uint8_t parameter_class,parameter_type,rows,columns;
 bool constructed;
} MarvelOriginalEffectParameter;
typedef enum MarvelOriginalEffectAllocationKind {
 MOE_META=1,MOE_VALUES,MOE_PARAM_LIST,MOE_ANNOTATION_LIST,MOE_ANNOTATIONS,MOE_PARAM,
 MOE_PARAMETER_COLLECTION,MOE_TECHNIQUE_LIST,MOE_PASS_LIST,MOE_PASS_ANNOTATION_LIST,
 MOE_PASS_ANNOTATIONS,MOE_PASS,MOE_PASS_COLLECTION,MOE_TECHNIQUE_ANNOTATION_LIST,
 MOE_TECHNIQUE_ANNOTATIONS,MOE_TECHNIQUE,MOE_TECHNIQUE_COLLECTION,MOE_STATE_CHANGES
} MarvelOriginalEffectAllocationKind;
typedef enum {MOE_SET_MATRIX=1,MOE_SET_VECTOR4} MarvelOriginalEffectSetKind;
typedef struct MarvelOriginalEffectParameterOps {
 void *ctx;
 /* Actual Effect source identity/raw/native entry and original samplerMap
    constructor; during FNA #2817 before cache publication, or retained exact
    typed cache owner. No CTAB-derived source Effect identity. */
 bool (*owns_effect)(void*,const MarvelOriginalEffectParameterCollection*,bool constructing);
 bool (*retain)(void*,MarvelOriginalEffectParameterCollection*,MarvelOriginalEffectAllocationKind,const void*,unsigned,uint64_t*);
 bool (*owns_allocation)(void*,const MarvelOriginalEffectParameterCollection*,MarvelOriginalEffectAllocationKind,const void*,unsigned,uint64_t);
 /* Exact synchronous actual Shader.Load/FindParameter/SetValue source
    occurrence, including actual source input operands for setter. */
 bool (*owns_find)(void*,const MarvelOriginalEffectParameterCollection*,const void*,uint64_t,const char*);
 bool (*owns_set)(void*,const MarvelOriginalEffectParameterCollection*,const void*,uint64_t,const MarvelOriginalEffectParameter*,MarvelOriginalEffectSetKind,const float*,size_t);
} MarvelOriginalEffectParameterOps;
typedef struct MarvelOriginalEffectAllocation {
 const void *object;
 uint64_t identity;
 MarvelOriginalEffectAllocationKind kind;
 unsigned ordinal;
} MarvelOriginalEffectAllocation;
typedef struct MarvelOriginalEffectStateChanges {
 unsigned render_count;
 const void *render;
 unsigned sampler_count;
 const void *sampler;
 unsigned vertex_sampler_count;
 const void *vertex_sampler;
} MarvelOriginalEffectStateChanges;
typedef struct MarvelOriginalEffectPass {
 uint64_t identity,annotation_list,annotations;
 const char *name;
 unsigned index;
} MarvelOriginalEffectPass;
typedef struct MarvelOriginalEffectTechnique {
 uint64_t identity,annotation_list,annotations,pass_list,pass_collection;
 const char *name;
 MarvelOriginalEffectPass pass;
} MarvelOriginalEffectTechnique;
struct MarvelOriginalEffectParameterCollection {
 const MarvelOriginalEffectParameterOps *ops;
 const MarvelOriginalEffectOwner *physical_owner;
 const MarvelOriginalEffectEntry *entry;
 const void *source_effect;
 uint64_t source_identity,sampler_map_identity,generation,last_visit;
 MarvelOriginalEffectMetadata metadata;
 MarvelOriginalEffectParameter parameters[MARVEL_FNA_EFFECT_ROWS];
 uint64_t metadata_identity,parameter_list,parameter_collection,technique_list,technique_collection,state_changes_identity;
 MarvelOriginalEffectTechnique technique;
 const MarvelOriginalEffectTechnique *current_technique;
 MarvelOriginalEffectStateChanges state_changes;
 MarvelOriginalEffectAllocation allocations[MARVEL_FNA_EFFECT_ALLOCS];
 size_t parameter_count,allocation_count;
 bool constructing,constructed,failed;
};
bool marvel_original_effect_parameters_construct(MarvelOriginalEffectParameterCollection*,const MarvelOriginalEffectParameterOps*,const MarvelOriginalEffectOwner*,const MarvelOriginalEffectEntry*,const void*,uint64_t,uint64_t);
bool marvel_original_effect_parameters_owns(const MarvelOriginalEffectParameterCollection*,const void*,uint64_t);
bool marvel_original_effect_parameters_find(MarvelOriginalEffectParameterCollection*,const void*,uint64_t,const char*,MarvelOriginalEffectParameter**);
bool marvel_original_effect_parameters_set_matrix(MarvelOriginalEffectParameterCollection*,const void*,uint64_t,MarvelOriginalEffectParameter*,const float[16]);
bool marvel_original_effect_parameters_set_vector4(MarvelOriginalEffectParameterCollection*,const void*,uint64_t,MarvelOriginalEffectParameter*,const float[4]);
#endif
