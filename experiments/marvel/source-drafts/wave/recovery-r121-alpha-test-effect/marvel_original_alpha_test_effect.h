
#ifndef MARVEL_ORIGINAL_ALPHA_TEST_EFFECT_H
#define MARVEL_ORIGINAL_ALPHA_TEST_EFFECT_H
#include "marvel_original_effect_parameters.h"
/* The single original embedded FNA AlphaTestEffect resource, not a game
 * effect or generic SM2 parser. Complete metadata does NOT prove execution. */
enum {MARVEL_ALPHA_RAW_PARAMS=12,MARVEL_ALPHA_MANAGED_PARAMS=9,MARVEL_ALPHA_OBJECTS=13,MARVEL_ALPHA_ALLOCS=96};
typedef struct {
 const char *name;
 uint32_t words[32]; /* actual native parameter lanes, scalar arrays padded */
 uint8_t type,source_class,rows,columns,elements,word_count;
} MarvelAlphaRawParam;
typedef struct {
 MarvelCookedBytes bytes;
 uint8_t type;
 bool present,preshader;
} MarvelAlphaRawObject;
typedef struct {
 MarvelCookedBytes raw;
 MarvelAlphaRawParam params[MARVEL_ALPHA_RAW_PARAMS];
 MarvelAlphaRawObject objects[MARVEL_ALPHA_OBJECTS];
 const char *technique,*pass,*sampler_name,*sampler_texture;
 uint8_t vs[4],ps[4],vs_indices[8],ps_indices[8];
 bool complete;
} MarvelAlphaMetadata;
bool marvel_original_alpha_metadata_read(MarvelAlphaMetadata*,MarvelCookedBytes);
/* FNA #2867 array children borrow the parent native value backing.
 * Shape here represents a single actual managed instance, not an array of
 * independent physical native constant blocks. */
