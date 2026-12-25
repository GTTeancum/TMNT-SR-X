/* Actual nine original FXB/18 CTAB source programs, explicit host fixture
 * renderer/texture callbacks. Does not prove native guest display, actual
 * renderer source ApplyData execution or native sampler residency. */
#include "marvel_original_effect_source_operands.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
typedef struct Fixture {
 MarvelCookedBytes manifest,raw[9];MarvelOriginalEffectOwner *owner;
 uint64_t id[9];const MarvelOriginalEffectSourceOperands*data;
 bool apply_live,samplers_live;int source_subject,native_texture,native_palette;
} Fixture;
static const char*names[]={"IndexedEffect","SimpleShaderEffect","GradientFontEffect","InnerOutlineFontEffect","InnerGlowFontEffect","TintedFlashEffect","IndexedTintedFlashEffect","OutlineEffect","CRTFilterEffect"};
static size_t indexof(const char*n){for(size_t i=0;i<9;i++){char k[80];snprintf(k,sizeof k,"Shaders\\%s",names[i]);if(!strcmp(n,k))return i;}return SIZE_MAX;}
static MarvelCookedBytes readf(const char*p){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);assert(n>0);uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data==b.data&&a.size==b.size;}
static bool manifest(void*u,MarvelCookedBytes b,uint64_t g){Fixture*f=u;return g==1&&same(b,f->manifest);}
static bool read_raw(void*u,const char*k,MarvelCookedBytes*out){Fixture*f=u;size_t i=indexof(k);if(i>=9)return false;*out=f->raw[i];return true;}
static bool owns_raw(void*u,const char*k,MarvelCookedBytes b,uint64_t g){Fixture*f=u;size_t i=indexof(k);return g==1&&i<9&&same(b,f->raw[i]);}
static bool install(void*u,const char*k,size_t i){Fixture*f=u;return i==f->owner->installed&&indexof(k)==i;}
static bool sampler_install(void*u){Fixture*f=u;return f->owner->installed==5;}
static bool no_execute(void*u,const char*k,uint64_t i,const MarvelSourceShaderInvocation*x,bool p){(void)u;(void)k;(void)i;(void)x;(void)p;return false;}
static bool owns_apply(void*u,const MarvelOriginalEffectOwner*o,const char*k,uint64_t id,const MarvelOriginalEffectSourceOperands*d,bool pixel){
 Fixture*f=u;size_t i=indexof(k);(void)pixel;return f->apply_live&&o==f->owner&&i<9&&f->id[i]==id&&d==f->data&&d->actual_shader_data==&f->source_subject&&d->effect_generation==1&&d->apply_generation==2;
}
static bool owns_sampler(void*u,const MarvelOriginalEffectOwner*o,const char*k,uint64_t id,const MarvelOriginalEffectSourceOperands*d,unsigned slot,const MarvelOriginalEffectSampler*s){
 Fixture*f=u;if(!f->samplers_live||!owns_apply(u,o,k,id,d,true)||slot>1)return false;
 return slot?s==&d->palette&&s->source_texture==&f->source_subject&&s->native_backing==&f->native_palette&&s->lease==4:
     s==&d->texture&&s->source_texture==&f->source_subject&&s->native_backing==&f->native_texture&&s->lease==3;
}
static bool sample(void*u,unsigned slot,float x,float y,MarvelShaderVec*out){(void)u;(void)slot;(void)x;(void)y;(void)out;return false;}
static const MarvelShaderParameter*param(const MarvelSourceShaderProgram*p,const char*n){for(size_t i=0;i<p->parameter_count;i++)if(!strcmp(p->parameters[i].name,n))return p->parameters+i;return NULL;}
static void vcheck(const MarvelSourceShaderProgram*p,const MarvelSourceShaderInvocation*x,const char*n,float a,float b,float c,float d){
 const MarvelShaderParameter*q=param(p,n);if(!q)return;const MarvelShaderVec*v=x->constants+q->index;
 assert(fabsf(v->c[0]-a)<1e-6f&&fabsf(v->c[1]-b)<1e-6f&&fabsf(v->c[2]-c)<1e-6f&&fabsf(v->c[3]-d)<1e-6f);
}
int main(int argc,char**argv){assert(argc==3);Fixture f={0};MarvelOriginalEffectOwner o={0};f.owner=&o;f.manifest=readf(argv[1]);
 for(size_t i=0;i<9;i++){char path[4096];snprintf(path,sizeof path,"%s/Shaders/%s.fxb",argv[2],names[i]);f.raw[i]=readf(path);}
 MarvelOriginalEffectOwnerOps a={&f,manifest,read_raw,owns_raw,install,sampler_install,no_execute};uint64_t serial=0,sampler_id=0;
 assert(marvel_original_effect_owner_prepare(&o,f.manifest,1,&serial,a));
 for(size_t i=0;i<9;i++){char k[80];snprintf(k,sizeof k,"Shaders\\%s",names[i]);if(i==5)assert(marvel_original_effect_install_sampler(&o,&sampler_id));assert(marvel_original_effect_install(&o,k,&f.id[i]));}
 MarvelOriginalEffectSourceOperands d={.actual_shader_data=&f.source_subject,.effect_generation=1,.apply_generation=2,.matrix_source=MARVEL_EFFECT_MATRIX_RENDERER_BEGIN,
  .world_view_projection={1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16},.diffuse_rgba={255,128,64,1},
  .text_rgba={2,3,4,5},.text2_rgba={6,7,8,9},.text_outline_rgba={10,11,12,13},.flash_rgba={14,15,16,17},.outline_rgba={18,19,20,21},
  .texture_size={32,64},.gradient_y=.25f,.game_resolution={480,270},.display_resolution={640,480},.game_scale=1.25f,.palette_id=3,.flash_mode=2,
  .frame_rect={1,3,10,14},.smooth=true,.is8way=true,.horizontal_flipped=true,.warp_enabled=true,
  .texture={&f.source_subject,&f.native_texture,1,3,32,64},.palette={&f.source_subject,&f.native_palette,2,4,256,16}};
 f.data=&d;f.apply_live=true;f.samplers_live=true;MarvelOriginalEffectSourceOperandOps ops={&f,owns_apply,owns_sampler,sample};size_t passes=0;
 for(size_t i=0;i<9;i++){char k[80];snprintf(k,sizeof k,"Shaders\\%s",names[i]);for(size_t j=0;j<2;j++){
  bool pixel=j!=0;MarvelSourceShaderInvocation x={0};x.input[0].c[0]=42;x.input_mask[0]=15;const MarvelSourceShaderProgram*p=marvel_original_effect_program(&o,k,f.id[i],pixel);
  assert(p&&marvel_original_effect_bind_source_operands(&o,k,f.id[i],&d,&ops,pixel,&x)&&x.samplers==p->sampler_mask&&x.input[0].c[0]==42&&x.input_mask[0]==15);
  const MarvelShaderParameter*m=param(p,"WorldViewProj");if(m){assert(m->count==4);for(int a=0;a<4;a++)for(int b=0;b<4;b++)assert(x.constants[m->index+a].c[b]==d.world_view_projection[4*b+a]);}
  vcheck(p,&x,"DiffuseColor",1,128.f/255,64.f/255,1.f/255);
  vcheck(p,&x,"PaletteID",3.5f/16,0,0,0);vcheck(p,&x,"FlashMode",1,0,0,0);
  vcheck(p,&x,"TextureSize",32,64,0,0);vcheck(p,&x,"GradientY",.25f,0,0,0);vcheck(p,&x,"Smooth",1,0,0,0);
  vcheck(p,&x,"Is8Way",1,0,0,0);vcheck(p,&x,"FlipFactor",-1,1,0,0);vcheck(p,&x,"PixelToUV",1.f/31,1.f/63,0,0);
  vcheck(p,&x,"FrameCenterUV",6.f/31,10.f/63,0,0);vcheck(p,&x,"FrameRectUV",.5f/31,2.5f/63,10.5f/31,16.5f/63);
  vcheck(p,&x,"GameResolution",480,270,0,0);vcheck(p,&x,"DisplayResolution",640,480,0,0);vcheck(p,&x,"GameScale",1.25f,0,0,0);vcheck(p,&x,"WarpEnabled",1,0,0,0);
  MarvelSourceShaderInvocation before=x;f.apply_live=false;assert(!marvel_original_effect_bind_source_operands(&o,k,f.id[i],&d,&ops,pixel,&x)&&!memcmp(&x,&before,sizeof x));f.apply_live=true;
  if(p->sampler_mask){f.samplers_live=false;assert(!marvel_original_effect_bind_source_operands(&o,k,f.id[i],&d,&ops,pixel,&x)&&!memcmp(&x,&before,sizeof x));f.samplers_live=true;}
  passes++;
 }}
 assert(passes==18);puts("Actual original 9 FXB/18 exact CTAB operand maps PASS with explicit host fixture source/texture owner; stale ApplyData and backing reject; no shader execution or native renderer proof.");
 for(size_t i=0;i<9;i++)free((void*)f.raw[i].data);free((void*)f.manifest.data);return 0;
}
