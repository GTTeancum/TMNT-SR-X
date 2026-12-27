#include "marvel_source_sprite_batch.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
_Static_assert(sizeof(MarvelSourceSpriteVertex)==24,"original FNA VertexPositionColorTexture stride");
_Static_assert(sizeof(MarvelSourceSpriteQuad)==96,"original FNA VertexPositionColorTexture4 packing");
_Static_assert(sizeof(MarvelSourceSpriteInfo)==61,"original FNA SpriteInfo packing");
_Static_assert(sizeof(MarvelSourceVertexElement)==16,"original FNA VertexElement native layout");
#ifdef TMNX_XBOX
_Static_assert(sizeof(void*)==4,"original native Xbox pointer backing");
#endif
static bool fail(MarvelSourceSpriteBatch*b){if(b)b->failed=true;return false;}
static bool live(const MarvelSourceSpriteBatch*b,bool constructing){
 return b&&!b->failed&&b->ops&&b->effect_ops&&b->device&&b->resources&&b->statics&&b->generation&&b->serial&&
  b->device->generation==b->generation&&b->device->serial==b->serial&&b->resources->actual_device==b->device&&
  b->resources->device_identity==b->device->device_identity&&b->resources->generation==b->generation&&
  b->constructing==constructing&&b->constructed!=constructing&&b->ops->owns_batch(b->ops->ctx,b,constructing);
}
static bool next_id(MarvelSourceSpriteBatch*b,uint64_t*out){
 if(!out||*out||*b->serial==UINT64_MAX)return false;*out=++*b->serial;return true;
}
static void*array(MarvelSourceSpriteBatch*b,size_t n,size_t size,uint64_t*id){
 if(!n||!size||n>SIZE_MAX/size||!next_id(b,id))return NULL;return calloc(n,size);
}
bool marvel_source_sprite_static_indices(const uint16_t*v,size_t n){
 if(!v||n!=MARVEL_SOURCE_SPRITE_INDICES)return false;
 for(unsigned i=0;i<MARVEL_SOURCE_SPRITES;i++){
  unsigned k=4*i,j=6*i;unsigned expected[]={k,k+1,k+2,k+3,k+2,k+1};
  for(unsigned p=0;p<6;p++)if(v[j+p]!=expected[p])return false;
 }return true;
}
static int cmpfloat(float a,float b){
 if(a<b)return -1;if(a>b)return 1;if(a==b)return 0;
 return isnan(a)?(isnan(b)?0:-1):1;
}
int marvel_source_sprite_compare(const MarvelSourceSpriteComparer*c,const MarvelSourceSpriteInfo*a,const MarvelSourceSpriteInfo*b){
 if(!c||!c->identity||!a||!b)return 0;
 if(c->kind==0)return (a->texture_hash>b->texture_hash)-(a->texture_hash<b->texture_hash);
 if(c->kind==1)return cmpfloat(b->depth,a->depth);
 return c->kind==2?cmpfloat(a->depth,b->depth):0;
}
static bool statics_construct(MarvelSourceSpriteBatch*b){
 MarvelSourceSpriteStatics*s=b->statics;
 if(!live(b,true)||s->constructing||s->constructed)return false;
 s->constructing=true;
 static const float values[6][4]={{-1,1,-1,1},{-1,-1,1,1},{0,1,0,1},{0,0,1,1},{0,1,0,1},{0,0,1,1}};
 /* Original #3637 exact six distinct arrays, then actual embedded
    Resource getter/static byte[] store before GenerateIndexArray. */
 for(unsigned i=0;i<6;i++){
  s->axis[i]=array(b,4,sizeof(float),s->axis_identity+i);if(!s->axis[i])return false;
  memcpy(s->axis[i],values[i],sizeof values[i]);
 }
 if(!b->ops->read_static_resource(b->ops->ctx,b,&s->sprite_effect_code,&s->sprite_effect_code_identity)||
    !b->ops->owns_static_resource(b->ops->ctx,b,s->sprite_effect_code,s->sprite_effect_code_identity))return false;
 s->index_data=array(b,MARVEL_SOURCE_SPRITE_INDICES,sizeof(uint16_t),&s->index_data_identity);if(!s->index_data)return false;
 for(unsigned i=0;i<MARVEL_SOURCE_SPRITES;i++){
  unsigned k=4*i,j=6*i;s->index_data[j]=(uint16_t)k;s->index_data[j+1]=(uint16_t)(k+1);
  s->index_data[j+2]=(uint16_t)(k+2);s->index_data[j+3]=(uint16_t)(k+3);
  s->index_data[j+4]=(uint16_t)(k+2);s->index_data[j+5]=(uint16_t)(k+1);
 }
 if(!marvel_source_sprite_static_indices(s->index_data,MARVEL_SOURCE_SPRITE_INDICES))return false;
 for(unsigned i=0;i<3;i++){if(!next_id(b,&s->comparer[i].identity))return false;s->comparer[i].kind=i;}
 s->constructing=false;s->constructed=true;return true;
}
static bool declaration_construct(MarvelSourceSpriteBatch*b){
 MarvelSourceVertexDeclaration*d=&b->statics->declaration;
 if(!live(b,true)||d->constructed||!next_id(b,&d->constructor_array_identity))return false;
 /* Original VertexPositionColorTexture #3901 three exact VertexElements,
    VertexDeclaration ctor #3870 stride from max offset+formatSize;
    #3871 Clone, pin retained distinct array, actual elementsPin. */
 d->constructor_elements[0]=(MarvelSourceVertexElement){0,2,0,0};
 d->constructor_elements[1]=(MarvelSourceVertexElement){12,4,1,0};
 d->constructor_elements[2]=(MarvelSourceVertexElement){16,1,2,0};
 unsigned sizes[]={12,4,8},stride=0;
 for(unsigned i=0;i<3;i++){unsigned end=(unsigned)d->constructor_elements[i].offset+sizes[i];if(end>stride)stride=end;}
 if(stride!=24||!next_id(b,&d->identity)||!next_id(b,&d->element_array_identity)||!next_id(b,&d->pin_identity))return false;
 memcpy(d->elements,d->constructor_elements,sizeof d->elements);d->elements_pin=d->elements;d->stride=stride;d->constructed=true;return true;
}
static bool buffer_construct(MarvelSourceSpriteBatch*b,MarvelSourceSpriteBuffer*v,unsigned kind,const MarvelSourceVertexDeclaration*d){
 if(!live(b,true)||!v||v->identity||(kind!=1&&kind!=2)||!next_id(b,&v->identity))return false;
 /* #3849/#3828 GraphicsResource ctor and actual device WeakReference
    prior to native FNA3D_Gen[Vertex/Index]Buffer. */
 if(!marvel_source_graphics_resources_add(b->resources,v,v->identity,&v->graphics_resource))return false;
 v->kind=kind;v->dynamic=true;v->declaration=d;v->usage=1;v->index_element_size=0;
 v->count=kind==1?MARVEL_SOURCE_SPRITE_VERTICES:MARVEL_SOURCE_SPRITE_INDICES;v->stride=kind==1?24:2;
 if(kind==1){
  MarvelSourceVertexDeclaration*actual=&b->statics->declaration;
  if(d!=actual||!d->constructed||d->elements_pin!=d->elements||d->stride!=24||
    !marvel_source_graphics_resources_add(b->resources,actual,actual->identity,&actual->graphics_resource))return false;
 }else if(d)return false;
 if(!b->ops->create_native_buffer(b->ops->ctx,b,v,d,&v->native,&v->native_identity)||!v->native||!v->native_identity||
    v->native_identity==v->identity||!b->ops->owns_native_buffer(b->ops->ctx,b,v,d))return false;
 v->constructed=true;return true;
}
bool marvel_source_sprite_batch_construct(MarvelSourceSpriteBatch*b,MarvelSourceSpriteStatics*s,const MarvelSourceSpriteBatchOps*o,const MarvelOriginalSpriteEffectOps*eo,
 MarvelSourceRendererInitTail*device,MarvelSourceGraphicsResources*g,uint64_t gen,uint64_t*serial){
 if(!b||b->constructed||b->constructing||b->failed||!s||!o||!eo||!device||!g||!gen||!serial||
  !o->owns_batch||!o->read_static_resource||!o->owns_static_resource||!o->create_native_buffer||!o->owns_native_buffer||
  !o->set_index_data||!o->owns_index_data||!o->read_supports_no_overwrite)return false;
 *b=(MarvelSourceSpriteBatch){.ops=o,.effect_ops=eo,.device=device,.resources=g,.statics=s,.generation=gen,.serial=serial,.constructing=true,.phase=1};
 size_t prior=0;
 if(!live(b,true)||!marvel_source_graphics_resources_count(g,&prior)||prior!=262||!statics_construct(b))return fail(b);
 b->phase=2;
 if(!next_id(b,&b->identity)||!marvel_source_graphics_resources_add(g,b,b->identity,&b->graphics_resource))return fail(b);
 b->phase=3;
 b->vertex_info=array(b,MARVEL_SOURCE_SPRITES,sizeof *b->vertex_info,&b->vertex_info_id);if(!b->vertex_info)return fail(b);
 b->texture_info=array(b,MARVEL_SOURCE_SPRITES,sizeof *b->texture_info,&b->texture_info_id);if(!b->texture_info)return fail(b);
 b->sprite_infos=array(b,MARVEL_SOURCE_SPRITES,sizeof *b->sprite_infos,&b->sprite_infos_id);if(!b->sprite_infos)return fail(b);
 b->sorted_sprite_infos=array(b,MARVEL_SOURCE_SPRITES,sizeof *b->sorted_sprite_infos,&b->sorted_sprite_infos_id);if(!b->sorted_sprite_infos)return fail(b);
 b->phase=4;
 /* FromType actual static source declaration occurs before VB base ctor. */
 if(!declaration_construct(b)||!buffer_construct(b,&b->vertex_buffer,1,&s->declaration))return fail(b);
 b->vertex_buffer_field=&b->vertex_buffer;b->phase=5;
 if(!buffer_construct(b,&b->index_buffer,2,NULL))return fail(b);
 b->index_buffer_field=&b->index_buffer;b->phase=6;
 /* FNA #3833 SetData<short>: actual static source array pin, one native
    exact upload, release source pin; no vertex buffer data fabricated. */
 if(!marvel_source_sprite_static_indices(s->index_data,MARVEL_SOURCE_SPRITE_INDICES)||!next_id(b,&b->index_pin_identity))return fail(b);
 b->index_pin_live=true;
 bool uploaded=o->set_index_data(o->ctx,b,&b->index_buffer,s->index_data,MARVEL_SOURCE_SPRITE_INDICES,b->index_pin_identity);
 b->index_pin_live=false;
 if(!uploaded||!o->owns_index_data(o->ctx,b,&b->index_buffer,s->index_data,MARVEL_SOURCE_SPRITE_INDICES))return fail(b);
 b->index_buffer.index_data_set=true;b->phase=7;
 if(!next_id(b,&b->effect_identity)||!marvel_original_sprite_effect_construct(&b->effect,eo,&b->effect,b->effect_identity,b,b->identity,device,device->device_identity,gen))return fail(b);
 b->sprite_effect=&b->effect;b->phase=8;
 uint32_t*matrix=NULL;const MarvelOriginalEffectPass*pass=NULL;
 if(!marvel_original_sprite_effect_bind_batch(&b->effect,b,b->identity,&matrix,&pass)||!matrix||!pass)return fail(b);
 b->sprite_matrix_transform=matrix;b->sprite_effect_pass=pass;b->phase=9;
 b->begin_called=false;b->num_sprites=0;
 if(!o->read_supports_no_overwrite(o->ctx,b,&b->supports_no_overwrite)||
    !marvel_source_graphics_resources_count(g,&prior)||prior!=267)return fail(b);
 b->constructing=false;b->constructed=true;b->phase=10;
 return marvel_source_sprite_batch_owns(b)||fail(b);
}
bool marvel_source_sprite_batch_owns(const MarvelSourceSpriteBatch*b){
 if(!live(b,false)||b->phase!=10||!b->statics->constructed||!b->identity||!b->vertex_info||!b->texture_info||!b->sprite_infos||!b->sorted_sprite_infos||
    !b->vertex_info_id||!b->texture_info_id||!b->sprite_infos_id||!b->sorted_sprite_infos_id||
    b->vertex_buffer_field!=&b->vertex_buffer||b->index_buffer_field!=&b->index_buffer||b->sprite_effect!=&b->effect||
    !b->vertex_buffer.constructed||!b->index_buffer.constructed||!b->index_buffer.index_data_set||b->index_pin_live||
    !b->sprite_matrix_transform||!b->sprite_effect_pass||!marvel_original_sprite_effect_owns(&b->effect,&b->effect,b->effect_identity))return false;
 return marvel_source_graphics_resources_owns(b->resources,b,b->identity,&b->graphics_resource)&&
  marvel_source_graphics_resources_owns(b->resources,&b->vertex_buffer,b->vertex_buffer.identity,&b->vertex_buffer.graphics_resource)&&
  marvel_source_graphics_resources_owns(b->resources,&b->statics->declaration,b->statics->declaration.identity,&b->statics->declaration.graphics_resource)&&
  marvel_source_graphics_resources_owns(b->resources,&b->index_buffer,b->index_buffer.identity,&b->index_buffer.graphics_resource)&&
  marvel_source_graphics_resources_owns(b->resources,&b->effect,b->effect_identity,&b->effect_resource)&&
  b->ops->owns_native_buffer(b->ops->ctx,b,&b->vertex_buffer,&b->statics->declaration)&&
  b->ops->owns_native_buffer(b->ops->ctx,b,&b->index_buffer,NULL)&&
  b->ops->owns_index_data(b->ops->ctx,b,&b->index_buffer,b->statics->index_data,MARVEL_SOURCE_SPRITE_INDICES);
}
