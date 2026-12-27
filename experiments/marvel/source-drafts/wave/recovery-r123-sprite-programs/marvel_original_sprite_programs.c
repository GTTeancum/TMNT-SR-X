
#include "marvel_original_sprite_programs.h"
#include "marvel_stage01_product_level_format.h"
#include <limits.h>
#include <math.h>
#include <string.h>
/* Only exact user-provided FNA embedded SpriteEffect PS2/VS2.
 * Original metadata source R122 independently validates the full 1104-byte
 * resource; the two shader bodies are additionally validated here against
 * their actual CTAB and instruction/operand semantics. No general SM2. */
static uint32_t u32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static uint16_t u16(const uint8_t*p){return (uint16_t)((uint16_t)p[0]|(uint16_t)p[1]<<8);}
static bool have(size_t z,size_t at,size_t count){return at<=z&&count<=z-at;}
static bool string_at(const uint8_t*p,size_t z,size_t at,const char*expected,const char**out){
 size_t n=strlen(expected)+1;if(!have(z,at,n)||memcmp(p+at,expected,n))return false;
 if(out)*out=(const char*)p+at;
 return true;
}
static bool ctab(MarvelSpriteRoutine*q,const uint8_t*c,size_t z,bool v){
 uint32_t version=v?0xfffe0200u:0xffff0200u;
 if(z!=(v?200:136)||u32(c)!=28||u32(c+8)!=version||u32(c+12)!=1||u32(c+16)!=28||
 u32(c+20)!=0x20000000u||!string_at(c,z,u32(c+4),"Microsoft (R) HLSL Shader Compiler 9.29.952.3111",NULL)||
 !string_at(c,z,u32(c+24),v?"vs_2_0":"ps_2_0",NULL))return false;
 const uint8_t*r=c+28;uint32_t ty=u32(r+12),defaults=u32(r+16);
 if(!string_at(c,z,u32(r),v?"MatrixTransform":"TextureSampler",&q->parameter_name)||
 u16(r+4)!=(v?2:3)||u16(r+6)!=0||u16(r+8)!=(v?4:1)||!have(z,ty,16))return false;
 const uint8_t*t=c+ty;
 if(u16(t)!=(v?3:4)||u16(t+2)!=(v?3:12)||u16(t+4)!=(v?4:1)||
 u16(t+6)!=(v?4:1)||u16(t+8)!=1||u16(t+10)!=0||u32(t+12)!=0)return false;
 if(v){
  if(!have(z,defaults,64)||!defaults)return false;
  for(unsigned i=0;i<16;i++)if(u32(c+defaults+i*4))return false;
 }else if(defaults)return false;
 q->register_set=v?2:3;q->register_index=0;q->register_count=v?4:1;return true;
}
static bool routine(MarvelSpriteRoutine*out,MarvelCookedBytes code,bool vertex,unsigned id){
 /* Exact original shader instruction stream after the CTAB comment.
    These validation tokens express the source op/operand choices; the
    bytecode itself remains in the authorized private resource, not code. */
 static const uint32_t ps[]={
  0x0200001fu,0x80000000u,0x900f0000u, /* dcl color v0 */
  0x0200001fu,0x80000000u,0xb0030000u, /* dcl t0.xy */
  0x0200001fu,0x90000000u,0xa00f0800u, /* dcl_2d s0 */
  0x03000042u,0x800f0000u,0xb0e40000u,0xa0e40800u, /* texld r0,t0,s0 */
  0x03000005u,0x800f0000u,0x80e40000u,0x90e40000u, /* mul r0,r0,v0 */
  0x02000001u,0x800f0800u,0x80e40000u, /* mov oC0,r0 */
  0x0000ffffu
 };
 static const uint32_t vs[]={
  0x0200001fu,0x8000000au,0x900f0000u, /* dcl COLOR v0 */
  0x0200001fu,0x80000005u,0x900f0001u, /* dcl TEXCOORD v1 */
  0x0200001fu,0x80000000u,0x900f0002u, /* dcl POSITION v2 */
  0x03000009u,0xc0010000u,0x90e40002u,0xa0e40000u, /* dp4 oPos.x,v2,c0 */
  0x03000009u,0xc0020000u,0x90e40002u,0xa0e40001u,
  0x03000009u,0xc0040000u,0x90e40002u,0xa0e40002u,
  0x03000009u,0xc0080000u,0x90e40002u,0xa0e40003u,
  0x02000001u,0xd00f0000u,0x90e40000u, /* mov oD0,v0 */
  0x02000001u,0xe0030000u,0x90e40001u, /* mov oT0.xy,v1 */
  0x0000ffffu
 };
 if(!out||out->accepted||out->identity||!code.data||code.size!=(vertex?340:232)||
 u32(code.data)!=(vertex?0xfffe0200u:0xffff0200u)||id!=(vertex?3:4))return false;
 uint32_t comment=u32(code.data+4);unsigned words=vertex?51:35;
 if(comment!=(words<<16|0xfffeu)||u32(code.data+8)!=0x42415443u)return false;
 size_t first=8+(size_t)words*4;
 const uint32_t*expected=vertex?vs:ps;
 size_t count=vertex?sizeof(vs)/sizeof(vs[0]):sizeof(ps)/sizeof(ps[0]);
 if(first>code.size||code.size-first!=count*4)return false;
 MarvelSpriteRoutine q={.bytecode=code,.object_index=id,.vertex=vertex,.instructions=vertex?9:6};
 if(!ctab(&q,code.data+12,(size_t)(words-1)*4,vertex))return false;
 for(size_t i=0;i<count;i++)if(u32(code.data+first+i*4)!=expected[i])return false;
 q.accepted=true;*out=q;return true;
}
bool marvel_original_sprite_programs_decode(const MarvelSpriteEffectMetadata*m,MarvelSpriteRoutine*pixel,MarvelSpriteRoutine*vertex){
 if(!m||!m->complete||!pixel||!vertex||pixel==vertex||pixel->accepted||vertex->accepted||
 pixel->identity||vertex->identity)return false;
 MarvelSpriteEffectMetadata raw={0};
 if(!marvel_original_sprite_effect_metadata(&raw,m->raw)||raw.pixel.data!=m->pixel.data||
 raw.pixel.size!=m->pixel.size||raw.vertex.data!=m->vertex.data||raw.vertex.size!=m->vertex.size||
 raw.pixel_object!=m->pixel_object||raw.vertex_object!=m->vertex_object||
 raw.texture_object!=m->texture_object||memcmp(raw.matrix_words,m->matrix_words,sizeof(raw.matrix_words)))return false;
 MarvelSpriteRoutine p={0},v={0};
 if(!routine(&p,m->pixel,false,m->pixel_object)||!routine(&v,m->vertex,true,m->vertex_object))return false;
 *pixel=p;*vertex=v;return true;
}
static bool fail(MarvelOriginalSpritePrograms*p){if(p)p->failed=true;return false;}
static bool identity_reserved(const MarvelOriginalSpritePrograms*p,uint64_t id){
 const MarvelOriginalSpriteEffect*e=p->effect;
 return !id||id==p->native_identity||id==p->source_identity||id==p->batch_identity||id==p->device_identity||
 id==e->resource_identity||id==e->sampler_map;
}
static bool retain(MarvelOriginalSpritePrograms*p,MarvelSpriteRoutine*r){
 if(!p->preparing||!r->accepted||r->identity)return false;
 uint64_t id=0;
 if(!p->ops->retain_shader(p->ops->ctx,p,r,&id)||identity_reserved(p,id)||
 id==p->pixel.identity||id==p->vertex.identity)return false;
 r->identity=id;return p->ops->owns_shader(p->ops->ctx,p,r,id);
}
bool marvel_original_sprite_programs_prepare(MarvelOriginalSpritePrograms*p,const MarvelOriginalSpriteProgramOps*o,
 MarvelOriginalSpriteEffect*e,uint64_t native_id){
 if(!p||p->prepared||p->preparing||p->failed||!o||!e||!e->constructing||e->constructed||e->failed||
 !e->metadata.complete||!e->source_effect||!e->sprite_batch||!e->graphics_device||!e->source_identity||
 !e->device_identity||!e->batch_identity||!e->generation||!e->resource_identity||!e->sampler_map||
 !native_id||native_id==e->source_identity||native_id==e->batch_identity||native_id==e->device_identity||
 native_id==e->resource_identity||native_id==e->sampler_map||
 !o->owns_create||!o->retain_shader||!o->owns_shader||!o->owns_native||!o->owns_select||
 !o->owns_matrix_write||!o->owns_apply||!o->activate||!o->owns_active||
 !o->owns_draw||!o->owns_vertex||!o->owns_fragment||!o->sample)return false;
 *p=(MarvelOriginalSpritePrograms){.ops=o,.effect=e,.metadata=&e->metadata,.native_identity=native_id,
 .generation=e->generation,.source_identity=e->source_identity,.device_identity=e->device_identity,
 .batch_identity=e->batch_identity,.preparing=true};
 if(!o->owns_create(o->ctx,p,e,native_id)||
 !marvel_original_sprite_programs_decode(p->metadata,&p->pixel,&p->vertex))return fail(p);
 /* Actual native parameter values and technique/pass state descriptors
    precede native large-object shader compilation. */
 p->texture_object=p->metadata->texture_object;
 memcpy(p->matrix_words,p->metadata->matrix_words,sizeof(p->matrix_words));
 p->shader_objects[0]=p->vertex.object_index;p->shader_objects[1]=p->pixel.object_index;
 p->render_states[0]=(MarvelSpriteNativeRenderState){146,p->vertex.object_index,p->shader_objects,&p->vertex};
 p->render_states[1]=(MarvelSpriteNativeRenderState){147,p->pixel.object_index,p->shader_objects+1,&p->pixel};
 if(!retain(p,&p->pixel)||!retain(p,&p->vertex))return fail(p);
 p->sampler_state=(MarvelSpriteNativeSamplerState){4,2,p->metadata->sampler_mapping};
 p->sampler_register=(MarvelSpriteNativeSamplerRegister){p->metadata->sampler,0,1,&p->sampler_state};
 p->preparing=false;p->prepared=true;
 return p->ops->owns_native(p->ops->ctx,p,e,native_id)||fail(p);
}
bool marvel_original_sprite_programs_owns(const MarvelOriginalSpritePrograms*p,const MarvelOriginalSpriteEffect*e,uint64_t native_id){
 if(!p||!p->prepared||p->preparing||p->failed||!p->ops||!e||e->failed||p->effect!=e||
 p->metadata!=&e->metadata||!e->metadata.complete||p->native_identity!=native_id||!native_id||
 p->generation!=e->generation||p->source_identity!=e->source_identity||p->device_identity!=e->device_identity||
 p->batch_identity!=e->batch_identity||!p->pixel.accepted||!p->vertex.accepted||!p->pixel.identity||
 !p->vertex.identity||p->pixel.identity==p->vertex.identity||p->texture_object!=1||
 p->pixel.bytecode.data!=e->metadata.pixel.data||p->pixel.bytecode.size!=e->metadata.pixel.size||
 p->vertex.bytecode.data!=e->metadata.vertex.data||p->vertex.bytecode.size!=e->metadata.vertex.size||
 p->shader_objects[0]!=3||p->shader_objects[1]!=4||
 p->render_states[0].type!=146||p->render_states[0].object_index!=3||
 p->render_states[0].object_value!=p->shader_objects||p->render_states[0].program!=&p->vertex||
 p->render_states[1].type!=147||p->render_states[1].object_index!=4||
 p->render_states[1].object_value!=p->shader_objects+1||p->render_states[1].program!=&p->pixel||
 p->sampler_state.type!=4||p->sampler_state.object_index!=2||p->sampler_state.mapping!=e->metadata.sampler_mapping||
 p->sampler_register.name!=e->metadata.sampler||p->sampler_register.sampler_register||
 p->sampler_register.sampler_state_count!=1||p->sampler_register.sampler_states!=&p->sampler_state)return false;
 if((e->native_effect||e->native_identity||e->constructed)&&
  (e->native_effect!=p||e->native_identity!=native_id))return false;
 if((p->selected&&p->current_technique!=&e->technique)||
 (!p->selected&&p->current_technique)||
 (e->current_technique&&e->current_technique!=p->current_technique)||
 (e->constructed&&(!p->selected||e->current_technique!=p->current_technique)))return false;
 return p->ops->owns_shader(p->ops->ctx,p,&p->pixel,p->pixel.identity)&&
 p->ops->owns_shader(p->ops->ctx,p,&p->vertex,p->vertex.identity)&&
 p->ops->owns_native(p->ops->ctx,p,e,native_id);
}
bool marvel_original_sprite_programs_read_values(MarvelOriginalSpritePrograms*p,const MarvelOriginalSpriteEffect*e,
 unsigned raw_index,uint32_t**values,size_t*extent){
 if(!values||!extent)return false;*values=NULL;*extent=0;
 if(!p||!marvel_original_sprite_programs_owns(p,e,p->native_identity))return false;
 if(raw_index==0){*values=&p->texture_object;*extent=4;return true;}
 if(raw_index==2){*values=p->matrix_words;*extent=sizeof(p->matrix_words);return true;}
 return false;
}
bool marvel_original_sprite_programs_owns_values(const MarvelOriginalSpritePrograms*p,const MarvelOriginalSpriteEffect*e,
 unsigned raw_index,const uint32_t*values,size_t extent){
 if(!p||!marvel_original_sprite_programs_owns(p,e,p->native_identity))return false;
 return raw_index==0?(values==&p->texture_object&&extent==4):
 raw_index==2?(values==p->matrix_words&&extent==sizeof(p->matrix_words)):false;
}
bool marvel_original_sprite_programs_select(MarvelOriginalSpritePrograms*p,MarvelOriginalSpriteEffect*e,
 const MarvelOriginalEffectTechnique*t){
 if(!p||p->selected||!e||!e->constructing||e->constructed||e->current_technique||
 !marvel_original_sprite_programs_owns(p,e,p->native_identity)||t!=&e->technique||
 t->name!=e->metadata.technique||!t->identity||!t->pass.identity||t->pass.index||
 e->parameter_count!=2||!p->ops->owns_select(p->ops->ctx,p,e,t))return false;
 p->current_technique=t;p->selected=true;return true;
}

