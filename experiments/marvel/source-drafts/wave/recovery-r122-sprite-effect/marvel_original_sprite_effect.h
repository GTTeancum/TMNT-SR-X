
#ifndef MARVEL_ORIGINAL_SPRITE_EFFECT_H
#define MARVEL_ORIGINAL_SPRITE_EFFECT_H
#include "marvel_original_effect_parameters.h"
/* Exact original FNA SpriteEffect, only the embedded source resource used
 * by SpriteBatch #3637/#3608. No generic SM2 execution in this owner. */
typedef struct {
 MarvelCookedBytes raw,vertex,pixel;
 const char *texture,*sampler,*matrix,*technique,*pass,*sampler_mapping;
 uint32_t texture_object,matrix_words[16];
 uint8_t vertex_object,pixel_object;
 bool complete;
} MarvelSpriteEffectMetadata;
bool marvel_original_sprite_effect_metadata(MarvelSpriteEffectMetadata*,MarvelCookedBytes);
typedef struct {
 const char *name,*semantic;
 uint32_t *values;
 size_t value_bytes;
 uint64_t identity,value_identity,annotation_list,annotations;
 uint8_t parameter_type,parameter_class,rows,columns;
 const void *texture;
} MarvelSpriteEffectParameter;
typedef enum {
 MSE_SAMPLER_MAP=1,MSE_META,MSE_VALUES,MSE_PARAM_LIST,MSE_ANNOTATION_LIST,MSE_ANNOTATIONS,MSE_PARAM,
 MSE_SAMPLER_ENTRY,MSE_PARAMETER_COLLECTION,MSE_TECHNIQUE_LIST,MSE_PASS_LIST,MSE_PASS_ANNOTATION_LIST,
 MSE_PASS_ANNOTATIONS,MSE_PASS,MSE_PASS_COLLECTION,MSE_TECHNIQUE_ANNOTATION_LIST,MSE_TECHNIQUE_ANNOTATIONS,
 MSE_TECHNIQUE,MSE_TECHNIQUE_COLLECTION,MSE_STATE_CHANGES
} MarvelSpriteEffectAllocationKind;
typedef struct {const void *object;uint64_t identity;MarvelSpriteEffectAllocationKind kind;unsigned ordinal;} MarvelSpriteEffectAllocation;
typedef struct MarvelOriginalSpriteEffect MarvelOriginalSpriteEffect;
typedef struct {
 void *ctx;
 /* Real SpriteBatch #3608 new Effect after actual V/I buffers and index
    SetData; durable read only after actual spriteEffect field assignment. */
 bool (*owns_effect)(void*,const MarvelOriginalSpriteEffect*,bool constructing);
 /* Real #3637 static byte[] from #2974/#2976 same FNA resource. */
 bool (*read_static_resource)(void*,const MarvelOriginalSpriteEffect*,MarvelCookedBytes*,uint64_t*);
 bool (*owns_static_resource)(void*,const MarvelOriginalSpriteEffect*,MarvelCookedBytes,uint64_t);
 bool (*retain)(void*,MarvelOriginalSpriteEffect*,MarvelSpriteEffectAllocationKind,const void*,unsigned,uint64_t*);
 bool (*owns_allocation)(void*,const MarvelOriginalSpriteEffect*,MarvelSpriteEffectAllocationKind,const void*,unsigned,uint64_t);
 bool (*base_graphics_resource)(void*,MarvelOriginalSpriteEffect*);
 /* Actual physical CreateEffect for these source PS2/VS2 bytecodes. */
 bool (*create_native_effect)(void*,MarvelOriginalSpriteEffect*,const MarvelSpriteEffectMetadata*,const void**,uint64_t*);
 bool (*owns_native_effect)(void*,const MarvelOriginalSpriteEffect*,const void*,uint64_t);
 bool (*read_native_values)(void*,const MarvelOriginalSpriteEffect*,unsigned raw_index,uint32_t**,size_t*);
 bool (*owns_native_values)(void*,const MarvelOriginalSpriteEffect*,unsigned raw_index,const uint32_t*,size_t);
 bool (*select_actual_technique)(void*,MarvelOriginalSpriteEffect*,const MarvelOriginalEffectTechnique*);
 /* Actual #3608 post-stfld source binding of values and pass. */
 bool (*owns_batch_bind)(void*,const MarvelOriginalSpriteEffect*,const void*,uint64_t);
} MarvelOriginalSpriteEffectOps;
struct MarvelOriginalSpriteEffect {
 const MarvelOriginalSpriteEffectOps *ops;
 const void *source_effect,*sprite_batch,*graphics_device,*native_effect;
 uint64_t source_identity,batch_identity,device_identity,generation,resource_identity,native_identity;
 MarvelSpriteEffectMetadata metadata;
 MarvelSpriteEffectParameter params[2];
 struct {const char *name;MarvelSpriteEffectParameter *texture;uint64_t identity;} sampler_entry;
 uint64_t sampler_map,metadata_identity,parameter_list,parameter_collection,technique_list,technique_collection,state_changes_identity;
 MarvelOriginalEffectTechnique technique;
 const MarvelOriginalEffectTechnique *current_technique;
 MarvelOriginalEffectStateChanges state_changes;
 MarvelSpriteEffectAllocation allocations[32];
 size_t allocation_count,parameter_count;
 bool constructing,constructed,bound_batch,failed;
};
bool marvel_original_sprite_effect_construct(MarvelOriginalSpriteEffect*,const MarvelOriginalSpriteEffectOps*,const void*effect,uint64_t,const void*batch,uint64_t,const void*device,uint64_t,uint64_t generation);
bool marvel_original_sprite_effect_owns(const MarvelOriginalSpriteEffect*,const void*,uint64_t);
/* Root stores these exact borrowed native values and pass in the same actual
 * SpriteBatch, then executes original remaining constructor fields. */
bool marvel_original_sprite_effect_bind_batch(MarvelOriginalSpriteEffect*,const void*batch,uint64_t,uint32_t**,const MarvelOriginalEffectPass**);
#endif
