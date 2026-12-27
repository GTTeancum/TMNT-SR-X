
#include "marvel_original_sprite_effect.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
/* Actual supplied FNA manifest resource. Corresponding MojoShader
 * 9d1045f2 readvalue/readsmallobjects/readlargeobjects, bounded solely
 * to SpriteEffect's exact source shape. No external bytecode or synthesis. */
typedef struct {const uint8_t*data;size_t size,at;} SSpan;
static uint32_t word(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static bool take(SSpan*s,uint32_t*out){if(!s||!out||s->at>s->size||s->size-s->at<4)return false;*out=word(s->data+s->at);s->at+=4;return true;}
static bool eq(SSpan*s,uint32_t x){uint32_t v;return take(s,&v)&&v==x;}
static bool at(SSpan s,uint32_t p,uint32_t x){s.at=p;return eq(&s,x);}
static bool named(SSpan base,SSpan*s,const char*n,const char**out){
 uint32_t p,z;if(!take(s,&p))return false;SSpan b=base;b.at=p;
 if(!take(&b,&z))return false;
 if(!n)return !z;
 size_t len=strlen(n)+1;
 if(z!=len||b.at>b.size||len>b.size-b.at||memcmp(b.data+b.at,n,len))return false;
 if(out)*out=(const char*)(b.data+b.at);return true;
}
static bool obj(SSpan base,uint32_t to,uint32_t vo,uint32_t ty,uint32_t id){
 SSpan s=base;s.at=to;return eq(&s,ty)&&eq(&s,4)&&named(base,&s,NULL,NULL)&&named(base,&s,NULL,NULL)&&eq(&s,0)&&at(base,vo,id);
}
static bool bytes(SSpan*s,size_t z,MarvelCookedBytes*out){
 if(!out||s->at>s->size||z>s->size-s->at||z%4)return false;
 *out=(MarvelCookedBytes){s->data+s->at,z};s->at+=z;return true;
}
bool marvel_original_sprite_effect_metadata(MarvelSpriteEffectMetadata*out,MarvelCookedBytes raw){
 static const uint8_t expected[32]={0xeb,0xed,0x64,0xc8,0xf1,0x9e,0x79,0xeb,0xc3,0x11,0x48,0xee,0x3a,0xc8,0xc3,0x2d,0xca,0x30,0x9e,0x8e,0x01,0x45,0xf6,0x98,0xf7,0x34,0x8e,0x37,0x41,0xdd,0x8c,0x56};
 uint8_t sha[32];if(!out||out->complete||!raw.data||raw.size!=1104)return false;
 marvel_product_sha256(raw.data,raw.size,sha);
 if(memcmp(sha,expected,32)||word(raw.data)!=0xfeff0901u||word(raw.data+4)!=308)return false;
 MarvelSpriteEffectMetadata m={.raw=raw};SSpan base={raw.data+8,308,0},s={raw.data+8,raw.size-8,308};
 if(!eq(&s,3)||!eq(&s,1)||!eq(&s,4)||!eq(&s,5))return false;
 for(unsigned i=0;i<3;i++){
  uint32_t to,vo;if(!take(&s,&to)||!take(&s,&vo)||!eq(&s,0)||!eq(&s,0))return false;
  SSpan t=base;t.at=to;const char**name=i==0?&m.texture:i==1?&m.sampler:&m.matrix;
  if(!eq(&t,i==0?7:i==1?10:3)||!eq(&t,i<2?4:2)||
   !named(base,&t,i==0?"Texture":i==1?"TextureSampler":"MatrixTransform",name)||!named(base,&t,NULL,NULL)||!eq(&t,0))return false;
  if(i==0){if(!at(base,vo,1))return false;m.texture_object=1;}
  else if(i==1){
   SSpan v=base;v.at=vo;uint32_t st,unused,sto,svo;
   if(!eq(&v,1)||!take(&v,&st)||(st&~0xa0u)!=4||!take(&v,&unused)||!take(&v,&sto)||!take(&v,&svo)||!obj(base,sto,svo,7,2))return false;
  }else {
   if(!eq(&t,4)||!eq(&t,4))return false;SSpan v=base;v.at=vo;
   for(unsigned j=0;j<16;j++)if(!take(&v,m.matrix_words+j)||m.matrix_words[j])return false;
  }
 }
 if(!named(base,&s,"SpriteBatch",&m.technique)||!eq(&s,0)||!eq(&s,1)||
 !named(base,&s,"",&m.pass)||!eq(&s,0)||!eq(&s,2))return false;
 for(unsigned i=0;i<2;i++){
  uint32_t ignored,to,vo;
  if(!eq(&s,146+i)||!take(&s,&ignored)||!take(&s,&to)||!take(&s,&vo)||!obj(base,to,vo,16-i,3+i))return false;
 }
 m.vertex_object=3;m.pixel_object=4;
 /* Actual object1 null texture name (not a bound texture), object2 mapping,
    actual large object4 PS2 and object3 VS2 ordinary shaders. */
 if(!eq(&s,1)||!eq(&s,3)||!eq(&s,1)||!eq(&s,0))return false;
 for(unsigned i=0;i<2;i++){
  size_t z=i?340:232;MarvelCookedBytes*v=i?&m.vertex:&m.pixel;
  if(!eq(&s,0)||!eq(&s,0)||!eq(&s,UINT32_MAX)||!eq(&s,1-i)||!eq(&s,0)||!eq(&s,(uint32_t)z)||
   !bytes(&s,z,v)||word(v->data)!=(i?0xfffe0200u:0xffff0200u)||word(v->data+z-4)!=0x0000ffffu)return false;
 }
 MarvelCookedBytes mapping={0};
 if(!eq(&s,UINT32_MAX)||!eq(&s,1)||!eq(&s,0)||!eq(&s,0)||!eq(&s,1)||!eq(&s,8)||!bytes(&s,8,&mapping)||
 memcmp(mapping.data,"Texture",8)||s.at!=s.size)return false;
 m.sampler_mapping=(const char*)mapping.data;m.complete=true;*out=m;return true;
}
static bool fail(MarvelOriginalSpriteEffect*e){if(e)e->failed=true;return false;}
static bool live(const MarvelOriginalSpriteEffect*e,bool building){
 return e&&!e->failed&&e->ops&&e->source_effect&&e->sprite_batch&&e->graphics_device&&
 e->source_identity&&e->batch_identity&&e->device_identity&&e->generation&&
 e->constructing==building&&e->constructed!=building&&e->ops->owns_effect(e->ops->ctx,e,building);
}
static bool native(const MarvelOriginalSpriteEffect*e){
 return e->native_effect&&e->native_identity&&e->resource_identity&&e->metadata.complete&&
 e->ops->owns_static_resource(e->ops->ctx,e,e->metadata.raw,e->resource_identity)&&
 e->ops->owns_native_effect(e->ops->ctx,e,e->native_effect,e->native_identity);
}
static bool reserved(const MarvelOriginalSpriteEffect*e,uint64_t id){
 return !id||id==e->source_identity||id==e->batch_identity||id==e->device_identity||
 id==e->resource_identity||id==e->native_identity;
}
static bool alloc(MarvelOriginalSpriteEffect*e,MarvelSpriteEffectAllocationKind k,const void*p,unsigned ordinal,uint64_t*out){
 if(!live(e,true)||!p||!out||*out||e->allocation_count>=32)return false;
 uint64_t id=0;
 if(!e->ops->retain(e->ops->ctx,e,k,p,ordinal,&id)||reserved(e,id))return false;
 for(size_t j=0;j<e->allocation_count;j++){
  const MarvelSpriteEffectAllocation*a=e->allocations+j;
  if(a->object==p||a->identity==id||(a->kind==k&&a->ordinal==ordinal))return false;
 }
 *out=id;e->allocations[e->allocation_count++]=(MarvelSpriteEffectAllocation){p,id,k,ordinal};
 return e->ops->owns_allocation(e->ops->ctx,e,k,p,ordinal,id);
}
static bool build_param(MarvelOriginalSpriteEffect*e,unsigned n){
 unsigned raw=n?2:0;MarvelSpriteEffectParameter*p=e->params+n;size_t z=0;uint32_t*w=NULL;
 const uint32_t*expected=n?e->metadata.matrix_words:&e->metadata.texture_object;
 if(!native(e)||!e->ops->read_native_values(e->ops->ctx,e,raw,&w,&z)||!w||z!=(n?64:4)||
 memcmp(w,expected,z)||!e->ops->owns_native_values(e->ops->ctx,e,raw,w,z))return false;
 p->name=n?e->metadata.matrix:e->metadata.texture;p->semantic="";p->values=w;p->value_bytes=z;
 p->parameter_type=n?3:7;p->parameter_class=n?2:3;p->rows=p->columns=n?4:0;
 if(!alloc(e,MSE_VALUES,w,raw,&p->value_identity)||
 !alloc(e,MSE_ANNOTATION_LIST,&p->annotation_list,n,&p->annotation_list)||
 !alloc(e,MSE_ANNOTATIONS,&p->annotations,n,&p->annotations)||
 !alloc(e,MSE_PARAM,p,n,&p->identity))return false;
 ++e->parameter_count;return true;
}
bool marvel_original_sprite_effect_construct(MarvelOriginalSpriteEffect*e,const MarvelOriginalSpriteEffectOps*o,
 const void*effect,uint64_t effect_id,const void*batch,uint64_t batch_id,const void*device,uint64_t device_id,uint64_t generation){
 if(!e||e->constructing||e->constructed||e->failed||!o||!effect||!batch||!device||
 effect==batch||effect==device||batch==device||!effect_id||!batch_id||!device_id||
 effect_id==batch_id||effect_id==device_id||batch_id==device_id||!generation||
 !o->owns_effect||!o->read_static_resource||!o->owns_static_resource||!o->retain||!o->owns_allocation||
 !o->base_graphics_resource||!o->create_native_effect||!o->owns_native_effect||
 !o->read_native_values||!o->owns_native_values||!o->select_actual_technique||!o->owns_batch_bind)return false;
 *e=(MarvelOriginalSpriteEffect){.ops=o,.source_effect=effect,.sprite_batch=batch,.graphics_device=device,
 .source_identity=effect_id,.batch_identity=batch_id,.device_identity=device_id,.generation=generation,.constructing=true};
 MarvelCookedBytes raw={0};uint64_t id=0;
 if(!live(e,true)||!o->read_static_resource(o->ctx,e,&raw,&id)||reserved(e,id))return fail(e);
 e->resource_identity=id;
 if(!o->owns_static_resource(o->ctx,e,raw,id)||!marvel_original_sprite_effect_metadata(&e->metadata,raw)||
 !alloc(e,MSE_SAMPLER_MAP,&e->sampler_map,0,&e->sampler_map)||!o->base_graphics_resource(o->ctx,e))return fail(e);
 id=0;
 if(!o->create_native_effect(o->ctx,e,&e->metadata,&e->native_effect,&id)||reserved(e,id)||id==e->sampler_map)return fail(e);
 e->native_identity=id;
 if(!native(e)||!alloc(e,MSE_META,&e->metadata,0,&e->metadata_identity)||
 !alloc(e,MSE_PARAM_LIST,&e->parameter_list,0,&e->parameter_list)||!build_param(e,0))return fail(e);
 /* #2817 Texture parameter exists before actual sampler mapping. */
 e->sampler_entry.name=e->metadata.sampler;e->sampler_entry.texture=e->params;
 if(strcmp(e->sampler_entry.texture->name,e->metadata.sampler_mapping)||
 !alloc(e,MSE_SAMPLER_ENTRY,&e->sampler_entry,0,&e->sampler_entry.identity)||!build_param(e,1)||
 !alloc(e,MSE_PARAMETER_COLLECTION,&e->parameter_collection,0,&e->parameter_collection)||
 !alloc(e,MSE_TECHNIQUE_LIST,&e->technique_list,0,&e->technique_list))return fail(e);
 MarvelOriginalEffectTechnique*t=&e->technique;MarvelOriginalEffectPass*p=&t->pass;
 t->name=e->metadata.technique;p->name=e->metadata.pass;p->index=0;
 if(!alloc(e,MSE_PASS_LIST,&t->pass_list,0,&t->pass_list)||
 !alloc(e,MSE_PASS_ANNOTATION_LIST,&p->annotation_list,0,&p->annotation_list)||
 !alloc(e,MSE_PASS_ANNOTATIONS,&p->annotations,0,&p->annotations)||
 !alloc(e,MSE_PASS,p,0,&p->identity)||!alloc(e,MSE_PASS_COLLECTION,&t->pass_collection,0,&t->pass_collection)||
 !alloc(e,MSE_TECHNIQUE_ANNOTATION_LIST,&t->annotation_list,0,&t->annotation_list)||
 !alloc(e,MSE_TECHNIQUE_ANNOTATIONS,&t->annotations,0,&t->annotations)||
 !alloc(e,MSE_TECHNIQUE,t,0,&t->identity)||
 !alloc(e,MSE_TECHNIQUE_COLLECTION,&e->technique_collection,0,&e->technique_collection)||
 !o->select_actual_technique(o->ctx,e,t))return fail(e);
 e->current_technique=t;
 if(!alloc(e,MSE_STATE_CHANGES,&e->state_changes,0,&e->state_changes_identity))return fail(e);
 e->state_changes.render_count=e->state_changes.sampler_count=e->state_changes.vertex_sampler_count=0;
 if(!live(e,true)||!native(e))return fail(e);
 e->constructing=false;e->constructed=true;return true;
}
bool marvel_original_sprite_effect_owns(const MarvelOriginalSpriteEffect*e,const void*source,uint64_t id){
 if(!live(e,false)||e->source_effect!=source||e->source_identity!=id||!native(e)||
 e->parameter_count!=2||!e->parameter_collection||!e->technique_collection||!e->state_changes_identity||
 e->current_technique!=&e->technique||e->sampler_entry.texture!=e->params||e->allocation_count>32)return false;
 for(size_t i=0;i<e->allocation_count;i++){
  const MarvelSpriteEffectAllocation*a=e->allocations+i;if(!a->identity||!a->object||
   !e->ops->owns_allocation(e->ops->ctx,e,a->kind,a->object,a->ordinal,a->identity))return false;
 }
 for(unsigned i=0;i<2;i++){
  const MarvelSpriteEffectParameter*p=e->params+i;
  if(!p->identity||!p->value_identity||p->name!=(i?e->metadata.matrix:e->metadata.texture)||
  !p->semantic||*p->semantic||p->parameter_type!=(i?3:7)||p->parameter_class!=(i?2:3)||
  p->rows!=(i?4:0)||p->columns!=(i?4:0)||p->value_bytes!=(i?64:4)||
  !e->ops->owns_native_values(e->ops->ctx,e,i?2:0,p->values,p->value_bytes))return false;
 }
 return true;
}
bool marvel_original_sprite_effect_bind_batch(MarvelOriginalSpriteEffect*e,const void*batch,uint64_t id,
 uint32_t**matrix,const MarvelOriginalEffectPass**pass){
 if(!matrix||!pass)return false;*matrix=NULL;*pass=NULL;
 if(!e||e->bound_batch||e->sprite_batch!=batch||e->batch_identity!=id||
 !marvel_original_sprite_effect_owns(e,e->source_effect,e->source_identity)||
 !e->ops->owns_batch_bind(e->ops->ctx,e,batch,id))return false;
 /* #2912 forward lookup exact MatrixTransform; #3608 reads values directly. */
 const MarvelSpriteEffectParameter*p=NULL;
 for(size_t j=0;j<e->parameter_count;j++)if(!strcmp(e->params[j].name,"MatrixTransform")){p=e->params+j;break;}
 if(!p||p->value_bytes!=64||!e->current_technique||e->current_technique->pass.index!=0)return false;
 *matrix=p->values;*pass=&e->current_technique->pass;e->bound_batch=true;return true;
}
