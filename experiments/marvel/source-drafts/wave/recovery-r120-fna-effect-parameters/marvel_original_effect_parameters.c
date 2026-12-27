
#include "marvel_original_effect_parameters.h"
#include <string.h>
#include <math.h>
/* Object-level table interpretation follows the source of MojoShader
 * 9d1045f2f8949ec3182ec35683b7f569f655e47a (FNA 22.05 gitlink).
 * This bounded native implementation deliberately admits only the exact
 * authored shapes used by the nine original effects. Shader execution
 * remains the separate source program owner. */
static uint32_t word(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
typedef struct Span {const uint8_t*data;size_t size,at;} Span;
static bool read32(Span*s,uint32_t*out){
 if(!s||!out||s->at>s->size||s->size-s->at<4)return false;
 *out=word(s->data+s->at);s->at+=4;return true;
}
static bool at32(Span s,uint32_t at,uint32_t*out){s.at=at;return read32(&s,out);}
static bool readstr(Span base,uint32_t off,const char**out){
 uint32_t n;
 if(!out||!at32(base,off,&n))return false;
 *out=NULL;if(!n)return true;
 if(off>base.size||base.size-off<4||n>base.size-off-4||n>128)return false;
 const uint8_t*p=base.data+off+4;
 if(p[n-1]||memchr(p,0,n-1))return false;
 *out=(const char*)p;return true;
}
static bool rawparam(Span base,uint32_t typeoff,uint32_t valoff,MarvelOriginalEffectRawParameter*p){
 Span s=base;s.at=typeoff;uint32_t type,cl,no,so,elems;const char*sem=NULL;
 if(!read32(&s,&type)||!read32(&s,&cl)||!read32(&s,&no)||!read32(&s,&so)||!read32(&s,&elems)||
 elems||!readstr(base,no,&p->name)||!p->name||!*p->name||!readstr(base,so,&sem)||sem)return false;
 p->source_type=(uint8_t)type;p->source_class=(uint8_t)cl;p->type_offset=typeoff;p->value_offset=valoff;
 if(type==12&&cl==4){
  uint32_t states;if(!at32(base,valoff,&states)||states)return false;
  p->sampler=true;return true; /* FNA #2817: no states, no mapping or EffectParameter */
 }
 uint32_t cols,rows;
 if(type!=3||cl>2||!read32(&s,&cols)||!read32(&s,&rows)||
 (cl==0&&(rows!=1||cols!=1))||(cl==1&&(rows!=1||(cols!=2&&cols!=4)))||
 (cl==2&&(rows!=4||cols!=4)))return false;
 p->rows=(uint8_t)rows;p->columns=(uint8_t)cols;p->value_count=(uint8_t)(rows*4);
 /* MojoShader readvalue expands each raw row to four registers. Retain
    exact raw bits in those lanes; padding is actual source parser zero. */
 s=base;s.at=valoff;
 for(uint32_t y=0;y<rows;y++)for(uint32_t x=0;x<cols;x++){
  uint32_t bits;float f;
  if(!read32(&s,&bits))return false;
  memcpy(&f,&bits,4);if(!isfinite(f))return false;
  p->initial_bits[y*4+x]=bits;
 }
 return true;
}
static bool shaderstate(Span base,uint32_t to,uint32_t vo,uint32_t type,uint32_t object){
 Span s=base;s.at=to;uint32_t v,cl,no,so,e;const char*name=NULL,*semantic=NULL;
 return read32(&s,&v)&&v==type&&read32(&s,&cl)&&cl==4&&read32(&s,&no)&&read32(&s,&so)&&
 read32(&s,&e)&&!e&&readstr(base,no,&name)&&!name&&readstr(base,so,&semantic)&&!semantic&&
 at32(base,vo,&v)&&v==object;
}
static const MarvelOriginalEffectRawParameter*rawfind(const MarvelOriginalEffectMetadata*m,const char*n){
 for(size_t j=0;j<m->raw_count;j++)if(!strcmp(m->params[j].name,n))return m->params+j;
 return NULL;
}
static bool shaderjoin(const MarvelOriginalEffectMetadata*m,const MarvelSourceShaderProgram*s){
 /* Only cross-check original executable references AFTER full object table
    enumeration. Never derive the source roster/absence from CTAB. */
 if(!s->accepted)return false;
 for(size_t j=0;j<s->parameter_count;j++){
  const MarvelShaderParameter*q=s->parameters+j;
  const MarvelOriginalEffectRawParameter*p=rawfind(m,q->name);
  if(!p)return false;
  if(q->register_set==3){if(!p->sampler||q->count!=1)return false;}
  else if(q->register_set==2){if(p->sampler||q->count!=p->rows)return false;}
  else return false;
 }
 return true;
}
bool marvel_original_effect_metadata_decode(MarvelOriginalEffectMetadata*out,const MarvelOriginalEffectProgram*p){
 if(!out||out->complete||!p||!p->accepted||!p->raw.data||p->raw.size<128||p->raw.size%4||
 p->raw.size>128*1024||word(p->raw.data)!=0xfeff0901u)return false;
 const uint32_t table=word(p->raw.data+4);
 if(!table||table>p->raw.size-8)return false;
 Span base={.data=p->raw.data+8,.size=table},s={.data=p->raw.data+8,.size=p->raw.size-8,.at=table};
 MarvelOriginalEffectMetadata m={.raw=p->raw};
 uint32_t pc,tc,ignored,objects;
 if(!read32(&s,&pc)||!pc||pc>MARVEL_FNA_EFFECT_ROWS||!read32(&s,&tc)||tc!=1||
 !read32(&s,&ignored)||!read32(&s,&objects)||objects!=3)return false;
 for(size_t j=0;j<pc;j++){
  uint32_t to,vo,flags,ann;MarvelOriginalEffectRawParameter*q=m.params+j;
  if(!read32(&s,&to)||!read32(&s,&vo)||!read32(&s,&flags)||flags||!read32(&s,&ann)||ann||
   !rawparam(base,to,vo,q))return false;
  if(rawfind(&m,q->name))return false;
  ++m.raw_count;if(q->sampler)++m.sampler_count;else ++m.visible_count;
 }
 if(!m.visible_count||m.raw_count!=pc)return false;
 uint32_t no,ann,passes,states;
 if(!read32(&s,&no)||!readstr(base,no,&m.technique_name)||!m.technique_name||!*m.technique_name||
 !read32(&s,&ann)||ann||!read32(&s,&passes)||passes!=1||
 !read32(&s,&no)||!readstr(base,no,&m.pass_name)||!m.pass_name||
 !read32(&s,&ann)||ann||!read32(&s,&states)||states!=2)return false;
 for(uint32_t j=0;j<2;j++){
  uint32_t st,to,vo;
  if(!read32(&s,&st)||st!=146+j||!read32(&s,&ignored)||!read32(&s,&to)||!read32(&s,&vo)||
  !shaderstate(base,to,vo,16-j,1+j))return false;
 }
 uint32_t small,large;
 if(!read32(&s,&small)||small||!read32(&s,&large)||large!=2)return false;
 for(unsigned j=0;j<2;j++){
  uint32_t tech,pass,state,type,length;
  if(!read32(&s,&tech)||tech||!read32(&s,&pass)||pass||!read32(&s,&ignored)||
   !read32(&s,&state)||state>1||!read32(&s,&type)||type||!read32(&s,&length)||
   !length||length%4||s.at>s.size||length>s.size-s.at)return false;
  MarvelCookedBytes*b=state?&m.pixel:&m.vertex;
  const MarvelSourceShaderProgram*q=state?&p->pixel:&p->vertex;
  if(b->data||q->bytecode.data!=s.data+s.at||q->bytecode.size!=length)return false;
  *b=(MarvelCookedBytes){s.data+s.at,length};s.at+=length;
 }
 if(s.at!=s.size||!m.vertex.data||!m.pixel.data||!shaderjoin(&m,&p->vertex)||!shaderjoin(&m,&p->pixel))return false;
 const MarvelOriginalEffectRawParameter*wvp=rawfind(&m,"WorldViewProj"),*diff=rawfind(&m,"DiffuseColor");
 if(!wvp||wvp->source_class!=2||wvp->source_type!=3||!diff||diff->source_class!=1||diff->columns!=4)return false;
 m.complete=true;*out=m;return true;
}
static bool fail(MarvelOriginalEffectParameterCollection*c){if(c)c->failed=true;return false;}
static bool live(const MarvelOriginalEffectParameterCollection*c,bool building){
 if(!c||c->failed||!c->ops||!c->physical_owner||!c->entry||!c->source_effect||!c->source_identity||
 !c->sampler_map_identity||!c->generation||c->generation!=c->physical_owner->generation||
 c->constructing!=building||c->constructed==building)return false;
 bool member=false;
 for(size_t j=0;j<c->physical_owner->installed;j++)if(c->entry==c->physical_owner->entries+j){member=true;break;}
 return member&&marvel_original_effect_owns((void*)c->physical_owner,c->entry->name,c->entry->identity)&&
 c->ops->owns_effect(c->ops->ctx,c,building);
}
static bool allocate(MarvelOriginalEffectParameterCollection*c,MarvelOriginalEffectAllocationKind k,const void*p,unsigned ordinal,uint64_t*out){
 if(!live(c,true)||!p||!out||*out||c->allocation_count>=MARVEL_FNA_EFFECT_ALLOCS)return false;
 uint64_t id=0;
 if(!c->ops->retain(c->ops->ctx,c,k,p,ordinal,&id)||!id||id==c->entry->identity||
 id==c->source_identity||id==c->sampler_map_identity)return false;
 for(size_t j=0;j<c->allocation_count;j++)if(c->allocations[j].identity==id||c->allocations[j].object==p)return false;
 *out=id;c->allocations[c->allocation_count++]=(MarvelOriginalEffectAllocation){p,id,k,ordinal};
 return c->ops->owns_allocation(c->ops->ctx,c,k,p,ordinal,id);
}
bool marvel_original_effect_parameters_construct(MarvelOriginalEffectParameterCollection*c,const MarvelOriginalEffectParameterOps*o,
 const MarvelOriginalEffectOwner*owner,const MarvelOriginalEffectEntry*entry,const void*source,uint64_t identity,uint64_t sampler_map){
 if(!c||c->constructed||c->constructing||c->failed||!o||!o->owns_effect||!o->retain||!o->owns_allocation||!o->owns_find||!o->owns_set||
 !owner||!entry||!source||!identity||!sampler_map||identity==sampler_map||!owner->generation)return false;
 *c=(MarvelOriginalEffectParameterCollection){.ops=o,.physical_owner=owner,.entry=entry,.source_effect=source,
  .source_identity=identity,.sampler_map_identity=sampler_map,.generation=owner->generation,.constructing=true};
 if(!live(c,true)||!marvel_original_effect_metadata_decode(&c->metadata,&entry->program)||
 !allocate(c,MOE_META,&c->metadata,0,&c->metadata_identity))return fail(c);
 /* Native effect values first, in actual raw parameter order. All sampler
    values have zero states, original samplerMap construction is external. */
 size_t j=0;
 for(size_t i=0;i<c->metadata.raw_count;i++){
  const MarvelOriginalEffectRawParameter*q=c->metadata.params+i;
  if(q->sampler)continue;
  MarvelOriginalEffectParameter*r=c->parameters+j;
  r->source=q;r->name=q->name;r->semantic="";r->rows=q->rows;r->columns=q->columns;
  r->parameter_class=q->source_class;r->parameter_type=q->source_type;r->value_bytes=(size_t)q->value_count*4;
  memcpy(r->values,q->initial_bits,r->value_bytes);
  if(!allocate(c,MOE_VALUES,r->values,(unsigned)i,&r->value_identity))return fail(c);
  ++j;
 }
 if(j!=c->metadata.visible_count||!allocate(c,MOE_PARAM_LIST,&c->parameter_list,0,&c->parameter_list))return fail(c);
 /* FNA #2817 forward raw params, skip actual sampler types, one real
    empty annotation List/Collection per numeric parameter then constructor. */
 for(size_t i=0;i<j;i++){
  MarvelOriginalEffectParameter*r=c->parameters+i;
  if(!allocate(c,MOE_ANNOTATION_LIST,&r->annotation_list,(unsigned)i,&r->annotation_list)||
   !allocate(c,MOE_ANNOTATIONS,&r->annotations,(unsigned)i,&r->annotations)||
   !allocate(c,MOE_PARAM,r,(unsigned)i,&r->identity))return fail(c);
  r->constructed=true;++c->parameter_count;
 }
 if(!allocate(c,MOE_PARAMETER_COLLECTION,&c->parameter_collection,0,&c->parameter_collection)||
 !allocate(c,MOE_TECHNIQUE_LIST,&c->technique_list,0,&c->technique_list))return fail(c);
 /* FNA #2817 technique/pass list and parameter-free annotations in exact
    source order, then #2810 selects Technique[0] and allocates stateChanges. */
 MarvelOriginalEffectTechnique*t=&c->technique;MarvelOriginalEffectPass*p=&t->pass;
 t->name=c->metadata.technique_name;p->name=c->metadata.pass_name;p->index=0;
 if(!allocate(c,MOE_PASS_LIST,&t->pass_list,0,&t->pass_list)||
 !allocate(c,MOE_PASS_ANNOTATION_LIST,&p->annotation_list,0,&p->annotation_list)||
 !allocate(c,MOE_PASS_ANNOTATIONS,&p->annotations,0,&p->annotations)||
 !allocate(c,MOE_PASS,p,0,&p->identity)||
 !allocate(c,MOE_PASS_COLLECTION,&t->pass_collection,0,&t->pass_collection)||
 !allocate(c,MOE_TECHNIQUE_ANNOTATION_LIST,&t->annotation_list,0,&t->annotation_list)||
 !allocate(c,MOE_TECHNIQUE_ANNOTATIONS,&t->annotations,0,&t->annotations)||
 !allocate(c,MOE_TECHNIQUE,t,0,&t->identity)||
 !allocate(c,MOE_TECHNIQUE_COLLECTION,&c->technique_collection,0,&c->technique_collection))return fail(c);
 c->current_technique=t;
 if(!allocate(c,MOE_STATE_CHANGES,&c->state_changes,0,&c->state_changes_identity))return fail(c);
 c->state_changes.render_count=0;c->state_changes.sampler_count=0;c->state_changes.vertex_sampler_count=0;
 /* Original pointers are unspecified until Apply; only source count fields
    are asserted initialized. Root performs actual GraphicsResource cache publication later. */
 if(!live(c,true))return fail(c);
 c->constructing=false;c->constructed=true;
 return true; /* durable owns() requires actual subsequent cache publication */
}
bool marvel_original_effect_parameters_owns(const MarvelOriginalEffectParameterCollection*c,const void*source,uint64_t identity){
 if(!live(c,false)||c->source_effect!=source||c->source_identity!=identity||!c->metadata.complete||
 c->metadata.raw.data!=c->entry->program.raw.data||c->metadata.raw.size!=c->entry->program.raw.size||
 c->parameter_count!=c->metadata.visible_count||!c->parameter_collection||!c->technique_collection||
 c->current_technique!=&c->technique||!c->technique.identity||!c->technique.pass.identity||
 !c->state_changes_identity||c->allocation_count>MARVEL_FNA_EFFECT_ALLOCS)return false;
 for(size_t j=0;j<c->allocation_count;j++){
  const MarvelOriginalEffectAllocation*a=c->allocations+j;
  if(!a->identity||!a->object||!c->ops->owns_allocation(c->ops->ctx,c,a->kind,a->object,a->ordinal,a->identity))return false;
 }
 size_t n=0;
 for(size_t j=0;j<c->metadata.raw_count;j++){
  const MarvelOriginalEffectRawParameter*q=c->metadata.params+j;if(q->sampler)continue;
  const MarvelOriginalEffectParameter*r=c->parameters+n++;
  if(!r->constructed||!r->identity||!r->value_identity||r->source!=q||r->name!=q->name||
  !r->semantic||*r->semantic||r->parameter_class!=q->source_class||r->parameter_type!=3||
  r->rows!=q->rows||r->columns!=q->columns||r->value_bytes!=(size_t)q->value_count*4)return false;
 }
 return n==c->parameter_count;
}
bool marvel_original_effect_parameters_find(MarvelOriginalEffectParameterCollection*c,const void*shader,uint64_t visit,
 const char*name,MarvelOriginalEffectParameter**out){
 if(!c||!shader||!visit||visit<=c->last_visit||!name||!out||
 !marvel_original_effect_parameters_owns(c,c->source_effect,c->source_identity)||
 !c->ops->owns_find(c->ops->ctx,c,shader,visit,name))return false;
 /* Actual FNA #2912 forward exact String.Equals then null if no match. */
 *out=NULL;
 for(size_t j=0;j<c->parameter_count;j++)if(!strcmp(c->parameters[j].name,name)){*out=c->parameters+j;break;}
 c->last_visit=visit;return true;
}
static bool set_live(MarvelOriginalEffectParameterCollection*c,const void*shader,uint64_t visit,MarvelOriginalEffectParameter*r,
 MarvelOriginalEffectSetKind kind,const float*values,size_t n){
 if(!c||!shader||!visit||visit<=c->last_visit||!r||!values||
 !marvel_original_effect_parameters_owns(c,c->source_effect,c->source_identity))return false;
 bool member=false;for(size_t j=0;j<c->parameter_count;j++)if(r==c->parameters+j){member=true;break;}
 if(!member||r->writes==SIZE_MAX)return false;
 for(size_t j=0;j<n;j++)if(!isfinite(values[j]))return false;
 return c->ops->owns_set(c->ops->ctx,c,shader,visit,r,kind,values,n);
}
bool marvel_original_effect_parameters_set_matrix(MarvelOriginalEffectParameterCollection*c,const void*shader,uint64_t visit,
 MarvelOriginalEffectParameter*r,const float m[16]){
 if(!set_live(c,shader,visit,r,MOE_SET_MATRIX,m,16)||r->parameter_class!=2||r->rows!=4||r->columns!=4||r->value_bytes!=64)return false;
 /* FNA #2896 exact column vectors M11,M21,M31,M41,...M14,M24,M34,M44. */
 for(unsigned col=0;col<4;col++)for(unsigned row=0;row<4;row++)r->values[col*4+row]=m[row*4+col];
 ++r->writes;c->last_visit=visit;return true;
}
bool marvel_original_effect_parameters_set_vector4(MarvelOriginalEffectParameterCollection*c,const void*shader,uint64_t visit,
 MarvelOriginalEffectParameter*r,const float v[4]){
 if(!set_live(c,shader,visit,r,MOE_SET_VECTOR4,v,4)||r->parameter_class!=1||r->rows!=1||r->columns!=4||r->value_bytes!=16)return false;
 memcpy(r->values,v,16);++r->writes;c->last_visit=visit;return true; /* FNA #2908 XYZW */
}