static bool batch_live(const MarvelOriginalSpritePrograms*p,const void*batch){
 const MarvelOriginalSpriteEffect*e=p?p->effect:NULL;
 return p&&e&&e->constructed&&!e->constructing&&e->bound_batch&&e->sprite_batch==batch&&
 p->selected&&p->current_technique==&e->technique&&
 e->params[0].values==&p->texture_object&&e->params[0].value_bytes==4&&!e->params[0].texture&&
 e->params[1].values==p->matrix_words&&e->params[1].value_bytes==sizeof(p->matrix_words)&&
 marvel_original_sprite_programs_owns(p,e,p->native_identity);
}
static bool finite4(const float*v){return isfinite(v[0])&&isfinite(v[1])&&isfinite(v[2])&&isfinite(v[3]);}
static uint32_t bits(float f){uint32_t u;memcpy(&u,&f,sizeof(u));return u;}
static float flt(uint32_t u){float f;memcpy(&f,&u,sizeof(f));return f;}
/* Keep source float multiply/add steps separate; no fused operation or
 * generic matrix implementation. This is mathematical source translation,
 * not a proprietary GPU rounding/precision claim. */
static float multiply(float a,float b){volatile float f=a*b;return f;}
static float add(float a,float b){volatile float f=a+b;return f;}
static float sub(float a,float b){volatile float f=a-b;return f;}
bool marvel_original_sprite_programs_write_matrix(MarvelOriginalSpritePrograms*p,const void*batch,uint64_t visit,
 const float m[16],unsigned width,unsigned height){
 if(!p||p->applying||!visit||visit<=p->matrix_visit||!m||!width||!height||
 width>INT_MAX||height>INT_MAX||!batch_live(p,batch)||
 !p->ops->owns_matrix_write(p->ops->ctx,p,batch,visit,m,width,height))return false;
 for(unsigned i=0;i<16;i++)if(!isfinite(m[i]))return false;
 /* Source #3633 divides DOUBLE 2 by viewport.Width and DOUBLE -2 by
    viewport.Height then conv.r4, direct column writes into native values. */
 float sx=(float)(2.0/(double)width),sy=(float)(-2.0/(double)height),out[16];
 for(unsigned r=0;r<4;r++){
  out[r]=sub(multiply(sx,m[r*4]),m[r*4+3]);
  out[4+r]=add(multiply(sy,m[r*4+1]),m[r*4+3]);
  out[8+r]=m[r*4+2];out[12+r]=m[r*4+3];
 }
 for(unsigned i=0;i<16;i++)if(!isfinite(out[i]))return false;
 for(unsigned i=0;i<16;i++)p->matrix_words[i]=bits(out[i]);
 p->matrix_visit=visit;return batch_live(p,batch)||fail(p);
}
bool marvel_original_sprite_programs_apply(MarvelOriginalSpritePrograms*p,MarvelOriginalSpriteEffect*e,
 const MarvelOriginalEffectPass*pass,uint64_t matrix_visit,uint64_t visit){
 if(!p||!e||p->effect!=e||p->applying||!matrix_visit||matrix_visit!=p->matrix_visit||
 !visit||visit<=p->apply_visit||visit<=matrix_visit||!batch_live(p,e->sprite_batch)||
 pass!=&e->technique.pass||pass!=&p->current_technique->pass||!pass->identity||pass->index||
 !p->ops->owns_apply(p->ops->ctx,p,e,pass,matrix_visit,visit))return false;
 for(unsigned i=0;i<16;i++)if(!isfinite(flt(p->matrix_words[i])))return false;
 p->applying=true;p->pending_apply=visit;p->applied=false;
 /* Corresponding native MojoShader BeginPass/CommitChanges: actual two
    render-state rows are shader selection 146/147; PS has one sampler
    register with one state4 and actual Texture mapping, VS no sampler.
    Plain Effect.OnApply is literal-ret. FNA state processing skips shader
    rows; mapped managed Texture null, no Texture slot write here. */
 e->state_changes.render_count=2;e->state_changes.render=p->render_states;
 e->state_changes.sampler_count=1;e->state_changes.sampler=&p->sampler_register;
 e->state_changes.vertex_sampler_count=0;e->state_changes.vertex_sampler=NULL;
 memcpy(p->applied_matrix,p->matrix_words,sizeof(p->applied_matrix));
 if(!p->ops->activate(p->ops->ctx,p,&e->state_changes,p->applied_matrix,visit)||
 !p->ops->owns_active(p->ops->ctx,p,visit)||!batch_live(p,e->sprite_batch))return fail(p);
 p->applied_matrix_visit=matrix_visit;p->apply_visit=visit;p->pending_apply=0;
 p->applying=false;p->applied=true;return true;
}
static bool draw_live(const MarvelOriginalSpritePrograms*p,const MarvelSpriteDrawScope*d){
 if(!p||!d||!p->applied||p->applying||!p->apply_visit||p->applied_matrix_visit!=p->matrix_visit||
 d->apply_visit!=p->apply_visit||d->draw_visit<=d->apply_visit||!batch_live(p,d->batch)||
 d->device!=p->effect->graphics_device||!d->vertex_buffer||!d->vertex_identity||!d->index_buffer||!d->index_identity||
 !d->target||!d->target_identity||!d->texture||!d->texture_identity||!d->sampler||!d->sampler_identity||
 !d->count||d->start_sprite>=2048||d->count>2048-d->start_sprite)return false;
 /* Root proves actual #3634 customEffect NULL. Builtin was applied at
    PrepRenderState even when a later custom pass replaces it; that is not
    sufficient authority to run these routines on custom draws. */
 return p->ops->owns_active(p->ops->ctx,p,d->apply_visit)&&p->ops->owns_draw(p->ops->ctx,p,d);
}
bool marvel_original_sprite_programs_vertex(const MarvelOriginalSpritePrograms*p,const MarvelSpriteDrawScope*d,
 unsigned index,const uint8_t*packed,size_t size,MarvelSpriteVertexOutput*out){
 if(!out||!packed||size!=24||!draw_live(p,d)||index<d->start_sprite*4u||
 index>=(d->start_sprite+d->count)*4u||
 !p->ops->owns_vertex(p->ops->ctx,p,d,index,packed,size))return false;
 /* Actual packed source VertexPositionColorTexture, source declaration
    POSITION float3 offset0, COLOR normalized byte4 offset12, TEX float2
    offset16. D3D input expansion POSITION.w=1. */
 float v[4]={flt(u32(packed)),flt(u32(packed+4)),flt(u32(packed+8)),1.f};
 MarvelSpriteVertexOutput result={.uv={flt(u32(packed+16)),flt(u32(packed+20))}};
 if(!finite4(v)||!isfinite(result.uv[0])||!isfinite(result.uv[1]))return false;
 for(unsigned i=0;i<4;i++){
  /* Original VS dp4 oPos component vs c0..c3, then exact pass-through. */
  float a=multiply(v[0],flt(p->applied_matrix[i*4])),
        b=multiply(v[1],flt(p->applied_matrix[i*4+1])),
        c=multiply(v[2],flt(p->applied_matrix[i*4+2])),
        f=multiply(v[3],flt(p->applied_matrix[i*4+3]));
  result.clip[i]=add(add(add(a,b),c),f);
  result.color[i]=(float)packed[12+i]/255.f;
 }
 if(!finite4(result.clip)||!draw_live(p,d))return false;
 *out=result;return true;
}
bool marvel_original_sprite_programs_pixel(const MarvelOriginalSpritePrograms*p,const MarvelSpriteDrawScope*d,
 const MarvelSpriteFragment*in,float rgba[4]){
 if(!in||!rgba||!draw_live(p,d)||!finite4(in->color)||!isfinite(in->uv[0])||!isfinite(in->uv[1])||
 !p->ops->owns_fragment(p->ops->ctx,p,d,in))return false;
 float sampled[4],out[4];
 /* Original #3634 device.Textures[0] is actual batch texture before draw.
    Actual sampler state of slot0 determines sampling; no guessed clamp. */
 if(!p->ops->sample(p->ops->ctx,p,d,in->uv[0],in->uv[1],sampled)||!finite4(sampled))return false;
 for(unsigned i=0;i<4;i++)out[i]=multiply(sampled[i],in->color[i]); /* texld, mul, mov */
 if(!finite4(out)||!draw_live(p,d))return false;
 memcpy(rgba,out,sizeof(out));return true;
}