typedef struct {
 const char *name,*semantic;
 const uint32_t *values;
 size_t value_bytes;
 uint64_t identity;
 uint8_t rows,columns,parameter_class,parameter_type;
} MarvelAlphaElement;
typedef struct {
 const MarvelAlphaRawParam *raw;
 const char *name,*semantic;
 uint32_t *values; /* actual retained physical parameter backing */
 MarvelAlphaElement elements[8];
 uint64_t identity,value_identity,annotations,annotation_list,element_list,element_collection;
 uint8_t rows,columns,parameter_class,parameter_type,element_count;
 size_t value_bytes;
 const void *texture;
 bool constructed;
} MarvelAlphaParameter;
typedef enum {
 MAE_SAMPLER_MAP=1,MAE_META,MAE_VALUES,MAE_PARAMETER_LIST,MAE_ANNOTATION_LIST,MAE_ANNOTATIONS,
 MAE_PARAMETER,MAE_ELEMENT_LIST,MAE_ELEMENT,MAE_ELEMENT_COLLECTION,MAE_SAMPLER_ENTRY,
 MAE_PARAMETER_COLLECTION,MAE_TECHNIQUE_LIST,MAE_PASS_LIST,MAE_PASS_ANNOTATION_LIST,MAE_PASS_ANNOTATIONS,
 MAE_PASS,MAE_PASS_COLLECTION,MAE_TECHNIQUE_ANNOTATION_LIST,MAE_TECHNIQUE_ANNOTATIONS,
 MAE_TECHNIQUE,MAE_TECHNIQUE_COLLECTION,MAE_STATE_CHANGES
} MarvelAlphaAllocationKind;
typedef struct {
 const void*object;
 uint64_t identity;
 MarvelAlphaAllocationKind kind;
 unsigned ordinal;
} MarvelAlphaAllocation;
typedef enum {
 MAE_SET_VERTEX_COLOR=1,MAE_SET_DIFFUSE,MAE_SET_FUNCTION,MAE_SET_REFERENCE,MAE_SET_WORLD,MAE_SET_VIEW,MAE_SET_PROJECTION
} MarvelAlphaSetter;
typedef struct MarvelOriginalAlphaTestEffect MarvelOriginalAlphaTestEffect;
typedef struct {
 void *ctx;
 /* Exact retained renderer/GraphicsDevice and original #3004 allocation
    occurrence or durable source field. No synthetic AlphaTest source ID. */
 bool (*owns_effect)(void*,const MarvelOriginalAlphaTestEffect*,bool constructing);
 /* Original #2969/#2976 actual embedded Source byte[] static object. */
 bool (*read_resource)(void*,const MarvelOriginalAlphaTestEffect*,MarvelCookedBytes*,uint64_t*);
 bool (*owns_resource)(void*,const MarvelOriginalAlphaTestEffect*,MarvelCookedBytes,uint64_t);
 bool (*retain)(void*,MarvelOriginalAlphaTestEffect*,MarvelAlphaAllocationKind,const void*,unsigned,uint64_t*);
 bool (*owns_allocation)(void*,const MarvelOriginalAlphaTestEffect*,MarvelAlphaAllocationKind,const void*,unsigned,uint64_t);
 /* Actual #2810 GraphicsResource base then GraphicsDevice setter. */
 bool (*base_graphics_resource)(void*,MarvelOriginalAlphaTestEffect*);
 /* Actual physical CreateEffect with independent eight shader objects and
    both source preshaders. This cannot be satisfied by scalar alpha test,
    existing nine SM3 effects, or metadata-only read. */
 bool (*create_native_effect)(void*,MarvelOriginalAlphaTestEffect*,const MarvelAlphaMetadata*,const void**,uint64_t*);
 bool (*owns_native_effect)(void*,const MarvelOriginalAlphaTestEffect*,const void*,uint64_t);
 bool (*read_native_values)(void*,const MarvelOriginalAlphaTestEffect*,unsigned raw_index,uint32_t**,size_t*);
 bool (*owns_native_values)(void*,const MarvelOriginalAlphaTestEffect*,unsigned raw_index,const uint32_t*,size_t);
 /* Actual #2805 native SetEffectTechnique then managed field store. */
 bool (*select_actual_technique)(void*,MarvelOriginalAlphaTestEffect*,const MarvelOriginalEffectTechnique*);
 /* Exact #15537 source setter occurrences, actual operands and retained source object. */
 bool (*owns_set)(void*,const MarvelOriginalAlphaTestEffect*,MarvelAlphaSetter,const void*,uint64_t,const float*,size_t,int);
} MarvelOriginalAlphaOps;
struct MarvelOriginalAlphaTestEffect {
 const MarvelOriginalAlphaOps *ops;
 const void *source_effect,*graphics_device,*native_effect;
 uint64_t source_identity,device_identity,generation,resource_identity,native_identity;
 MarvelAlphaMetadata metadata;
 MarvelAlphaParameter params[MARVEL_ALPHA_MANAGED_PARAMS];
 MarvelAlphaParameter *texture,*diffuse_param,*alpha_test,*fog_color,*fog_vector,*wvp,*shader_index;
 struct {const char *sampler;MarvelAlphaParameter *texture;uint64_t identity;} sampler_entry;
 uint64_t sampler_map,metadata_identity,parameter_list,parameter_collection,technique_list,technique_collection,state_changes_identity;
 MarvelOriginalEffectTechnique technique;
 const MarvelOriginalEffectTechnique *current_technique;
 MarvelOriginalEffectStateChanges state_changes;
 MarvelAlphaAllocation allocations[MARVEL_ALPHA_ALLOCS];
 float world[16],view[16],projection[16],world_view[16],diffuse[3],alpha,fog_start,fog_end;
 uint32_t dirty_flags;
 int alpha_function,reference_alpha;
 uint64_t setter_visit;
 size_t allocation_count,parameter_count,source_setters;
 bool fog_enabled,vertex_color,is_eq_ne,constructing,constructed,failed;
};
/* Constructor only: fails closed at real native SM2/PRES owner if absent.
 * Source object identity must be the actual #3004 allocation. */
bool marvel_original_alpha_effect_construct(MarvelOriginalAlphaTestEffect*,const MarvelOriginalAlphaOps*,const void*,uint64_t,const void*,uint64_t,uint64_t);
bool marvel_original_alpha_effect_owns(const MarvelOriginalAlphaTestEffect*,const void*,uint64_t);
/* Only actual first #15537 initialization assignments, exact occurrence
 * order. projection is the actual retained default projection. */
bool marvel_original_alpha_effect_source_set(MarvelOriginalAlphaTestEffect*,const void*renderer,uint64_t,MarvelAlphaSetter,const float*,size_t,int);
#endif
