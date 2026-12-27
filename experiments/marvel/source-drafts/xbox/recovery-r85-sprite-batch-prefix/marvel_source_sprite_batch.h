#ifndef MARVEL_SOURCE_SPRITE_BATCH_H
#define MARVEL_SOURCE_SPRITE_BATCH_H
#include "marvel_source_renderer_init_tail.h"
#include "marvel_source_graphics_resources.h"
#include "marvel_original_sprite_effect.h"
enum {MARVEL_SOURCE_SPRITES=2048,MARVEL_SOURCE_SPRITE_VERTICES=8192,MARVEL_SOURCE_SPRITE_INDICES=12288};
typedef struct MarvelSourceSpriteVertex {float position[3];uint32_t color;float uv[2];} MarvelSourceSpriteVertex;
typedef struct MarvelSourceSpriteQuad {MarvelSourceSpriteVertex v[4];} MarvelSourceSpriteQuad;
#pragma pack(push,1)
typedef struct MarvelSourceSpriteInfo {
 int32_t texture_hash;
 float source_x,source_y,source_w,source_h,destination_x,destination_y,destination_w,destination_h;
 uint32_t color;
 float origin_x,origin_y,rotation_sin,rotation_cos,depth;
 uint8_t effects;
} MarvelSourceSpriteInfo;
#pragma pack(pop)
typedef struct MarvelSourceVertexElement {int32_t offset,format,usage,usage_index;} MarvelSourceVertexElement;
typedef struct MarvelSourceVertexDeclaration {
 MarvelSourceVertexElement constructor_elements[3],elements[3];
 const MarvelSourceVertexElement*elements_pin;
 uint64_t identity,constructor_array_identity,element_array_identity,pin_identity;
 unsigned stride;
 MarvelSourceGraphicsResourceLink graphics_resource;
 bool constructed;
} MarvelSourceVertexDeclaration;
typedef struct MarvelSourceSpriteComparer {uint64_t identity;unsigned kind;} MarvelSourceSpriteComparer;
typedef struct MarvelSourceSpriteStatics {
 float*axis[6];uint64_t axis_identity[6];
 MarvelCookedBytes sprite_effect_code;
 uint64_t sprite_effect_code_identity;
 uint16_t*index_data;uint64_t index_data_identity;
 MarvelSourceSpriteComparer comparer[3];
 MarvelSourceVertexDeclaration declaration;
 bool constructing,constructed;
} MarvelSourceSpriteStatics;
typedef struct MarvelSourceSpriteBuffer {
 uint64_t identity,native_identity;
 MarvelSourceGraphicsResourceLink graphics_resource;
 const void*native;
 const MarvelSourceVertexDeclaration*declaration;
 unsigned count,stride,usage,kind,index_element_size;
 bool dynamic,constructed,index_data_set;
} MarvelSourceSpriteBuffer;
typedef struct MarvelSourceSpriteBatch MarvelSourceSpriteBatch;
typedef struct MarvelSourceSpriteBatchOps {
 void*ctx;
 bool (*owns_batch)(void*,const MarvelSourceSpriteBatch*,bool constructing);
 bool (*read_static_resource)(void*,const MarvelSourceSpriteBatch*,MarvelCookedBytes*,uint64_t*);
 bool (*owns_static_resource)(void*,const MarvelSourceSpriteBatch*,MarvelCookedBytes,uint64_t);
 bool (*create_native_buffer)(void*,const MarvelSourceSpriteBatch*,const MarvelSourceSpriteBuffer*,const MarvelSourceVertexDeclaration*,const void**,uint64_t*);
 bool (*owns_native_buffer)(void*,const MarvelSourceSpriteBatch*,const MarvelSourceSpriteBuffer*,const MarvelSourceVertexDeclaration*);
 bool (*set_index_data)(void*,const MarvelSourceSpriteBatch*,const MarvelSourceSpriteBuffer*,const uint16_t*,size_t,uint64_t);
 bool (*owns_index_data)(void*,const MarvelSourceSpriteBatch*,const MarvelSourceSpriteBuffer*,const uint16_t*,size_t);
 bool (*read_supports_no_overwrite)(void*,const MarvelSourceSpriteBatch*,bool*);
} MarvelSourceSpriteBatchOps;
struct MarvelSourceSpriteBatch {
 const MarvelSourceSpriteBatchOps*ops;
 const MarvelOriginalSpriteEffectOps*effect_ops;
 MarvelSourceRendererInitTail*device;
 MarvelSourceGraphicsResources*resources;
 MarvelSourceSpriteStatics*statics;
 uint64_t identity,generation,*serial;
 MarvelSourceGraphicsResourceLink graphics_resource;
 MarvelSourceSpriteQuad*vertex_info;
 const void**texture_info;
 MarvelSourceSpriteInfo*sprite_infos;
 const MarvelSourceSpriteInfo**sorted_sprite_infos;
 uint64_t vertex_info_id,texture_info_id,sprite_infos_id,sorted_sprite_infos_id;
 MarvelSourceSpriteBuffer vertex_buffer,index_buffer;
 const MarvelSourceSpriteBuffer*vertex_buffer_field,*index_buffer_field;
 MarvelOriginalSpriteEffect effect;
 MarvelSourceGraphicsResourceLink effect_resource;
 const MarvelOriginalSpriteEffect*sprite_effect;
 uint64_t effect_identity;
 uint32_t*sprite_matrix_transform;
 const MarvelOriginalEffectPass*sprite_effect_pass;
 uint64_t index_pin_identity;
 unsigned phase,num_sprites;
 bool constructing,constructed,failed,index_pin_live,begin_called,supports_no_overwrite;
};
bool marvel_source_sprite_batch_construct(MarvelSourceSpriteBatch*,MarvelSourceSpriteStatics*,const MarvelSourceSpriteBatchOps*,const MarvelOriginalSpriteEffectOps*,MarvelSourceRendererInitTail*,MarvelSourceGraphicsResources*,uint64_t,uint64_t*);
bool marvel_source_sprite_batch_owns(const MarvelSourceSpriteBatch*);
bool marvel_source_sprite_static_indices(const uint16_t*,size_t);
int marvel_source_sprite_compare(const MarvelSourceSpriteComparer*,const MarvelSourceSpriteInfo*,const MarvelSourceSpriteInfo*);
#endif
