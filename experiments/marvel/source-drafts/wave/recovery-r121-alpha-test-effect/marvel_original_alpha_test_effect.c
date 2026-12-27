
#include "marvel_original_alpha_test_effect.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
#include <math.h>
/* Original supplied FNA.dll 22.5.0.0 ManifestResource extraction, immutable
 * exactly one built-in AlphaTestEffect. Authority is independent of the nine
 * user game shaders and of per-shader CTAB. Corresponding MojoShader
 * 9d1045f2f8949ec3182ec35683b7f569f655e47a readvalue/read*objects. */
typedef struct {const uint8_t *data;size_t size,at;} ASpan;
static uint32_t word(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static bool take(ASpan*s,uint32_t*out){
 if(!s||!out||s->at>s->size||s->size-s->at<4)return false;
 *out=word(s->data+s->at);s->at+=4;return true;
}
static bool at(ASpan s,uint32_t pos,uint32_t*out){s.at=pos;return take(&s,out);}
static bool eq(ASpan*s,uint32_t value){uint32_t v;return take(s,&v)&&v==value;}
static bool str(ASpan base,uint32_t pos,const char**out){
 uint32_t n;if(!out||!at(base,pos,&n))return false;*out=NULL;
 if(!n)return true;
 if(pos>base.size||base.size-pos<4||n>base.size-pos-4||n>128)return false;
 const uint8_t*p=base.data+pos+4;
 if(p[n-1]||memchr(p,0,n-1))return false;
 *out=(const char*)p;return true;
}
static bool name(ASpan base,uint32_t pos,const char*expected,const char**out){
 const char*p=NULL;if(!str(base,pos,&p)||(!p)!=(!expected)||(p&&strcmp(p,expected)))return false;
 if(out)*out=p;return true;
}
static bool take_name(ASpan base,ASpan*s,const char*expected,const char**out){
 uint32_t n;return take(s,&n)&&name(base,n,expected,out);
}
static bool object_value(ASpan base,uint32_t to,uint32_t vo,uint32_t type,uint32_t index){
 ASpan s=base;s.at=to;uint32_t v;
 return eq(&s,type)&&eq(&s,4)&&take_name(base,&s,NULL,NULL)&&take_name(base,&s,NULL,NULL)&&
 eq(&s,0)&&at(base,vo,&v)&&v==index;
}
static const char *const names[12]={"Texture","TextureSampler","DiffuseColor","AlphaTest","FogColor","FogVector","WorldViewProj","VSArray","VSIndices","PSArray","PSIndices","ShaderIndex"};
static const uint8_t types[12]={7,10,3,3,3,3,3,16,2,15,2,2};
static const uint8_t classes[12]={4,4,1,1,1,1,2,4,0,4,0,0};
static const uint8_t rows[12]={0,0,1,1,1,1,4,0,1,0,1,1};
static const uint8_t cols[12]={0,0,4,4,3,4,4,0,1,0,1,1};
static const uint8_t elements[12]={0,0,0,0,0,0,0,4,8,4,8,0};
static const uint8_t vsidx[8]={0,1,2,3,0,1,2,3},psidx[8]={0,1,0,1,2,3,2,3};
static bool param(ASpan base,uint32_t to,uint32_t vo,unsigned i,MarvelAlphaRawParam*q){
 ASpan s=base;s.at=to;
 if(i>=12||!eq(&s,types[i])||!eq(&s,classes[i])||
 !take_name(base,&s,names[i],&q->name)||!take_name(base,&s,NULL,NULL)||!eq(&s,elements[i]))return false;
 q->type=types[i];q->source_class=classes[i];q->rows=rows[i];q->columns=cols[i];q->elements=elements[i];
 if(q->source_class==4){
  if(i==1){
   /* Actual sampler state type 0xa4 maps to texture state4, object2;
      source raw type7 in the state descriptor, actual mapping below. */
   uint32_t state,ignored,sto,svo;s=base;s.at=vo;
   if(!eq(&s,1)||!take(&s,&state)||(state&~0xa0u)!=4||
    !take(&s,&ignored)||!take(&s,&sto)||!take(&s,&svo)||!object_value(base,sto,svo,7,2))return false;
   q->word_count=1;q->words[0]=2;return true;
  }
  unsigned n=q->elements?q->elements:1,first=i==0?1:i==7?3:7;
  s=base;s.at=vo;q->word_count=(uint8_t)n;
  for(unsigned j=0;j<n;j++)if(!take(&s,&q->words[j])||q->words[j]!=first+j)return false;
  return true;
 }
 if(!eq(&s,q->columns)||!eq(&s,q->rows))return false;
 unsigned n=(q->elements?q->elements:1)*q->rows;
 if(n>8)return false;
 q->word_count=(uint8_t)(n*4);s=base;s.at=vo;
 for(unsigned j=0;j<n;j++)for(unsigned k=0;k<q->columns;k++){
  uint32_t expected=i==8?vsidx[j]:i==10?psidx[j]:0;
  if(!take(&s,&q->words[j*4+k])||q->words[j*4+k]!=expected)return false;
 }
 return true;
}
static bool span(ASpan*s,size_t length,MarvelCookedBytes*out){
 if(!out||s->at>s->size||length>s->size-s->at||length>SIZE_MAX-3)return false;
 size_t padded=(length+3)&~(size_t)3;
 if(padded>s->size-s->at)return false;
 *out=(MarvelCookedBytes){s->data+s->at,length};s->at+=padded;return true;
}
bool marvel_original_alpha_metadata_read(MarvelAlphaMetadata*out,MarvelCookedBytes raw){
 static const uint8_t expected_sha[32]={0x6d,0xb6,0x96,0x51,0x1b,0x0a,0x5a,0xe5,0x2b,0xe0,0x2c,0xff,0x9c,0x90,0x2d,0x28,0x04,0x6a,0xdb,0xcb,0x7e,0x6c,0x15,0x6a,0x09,0xb7,0xe3,0xf6,0x30,0x15,0x3a,0x48};
 uint8_t digest[32];if(!out||out->complete||!raw.data||raw.size!=5592)return false;
 marvel_product_sha256(raw.data,raw.size,digest);
 if(memcmp(digest,expected_sha,32)||word(raw.data)!=0xfeff0901u||word(raw.data+4)!=848)return false;
 MarvelAlphaMetadata m={.raw=raw};ASpan base={raw.data+8,848,0},s={raw.data+8,raw.size-8,848};
 if(!eq(&s,12)||!eq(&s,1)||!eq(&s,12)||!eq(&s,13))return false;
 for(unsigned i=0;i<12;i++){
  uint32_t to,vo;
  if(!take(&s,&to)||!take(&s,&vo)||!eq(&s,0)||!eq(&s,0)||!param(base,to,vo,i,m.params+i))return false;
 }
 if(!take_name(base,&s,"AlphaTestEffect",&m.technique)||!eq(&s,0)||!eq(&s,1)||
 !take_name(base,&s,"",&m.pass)||!eq(&s,0)||!eq(&s,2))return false;
 for(unsigned i=0;i<2;i++){
  uint32_t ignored,to,vo;
  if(!eq(&s,146+i)||!take(&s,&ignored)||!take(&s,&to)||!take(&s,&vo)||
   !object_value(base,to,vo,16-i,11+i))return false;
 }
 if(!eq(&s,9)||!eq(&s,3))return false;
 static const uint8_t order[9]={7,8,9,10,3,4,5,6,1};
 static const uint16_t lengths[9]={444,344,472,372,508,396,524,412,0};
 for(unsigned i=0;i<9;i++){
  unsigned id=order[i];MarvelAlphaRawObject*q=m.objects+id;
  if(q->present||!eq(&s,id)||!eq(&s,lengths[i])||!span(&s,lengths[i],&q->bytes))return false;
  q->type=id==1?7:id<7?16:15;q->present=true;
  if(id!=1&&(word(q->bytes.data)!=(id<7?0xfffe0200u:0xffff0200u)||
      word(q->bytes.data+q->bytes.size-4)!=0x0000ffffu))return false;
 }
 for(unsigned i=0;i<2;i++){
  unsigned id=12-i;MarvelAlphaRawObject*q=m.objects+id;
  if(!eq(&s,0)||!eq(&s,0)||!eq(&s,UINT32_MAX)||!eq(&s,1-i)||!eq(&s,2)||!eq(&s,420)||
   q->present||!span(&s,420,&q->bytes))return false;
  ASpan ps={q->bytes.data,q->bytes.size,0};
  if(!name(ps,0,i?"VSArray":"PSArray",NULL)||word(ps.data)!=8||word(ps.data+12)!=0x46580200u||
    word(ps.data+ps.size-4)!=0x0000ffffu)return false;
  q->type=15+i;q->preshader=true;q->present=true;
 }
 MarvelAlphaRawObject*q=m.objects+2;
 if(!eq(&s,UINT32_MAX)||!eq(&s,1)||!eq(&s,0)||!eq(&s,0)||!eq(&s,1)||!eq(&s,8)||
 !span(&s,8,&q->bytes)||memcmp(q->bytes.data,"Texture",8)||s.at!=s.size)return false;
 q->type=10;q->present=true;m.sampler_name=m.params[1].name;m.sampler_texture=(const char*)q->bytes.data;
 for(unsigned i=1;i<13;i++)if(!m.objects[i].present)return false;
 for(unsigned i=0;i<4;i++){m.vs[i]=(uint8_t)m.params[7].words[i];m.ps[i]=(uint8_t)m.params[9].words[i];}
 for(unsigned i=0;i<8;i++){m.vs_indices[i]=(uint8_t)m.params[8].words[i*4];m.ps_indices[i]=(uint8_t)m.params[10].words[i*4];}
 m.complete=true;*out=m;return true;
}

static void identity(float*m){for(unsigned i=0;i<16;i++)m[i]=(i%5==0)?1.f:0.f;}
static bool fail(MarvelOriginalAlphaTestEffect*e){if(e)e->failed=true;return false;}
static bool live(const MarvelOriginalAlphaTestEffect*e,bool constructing){
 return e&&!e->failed&&e->ops&&e->source_effect&&e->source_identity&&e->graphics_device&&e->device_identity&&
 e->generation&&e->constructing==constructing&&e->constructed!=constructing&&
 e->ops->owns_effect(e->ops->ctx,e,constructing);
}
static bool native(const MarvelOriginalAlphaTestEffect*e){
 return e->native_effect&&e->native_identity&&e->resource_identity&&e->metadata.complete&&
 e->ops->owns_resource(e->ops->ctx,e,e->metadata.raw,e->resource_identity)&&
 e->ops->owns_native_effect(e->ops->ctx,e,e->native_effect,e->native_identity);
}
static bool allocate(MarvelOriginalAlphaTestEffect*e,MarvelAlphaAllocationKind k,const void*p,unsigned ordinal,uint64_t*out){
 if(!live(e,true)||!p||!out||*out||e->allocation_count>=MARVEL_ALPHA_ALLOCS)return false;
 uint64_t id=0;
 if(!e->ops->retain(e->ops->ctx,e,k,p,ordinal,&id)||!id||id==e->source_identity||
 id==e->device_identity||id==e->resource_identity||id==e->native_identity)return false;
 for(size_t i=0;i<e->allocation_count;i++){
  const MarvelAlphaAllocation*a=e->allocations+i;
  if(a->object==p||a->identity==id||(a->kind==k&&a->ordinal==ordinal))return false;
 }
 *out=id;e->allocations[e->allocation_count++]=(MarvelAlphaAllocation){p,id,k,ordinal};
 return e->ops->owns_allocation(e->ops->ctx,e,k,p,ordinal,id);
}
static bool admitted(const MarvelAlphaRawParam*q){return q->type<10;}
static MarvelAlphaParameter*find(MarvelOriginalAlphaTestEffect*e,const char*n){
 for(size_t i=0;i<e->parameter_count;i++)if(!strcmp(e->params[i].name,n))return e->params+i;
 return NULL;
}
static bool build_param(MarvelOriginalAlphaTestEffect*e,unsigned raw,unsigned managed){
 MarvelAlphaParameter*p=e->params+managed;const MarvelAlphaRawParam*q=e->metadata.params+raw;
 size_t bytes=0;uint32_t*words=NULL;
 if(!admitted(q)||!native(e)||!e->ops->read_native_values(e->ops->ctx,e,raw,&words,&bytes)||!words||
 bytes!=(size_t)q->word_count*4||memcmp(words,q->words,bytes)||
 !e->ops->owns_native_values(e->ops->ctx,e,raw,words,bytes))return false;
 p->raw=q;p->name=q->name;p->semantic="";p->rows=q->rows;p->columns=q->columns;
 p->values=words;p->value_bytes=bytes;
 if(!allocate(e,MAE_VALUES,words,raw,&p->value_identity)||
 !allocate(e,MAE_ANNOTATION_LIST,&p->annotation_list,managed,&p->annotation_list)||
 !allocate(e,MAE_ANNOTATIONS,&p->annotations,managed,&p->annotations)||
 !allocate(e,MAE_PARAMETER,p,managed,&p->identity))return false;
 if(q->elements){
  /* Original #2867: int scalar arrays have eight managed children,
     no per-element annotation collection or independent native allocation.
     Child valuesSizeBytes is zero in original constructor. */
  if(q->elements!=8||q->type!=2||q->source_class!=0||q->rows!=1||q->columns!=1||
   !allocate(e,MAE_ELEMENT_LIST,&p->element_list,managed,&p->element_list))return false;
  for(unsigned i=0;i<8;i++){
   MarvelAlphaElement*x=p->elements+i;x->name=NULL;x->semantic="";
   x->rows=1;x->columns=1;x->parameter_class=0;x->parameter_type=2;
   x->values=words+4*i;x->value_bytes=0;
   if(!allocate(e,MAE_ELEMENT,x,managed*8+i,&x->identity))return false;
   ++p->element_count;
  }
  if(!allocate(e,MAE_ELEMENT_COLLECTION,&p->element_collection,managed,&p->element_collection))return false;
 }
 p->parameter_class=q->source_class==4?3:q->source_class;
 p->parameter_type=q->type;p->constructed=true;
 ++e->parameter_count;return true;
}
bool marvel_original_alpha_effect_construct(MarvelOriginalAlphaTestEffect*e,const MarvelOriginalAlphaOps*o,
 const void*effect,uint64_t identity_id,const void*device,uint64_t device_id,uint64_t generation){
 if(!e||e->constructing||e->constructed||e->failed||!o||!effect||!identity_id||!device||!device_id||
 effect==device||identity_id==device_id||!generation||
 !o->owns_effect||!o->read_resource||!o->owns_resource||!o->retain||!o->owns_allocation||
 !o->base_graphics_resource||!o->create_native_effect||!o->owns_native_effect||
 !o->read_native_values||!o->owns_native_values||!o->select_actual_technique||!o->owns_set)return false;
 *e=(MarvelOriginalAlphaTestEffect){.ops=o,.source_effect=effect,.graphics_device=device,
 .source_identity=identity_id,.device_identity=device_id,.generation=generation,.constructing=true};
 if(!live(e,true))return fail(e);
 /* Original #3004 field initializers before base. Actual #2969 static
    resource getter is evaluated before #2810 base ctor. */
 identity(e->world);identity(e->view);identity(e->projection);
 e->diffuse[0]=e->diffuse[1]=e->diffuse[2]=1.f;e->alpha=1.f;e->fog_end=1.f;
 e->alpha_function=6;e->dirty_flags=UINT32_MAX;
 MarvelCookedBytes raw={0};
 if(!o->read_resource(o->ctx,e,&raw,&e->resource_identity)||!e->resource_identity||
 e->resource_identity==identity_id||e->resource_identity==device_id||
 !o->owns_resource(o->ctx,e,raw,e->resource_identity)||
 !marvel_original_alpha_metadata_read(&e->metadata,raw)||
 !allocate(e,MAE_SAMPLER_MAP,&e->sampler_map,0,&e->sampler_map)||
 !o->base_graphics_resource(o->ctx,e))return fail(e);
 /* Structural preflight above, actual native CreateEffect now. Must not
    pass on metadata only; root native owner proves SM2/preshader resources. */
 if(!o->create_native_effect(o->ctx,e,&e->metadata,&e->native_effect,&e->native_identity)||
 !native(e)||e->native_identity==identity_id||e->native_identity==device_id||
 e->native_identity==e->resource_identity||e->native_identity==e->sampler_map||
 !allocate(e,MAE_META,&e->metadata,0,&e->metadata_identity)||
 !allocate(e,MAE_PARAMETER_LIST,&e->parameter_list,0,&e->parameter_list))return fail(e);
 /* #2817 exact raw order, sampler dictionary insertion after actual
    Texture parameter already exists, shader arrays excluded. */
 for(unsigned raw_index=0;raw_index<12;raw_index++){
  const MarvelAlphaRawParam*q=e->metadata.params+raw_index;
  if(raw_index==1){
   e->sampler_entry.sampler=e->metadata.sampler_name;
   e->sampler_entry.texture=find(e,e->metadata.sampler_texture);
   if(!e->sampler_entry.texture||!allocate(e,MAE_SAMPLER_ENTRY,&e->sampler_entry,0,&e->sampler_entry.identity))return fail(e);
   continue;
  }
  if(q->type==15||q->type==16)continue;
  if(!admitted(q)||e->parameter_count>=MARVEL_ALPHA_MANAGED_PARAMS||
   !build_param(e,raw_index,(unsigned)e->parameter_count))return fail(e);
 }
 if(e->parameter_count!=MARVEL_ALPHA_MANAGED_PARAMS||
 !allocate(e,MAE_PARAMETER_COLLECTION,&e->parameter_collection,0,&e->parameter_collection)||
 !allocate(e,MAE_TECHNIQUE_LIST,&e->technique_list,0,&e->technique_list))return fail(e);
 MarvelOriginalEffectTechnique*t=&e->technique;MarvelOriginalEffectPass*p=&t->pass;
 t->name=e->metadata.technique;p->name=e->metadata.pass;p->index=0;
 if(!allocate(e,MAE_PASS_LIST,&t->pass_list,0,&t->pass_list)||
 !allocate(e,MAE_PASS_ANNOTATION_LIST,&p->annotation_list,0,&p->annotation_list)||
 !allocate(e,MAE_PASS_ANNOTATIONS,&p->annotations,0,&p->annotations)||
 !allocate(e,MAE_PASS,p,0,&p->identity)||
 !allocate(e,MAE_PASS_COLLECTION,&t->pass_collection,0,&t->pass_collection)||
 !allocate(e,MAE_TECHNIQUE_ANNOTATION_LIST,&t->annotation_list,0,&t->annotation_list)||
 !allocate(e,MAE_TECHNIQUE_ANNOTATIONS,&t->annotations,0,&t->annotations)||
 !allocate(e,MAE_TECHNIQUE,t,0,&t->identity)||
 !allocate(e,MAE_TECHNIQUE_COLLECTION,&e->technique_collection,0,&e->technique_collection)||
 !o->select_actual_technique(o->ctx,e,t))return fail(e);
 e->current_technique=t;
 if(!allocate(e,MAE_STATE_CHANGES,&e->state_changes,0,&e->state_changes_identity))return fail(e);
 e->state_changes.render_count=e->state_changes.sampler_count=e->state_changes.vertex_sampler_count=0;
 /* #3007 exact sequential Effect.Parameters[...] cache stores. */
 e->texture=find(e,"Texture");e->diffuse_param=find(e,"DiffuseColor");
 e->alpha_test=find(e,"AlphaTest");e->fog_color=find(e,"FogColor");e->fog_vector=find(e,"FogVector");
 e->wvp=find(e,"WorldViewProj");e->shader_index=find(e,"ShaderIndex");
 if(!e->texture||e->texture!=e->sampler_entry.texture||!e->diffuse_param||!e->alpha_test||
 !e->fog_color||!e->fog_vector||!e->wvp||!e->shader_index||!native(e)||!live(e,true))return fail(e);
 e->constructing=false;e->constructed=true;return true;
}
bool marvel_original_alpha_effect_owns(const MarvelOriginalAlphaTestEffect*e,const void*source,uint64_t id){
 if(!live(e,false)||e->source_effect!=source||e->source_identity!=id||!native(e)||
 e->parameter_count!=MARVEL_ALPHA_MANAGED_PARAMS||!e->parameter_collection||!e->technique_collection||
 e->current_technique!=&e->technique||!e->state_changes_identity||e->allocation_count>MARVEL_ALPHA_ALLOCS)return false;
 for(size_t i=0;i<e->allocation_count;i++){
  const MarvelAlphaAllocation*a=e->allocations+i;
  if(!a->identity||!a->object||!e->ops->owns_allocation(e->ops->ctx,e,a->kind,a->object,a->ordinal,a->identity))return false;
 }
 unsigned n=0;
 for(unsigned i=0;i<12;i++){
  const MarvelAlphaRawParam*q=e->metadata.params+i;if(!admitted(q))continue;
  const MarvelAlphaParameter*p=e->params+n++;
  if(!p->constructed||p->raw!=q||p->name!=q->name||!p->semantic||*p->semantic||
  p->parameter_class!=(q->source_class==4?3:q->source_class)||p->parameter_type!=q->type||
  p->rows!=q->rows||p->columns!=q->columns||p->element_count!=q->elements||
  p->value_bytes!=(size_t)q->word_count*4||
  !e->ops->owns_native_values(e->ops->ctx,e,i,p->values,p->value_bytes))return false;
  for(unsigned j=0;j<p->element_count;j++){
   const MarvelAlphaElement*x=p->elements+j;
   if(!x->identity||x->name||!x->semantic||*x->semantic||x->rows!=1||x->columns!=1||
    x->parameter_class||x->parameter_type!=2||x->value_bytes||x->values!=p->values+4*j)return false;
  }
 }
 return n==e->parameter_count&&e->texture==e->params&&e->texture==e->sampler_entry.texture&&
 e->diffuse_param==e->params+1&&e->alpha_test==e->params+2&&e->fog_color==e->params+3&&
 e->fog_vector==e->params+4&&e->wvp==e->params+5&&e->shader_index==e->params+8;
}
static bool is_identity(const float*a,size_t n){
 if(!a||n!=16)return false;
 for(unsigned i=0;i<16;i++)if(a[i]!=(i%5==0?1.f:0.f))return false;
 return true;
}
bool marvel_original_alpha_effect_source_set(MarvelOriginalAlphaTestEffect*e,const void*renderer,uint64_t visit,
 MarvelAlphaSetter k,const float*a,size_t n,int value){
 if(!e||!renderer||!visit||visit<=e->setter_visit||e->source_setters>=7||
 k!=(MarvelAlphaSetter)(e->source_setters+1)||!marvel_original_alpha_effect_owns(e,e->source_effect,e->source_identity)||
 !e->ops->owns_set(e->ops->ctx,e,k,renderer,visit,a,n,value))return false;
 switch(k){
 case MAE_SET_VERTEX_COLOR:if(a||n||value!=1)return false;
  if(!e->vertex_color){e->vertex_color=true;e->dirty_flags|=128;}break;
 case MAE_SET_DIFFUSE:if(!a||n!=3||a[0]!=1.f||a[1]!=1.f||a[2]!=1.f)return false;
  memcpy(e->diffuse,a,3*sizeof(float));e->dirty_flags|=8;break;
 case MAE_SET_FUNCTION:if(a||n||value!=6)return false;e->alpha_function=value;e->dirty_flags|=64;break;
 case MAE_SET_REFERENCE:if(a||n||value!=0)return false;e->reference_alpha=value;e->dirty_flags|=64;break;
 case MAE_SET_WORLD:if(!is_identity(a,n))return false;memcpy(e->world,a,16*sizeof(float));e->dirty_flags|=17;break;
 case MAE_SET_VIEW:if(!is_identity(a,n))return false;memcpy(e->view,a,16*sizeof(float));e->dirty_flags|=17;break;
 case MAE_SET_PROJECTION:
  if(!a||n!=16)return false;
  for(unsigned i=0;i<16;i++)if(!isfinite(a[i]))return false;
  memcpy(e->projection,a,16*sizeof(float));e->dirty_flags|=1;break;
 default:return false;
 }
 ++e->source_setters;e->setter_visit=visit;return true;
}
