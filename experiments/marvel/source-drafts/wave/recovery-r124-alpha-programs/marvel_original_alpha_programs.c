
#include "marvel_original_alpha_programs.h"
#include "marvel_stage01_product_level_format.h"
#include <math.h>
#include <string.h>
static uint32_t word(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static float flt(uint32_t u){float f;memcpy(&f,&u,4);return f;}
static float mul(float a,float b){volatile float f=a*b;return f;}
static float add(float a,float b){volatile float f=a+b;return f;}
static float sub(float a,float b){volatile float f=a-b;return f;}
static float dot(const float*a,const float*b){return add(add(add(mul(a[0],b[0]),mul(a[1],b[1])),mul(a[2],b[2])),mul(a[3],b[3]));}
static bool allfinite(const float*a,unsigned n){for(unsigned i=0;i<n;i++)if(!isfinite(a[i]))return false;return true;}
/* Original exact readsmallobjects order, followed by large type2 PRES
 * objects. Hashes certify only authored supplied source spans, not generic
 * shader acceptance or GPU submission. */
static const struct {unsigned id,size;uint8_t sha[32];} exact[]={
{7,444,{0x42,0xa9,0xfe,0x5f,0x80,0x2f,0x31,0xeb,0x59,0x76,0xc0,0xa8,0x5d,0xad,0x6f,0x74,0xf2,0x03,0x71,0x88,0x53,0xa6,0xee,0x76,0x3a,0xbf,0x5a,0x41,0x11,0xd3,0x29,0xa0}},
{8,344,{0x3e,0x34,0x21,0x29,0xd1,0x4f,0x63,0xa4,0x73,0x48,0xc0,0xfd,0x34,0xb5,0x86,0xcc,0x2d,0xfc,0x66,0x3a,0x9c,0xef,0x3e,0x6b,0x5c,0x13,0xcc,0x4c,0xcf,0xde,0x6c,0x4c}},
{9,472,{0x5c,0xb3,0x72,0xbf,0xfc,0x3d,0xb3,0x53,0x46,0x97,0x4f,0x82,0xd6,0x45,0xf2,0x5e,0x12,0xdf,0xf4,0xce,0x8f,0x02,0xd2,0x93,0xa6,0x11,0xbf,0x94,0xaf,0x6c,0x87,0x2a}},
{10,372,{0x6b,0xa6,0xb8,0x6d,0x46,0x4e,0x4e,0xae,0x87,0xc3,0xcf,0xfe,0x95,0x2b,0xaf,0x6c,0xab,0x72,0xf4,0xe5,0xf2,0x6d,0x9f,0x1f,0xdb,0x82,0x6d,0xbb,0x2d,0xa4,0xbe,0x2d}},
{3,508,{0x35,0x7c,0x44,0x32,0x68,0x0f,0xd0,0x67,0x3d,0x0b,0x87,0x0b,0x23,0x04,0x6d,0xac,0x69,0x75,0xaa,0x35,0x0b,0x63,0x96,0x75,0x9f,0x9f,0x94,0x1c,0xea,0x1f,0xc7,0x80}},
{4,396,{0xf2,0x93,0xe9,0x6b,0x59,0x3f,0xca,0xab,0x07,0x6d,0x8b,0x08,0x9c,0x59,0x4d,0x7c,0xa9,0x0b,0x62,0xca,0x0c,0x13,0x40,0x60,0x4c,0x42,0x5a,0x09,0x46,0xee,0xdb,0x3d}},
{5,524,{0xd9,0x74,0xd6,0x4e,0x4f,0xc6,0xc0,0x45,0x6a,0x84,0x53,0x48,0x34,0xf7,0x7d,0x0d,0x1f,0x75,0x8c,0x0e,0x7c,0x38,0x0b,0xf7,0x16,0x31,0x4e,0x1a,0x0b,0x56,0x75,0x94}},
{6,412,{0x3c,0x63,0x1d,0x1c,0x5b,0xe4,0xbd,0x37,0x32,0x72,0x86,0x0a,0x2c,0x70,0x1d,0x4d,0x96,0xa9,0xcf,0x27,0x75,0xa6,0x77,0x3a,0xb8,0x1e,0x11,0xa3,0x2b,0xe7,0xab,0x23}},
{12,420,{0x35,0x25,0xa2,0xfa,0x91,0x95,0xcd,0xf4,0x26,0x7d,0x4b,0x0c,0x9b,0x5b,0xdb,0x14,0x9f,0xdc,0x76,0x76,0x5e,0xb6,0x2a,0xa6,0xd2,0xb0,0x33,0x13,0x6b,0x0f,0x46,0x15}},
{11,420,{0xbd,0x86,0x0a,0xd2,0xc2,0xaf,0x04,0x72,0xed,0x3d,0x5d,0x41,0x81,0x6f,0xd9,0x1e,0xcb,0x80,0x21,0x9a,0x81,0x34,0x52,0x6d,0x56,0x59,0x6e,0xf2,0x98,0xc0,0x49,0x1d}},
};
static bool pres(const MarvelAlphaRawObject*q,unsigned id){
 const uint8_t*p=q->bytes.data;const char*n=id==11?"VSArray":"PSArray";
 if(word(p)!=8||memcmp(p+4,n,8)||word(p+12)!=0x46580200u)return false;
 /* Original FXLC: one MOV (one component), single array input item32,
    register base0, output0. CLIT empty. CTAB contains actual index array
    and ShaderIndex. Exact full source digest independently binds all. */
 const uint8_t*w=p+12;
 static const uint32_t tail[]={0x0002fffeu,0x54494c43u,0,0x000efffeu,0x434c5846u,
  1,0x10000001u,1,1,2,32,2,0,0,4,0,0xf0f0f0f0u,0x0f0f0f0fu,0x0000ffffu};
 for(unsigned i=0;i<sizeof(tail)/sizeof(tail[0]);i++)if(word(w+(83+i)*4)!=tail[i])return false;
 return word(w+4)==0x0051fffeu&&word(w+8)==0x42415443u;
}
bool marvel_original_alpha_programs_decode(const MarvelAlphaMetadata*m,MarvelAlphaRoutine out[13]){
 if(!m||!m->complete||!out)return false;
 MarvelAlphaMetadata raw={0};MarvelAlphaRoutine r[13]={0};
 if(!marvel_original_alpha_metadata_read(&raw,m->raw))return false;
 for(unsigned i=0;i<13;i++)if(out[i].accepted||out[i].identity)return false;
 for(unsigned i=0;i<10;i++){
  unsigned id=exact[i].id;const MarvelAlphaRawObject*q=m->objects+id,*a=raw.objects+id;
  uint8_t h[32];
  if(!q->present||q->bytes.data!=a->bytes.data||q->bytes.size!=a->bytes.size||
   q->bytes.size!=exact[i].size||q->preshader!=a->preshader||q->type!=a->type)return false;
  marvel_product_sha256(q->bytes.data,q->bytes.size,h);
  if(memcmp(h,exact[i].sha,32))return false;
  bool v=id<=6||id==11;
  if(q->preshader){if(id<11||!pres(q,id))return false;}
  else if(id>=11||word(q->bytes.data)!=(v?0xfffe0200u:0xffff0200u)||
      word(q->bytes.data+q->bytes.size-4)!=0xffffu)return false;
  r[id]=(MarvelAlphaRoutine){q->bytes,0,id,v,q->preshader,true};
 }
 memcpy(out,r,sizeof r);return true;
}
bool marvel_original_alpha_variants(const uint32_t va[4],const uint32_t vi[32],const uint32_t pa[4],const uint32_t pi[32],uint32_t index,unsigned*v,unsigned*p){
 static const uint8_t vx[]={0,1,2,3,0,1,2,3},px[]={0,1,0,1,2,3,2,3};
 if(!va||!vi||!pa||!pi||!v||!p||v==p||index>=8)return false;
 /* Source MojoShader CommitChanges compacts integer scalar arrays from
    padded native values to integer input registers 0..7; ShaderIndex is
    int register8. Actual FXLC MOV indirect reads array[index], stores float
    selector, then selects source shader object from the actual object array. */
 for(unsigned i=0;i<4;i++)if(va[i]!=3+i||pa[i]!=7+i)return false;
 for(unsigned i=0;i<8;i++)if(vi[i*4]!=vx[i]||pi[i*4]!=px[i])return false;
 float vs=(float)vi[index*4],ps=(float)pi[index*4];
 *v=va[(unsigned)vs];*p=pa[(unsigned)ps];return true;
}
static bool fail(MarvelOriginalAlphaPrograms*p){if(p)p->failed=true;return false;}
static bool reserved(const MarvelOriginalAlphaPrograms*p,uint64_t id){
 const MarvelOriginalAlphaTestEffect*e=p->effect;
 return !id||id==p->native_identity||id==p->source_identity||id==p->device_identity||
 id==e->resource_identity||id==e->sampler_map;
}
bool marvel_original_alpha_programs_prepare(MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaProgramOps*o,MarvelOriginalAlphaTestEffect*e,uint64_t id){
 if(!p||p->prepared||p->preparing||p->failed||!o||!e||!e->constructing||e->constructed||e->failed||
 !e->metadata.complete||!e->source_identity||!e->device_identity||!e->generation||!e->resource_identity||!e->sampler_map||
 !id||id==e->source_identity||id==e->device_identity||id==e->resource_identity||id==e->sampler_map||
 !o->owns_create||!o->retain_program||!o->owns_program||!o->owns_native||!o->owns_select||
 !o->owns_apply||!o->activate||!o->owns_active||!o->owns_draw||!o->owns_vertex||!o->owns_fragment||!o->sample)return false;
 *p=(MarvelOriginalAlphaPrograms){.ops=o,.effect=e,.metadata=&e->metadata,.native_identity=id,
 .generation=e->generation,.source_identity=e->source_identity,.device_identity=e->device_identity,.preparing=true};
 if(!o->owns_create(o->ctx,p,e,id)||!marvel_original_alpha_programs_decode(p->metadata,p->routines))return fail(p);
 for(unsigned i=0;i<12;i++)memcpy(p->values[i],p->metadata->params[i].words,sizeof p->values[i]);
 p->render[0].type=146;p->render[0].selector=p->routines+11;
 p->render[1].type=147;p->render[1].selector=p->routines+12;
 for(unsigned i=0;i<10;i++){
  MarvelAlphaRoutine*r=p->routines+exact[i].id;uint64_t rid=0;
  if(!o->retain_program(o->ctx,p,r,&rid)||reserved(p,rid))return fail(p);
  for(unsigned j=0;j<i;j++)if(p->routines[exact[j].id].identity==rid)return fail(p);
  r->identity=rid;if(!o->owns_program(o->ctx,p,r,rid))return fail(p);
 }
 p->sampler.name=p->metadata->sampler_name;p->sampler.mapping=p->metadata->sampler_texture;
 p->sampler.sampler_register=0;p->sampler.state_type=4;p->sampler.object_index=2;
 p->preparing=false;p->prepared=true;
 return o->owns_native(o->ctx,p,e,id)||fail(p);
}
bool marvel_original_alpha_programs_owns(const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,uint64_t id){
 if(!p||!p->prepared||p->preparing||p->failed||!e||e->failed||p->effect!=e||p->metadata!=&e->metadata||
 !id||p->native_identity!=id||p->generation!=e->generation||p->source_identity!=e->source_identity||p->device_identity!=e->device_identity||
 ((e->native_effect||e->native_identity||e->constructed)&&(e->native_effect!=p||e->native_identity!=id))||
 (p->selected&&p->current_technique!=&e->technique)||(e->current_technique&&e->current_technique!=p->current_technique)||
 (e->constructed&&!p->selected))return false;
 for(unsigned i=0;i<10;i++){
  const MarvelAlphaRoutine*r=p->routines+exact[i].id;
  if(!r->accepted||!r->identity||r->object!=exact[i].id||r->bytes.data!=e->metadata.objects[r->object].bytes.data||
   r->bytes.size!=exact[i].size||!p->ops->owns_program(p->ops->ctx,p,r,r->identity))return false;
 }
 return p->ops->owns_native(p->ops->ctx,p,e,id);
}
bool marvel_original_alpha_programs_read_values(MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,unsigned i,uint32_t**v,size_t*n){
 if(!v||!n)return false;*v=NULL;*n=0;
 if(!p||!marvel_original_alpha_programs_owns(p,e,p->native_identity)||i>=12||e->metadata.params[i].type>=10)return false;
 *v=p->values[i];*n=(size_t)e->metadata.params[i].word_count*4;return true;
}
bool marvel_original_alpha_programs_owns_values(const MarvelOriginalAlphaPrograms*p,const MarvelOriginalAlphaTestEffect*e,unsigned i,const uint32_t*v,size_t n){
 return p&&marvel_original_alpha_programs_owns(p,e,p->native_identity)&&i<12&&e->metadata.params[i].type<10&&
 v==p->values[i]&&n==(size_t)e->metadata.params[i].word_count*4;
}
bool marvel_original_alpha_programs_select(MarvelOriginalAlphaPrograms*p,MarvelOriginalAlphaTestEffect*e,const MarvelOriginalEffectTechnique*t){
 if(!p||p->selected||!e||!e->constructing||e->current_technique||
 !marvel_original_alpha_programs_owns(p,e,p->native_identity)||t!=&e->technique||!t->identity||!t->pass.identity||
 t->pass.index||e->parameter_count!=9||!p->ops->owns_select(p->ops->ctx,p,e,t))return false;
 p->selected=true;p->current_technique=t;return true;
}
bool marvel_original_alpha_vertex_math(unsigned id,const MarvelAlphaConstants*c,const uint8_t*v,size_t z,MarvelAlphaVertexResult*out){
 if(id<3||id>6||!c||!v||z!=24||!out||!allfinite(c->wvp,16)||!allfinite(c->diffuse,4)||!allfinite(c->fog_vector,4))return false;
 float pos[]={flt(word(v)),flt(word(v+4)),flt(word(v+8)),1.f};
 MarvelAlphaVertexResult r={.uv={flt(word(v+16)),flt(word(v+20))}};
 if(!allfinite(pos,4)||!allfinite(r.uv,2))return false;
 for(unsigned i=0;i<4;i++){r.clip[i]=dot(pos,c->wvp+i*4);r.color[i]=id>=5?mul(c->diffuse[i],(float)v[12+i]/255.f):c->diffuse[i];}
 if(id==3||id==5){float f=dot(pos,c->fog_vector);if(!isfinite(f))return false;r.fog=f<0?0:f>1?1:f;}
 if(!allfinite(r.clip,4)||!allfinite(r.color,4))return false;*out=r;return true;
}
bool marvel_original_alpha_pixel_math(unsigned id,const MarvelAlphaConstants*c,const MarvelAlphaFragment*i,const float s[4],MarvelAlphaPixelResult*out){
 if(id<7||id>10||!c||!i||!s||!out||!allfinite(c->alpha_test,4)||!allfinite(c->fog_color,3)||!allfinite(i->color,4)||
 !isfinite(i->fog)||!allfinite(i->uv,2)||!allfinite(s,4))return false;
 MarvelAlphaPixelResult r={0};
 for(unsigned j=0;j<4;j++)r.rgba[j]=mul(s[j],i->color[j]);
 /* Original MAD r1.a, sample.a, vertex.a, -AlphaTest.x; CMP chooses
    .w if nonnegative, otherwise .z; TEXKILL discards negative lanes.
    Eq/Ne variants add ABS and subtract AlphaTest.y before CMP. */
 float d=sub(r.rgba[3],c->alpha_test[0]);
 if(id>=9)d=sub(fabsf(d),c->alpha_test[1]);
 if(!isfinite(d))return false;
 r.discarded=(d>=0?c->alpha_test[3]:c->alpha_test[2])<0.f;
 if(!r.discarded&&(id==7||id==9))
  for(unsigned j=0;j<3;j++)r.rgba[j]=add(mul(i->fog,sub(mul(c->fog_color[j],r.rgba[3]),r.rgba[j])),r.rgba[j]);
 if(!allfinite(r.rgba,4))return false;*out=r;return true;
}
static void copyf(float*out,const uint32_t*in,unsigned n){for(unsigned i=0;i<n;i++)out[i]=flt(in[i]);}
bool marvel_original_alpha_programs_apply(MarvelOriginalAlphaPrograms*p,MarvelOriginalAlphaTestEffect*e,const MarvelOriginalEffectPass*pass,uint64_t visit){
 if(!p||!e||p->applying||!visit||visit<=p->apply_visit||!e->constructed||!p->selected||
 !marvel_original_alpha_programs_owns(p,e,p->native_identity)||pass!=&e->technique.pass||pass->index||
 !p->ops->owns_apply(p->ops->ctx,p,e,pass,visit))return false;
 unsigned v=0,f=0;
 if(!marvel_original_alpha_variants(p->values[7],p->values[8],p->values[9],p->values[10],p->values[11][0],&v,&f))return false;
 copyf(p->constants.wvp,p->values[6],16);copyf(p->constants.diffuse,p->values[2],4);
 copyf(p->constants.fog_vector,p->values[5],4);copyf(p->constants.alpha_test,p->values[3],4);
 copyf(p->constants.fog_color,p->values[4],3);
 if(!allfinite(p->constants.wvp,16)||!allfinite(p->constants.diffuse,4)||!allfinite(p->constants.fog_vector,4)||
 !allfinite(p->constants.alpha_test,4)||!allfinite(p->constants.fog_color,3))return false;
 p->applying=true;p->pending_apply=visit;p->applied=false;
 e->state_changes.render_count=2;e->state_changes.render=p->render;
 e->state_changes.sampler_count=1;e->state_changes.sampler=&p->sampler;
 e->state_changes.vertex_sampler_count=0;e->state_changes.vertex_sampler=NULL;
 p->active_vertex=p->routines+v;p->active_pixel=p->routines+f;
 if(!p->ops->activate(p->ops->ctx,p,p->active_vertex,p->active_pixel,&p->constants,visit)||
 !p->ops->owns_active(p->ops->ctx,p,visit))return fail(p);
 p->apply_visit=visit;p->pending_apply=0;p->applying=false;p->applied=true;return true;
}
static bool draw(const MarvelOriginalAlphaPrograms*p,const void*d,uint64_t visit){
 return p&&d&&p->applied&&!p->applying&&visit&&visit==p->apply_visit&&p->active_vertex&&p->active_pixel&&
 marvel_original_alpha_programs_owns(p,p->effect,p->native_identity)&&
 p->ops->owns_active(p->ops->ctx,p,visit)&&p->ops->owns_draw(p->ops->ctx,p,d,visit);
}
bool marvel_original_alpha_programs_vertex(const MarvelOriginalAlphaPrograms*p,const void*d,uint64_t visit,const uint8_t*v,size_t size,MarvelAlphaVertexResult*out){
 if(!draw(p,d,visit)||!p->ops->owns_vertex(p->ops->ctx,p,d,v,size))return false;
 MarvelAlphaVertexResult r;
 if(!out||!marvel_original_alpha_vertex_math(p->active_vertex->object,&p->constants,v,size,&r)||!draw(p,d,visit))return false;
 *out=r;return true;
}
bool marvel_original_alpha_programs_pixel(const MarvelOriginalAlphaPrograms*p,const void*d,uint64_t visit,const MarvelAlphaFragment*i,MarvelAlphaPixelResult*out){
 if(!i||!out||!draw(p,d,visit)||!p->ops->owns_fragment(p->ops->ctx,p,d,i)||!allfinite(i->uv,2))return false;
 float s[4];MarvelAlphaPixelResult r;
 if(!p->ops->sample(p->ops->ctx,p,d,i->uv[0],i->uv[1],s)||
 !marvel_original_alpha_pixel_math(p->active_pixel->object,&p->constants,i,s,&r)||!draw(p,d,visit))return false;
 *out=r;return true;
}
