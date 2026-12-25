#include "marvel_original_effect_program.h"
#include "marvel_source_sha256.h"
#include <windows.h>
#include <hal/video.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>
static bool sample(void*u,unsigned n,float x,float y,MarvelShaderVec*out){(void)u;(void)x;(void)y;if(n>1)return false;*out=(MarvelShaderVec){{.25f,.5f,.75f,1.f}};return true;}
static bool go(const MarvelSourceShaderProgram*p,MarvelSourceShaderResult*out){
 MarvelSourceShaderInvocation x={.sample=sample};
 for(unsigned i=0;i<MARVEL_SOURCE_SHADER_INPUT;i++)if(p->input_mask[i]){x.input_mask[i]=15; x.input[i]=(MarvelShaderVec){{.5f,.5f,.5f,1.f}};if(p->input_semantic[i]==10)x.input[i]=(MarvelShaderVec){{1,1,1,1}};}
 for(size_t i=0;i<p->parameter_count;i++){const MarvelShaderParameter*a=p->parameters+i;
  if(a->register_set==3){if(!marvel_source_shader_bind_sampler(p,&x,a->name))return false;continue;}
  MarvelShaderVec v[4]={{{.5f,.5f,.5f,1}},{{0,1,0,0}},{{0,0,1,0}},{{0,0,0,1}}};
  if(!strcmp(a->name,"WorldViewProj"))v[0]=(MarvelShaderVec){{1,0,0,0}};
  else if(!strcmp(a->name,"DiffuseColor"))v[0]=(MarvelShaderVec){{1,1,1,1}};
  else if(!strcmp(a->name,"TextureSize")||!strcmp(a->name,"GameResolution"))v[0]=(MarvelShaderVec){{480,270,0,0}};
  else if(!strcmp(a->name,"DisplayResolution"))v[0]=(MarvelShaderVec){{640,360,0,0}};
  else if(!strcmp(a->name,"GameScale"))v[0]=(MarvelShaderVec){{640.f/480.f,640.f/480.f,0,0}};
  else if(!strcmp(a->name,"WarpEnabled"))v[0]=(MarvelShaderVec){{0,0,0,0}};
  else if(!strcmp(a->name,"FrameRectUV"))v[0]=(MarvelShaderVec){{0,0,1,1}};
  else if(!strcmp(a->name,"PixelToUV"))v[0]=(MarvelShaderVec){{1.f/480,1.f/270,0,0}};
  if(!marvel_source_shader_bind_constant(p,&x,a->name,v,a->count))return false;
 }
 MarvelSourceShaderResult r={0}; if(!marvel_source_shader_execute(p,&x,&r))return false;
 *out=r;return true;
}

/* Actual original FXB, source CPU shader interpreter operand fixture only.
 * No source Renderer.Init/global owner, native GPU frame, title or input. */
volatile uint32_t marvel_smoke_record[128];
static const char*const keys[]={"Shaders\\IndexedEffect","Shaders\\SimpleShaderEffect","Shaders\\GradientFontEffect",
 "Shaders\\InnerOutlineFontEffect","Shaders\\InnerGlowFontEffect","Shaders\\TintedFlashEffect",
 "Shaders\\IndexedTintedFlashEffect","Shaders\\OutlineEffect","Shaders\\CRTFilterEffect"};
static uint32_t read_u32(const uint8_t*p){return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static bool digest(const uint8_t*b,size_t n,const char*s){
 uint8_t h[32];marvel_source_sha256(b,n,h);
 for(unsigned i=0;i<32;i++){unsigned q=0;for(unsigned j=0;j<2;j++){char c=s[2*i+j];q=q*16+(c>='a'?(unsigned)(c-'a'+10):(unsigned)(c-'0'));}if(q!=h[i])return false;}return true;
}
static bool actual_file(const char*path,size_t limit,MarvelCookedBytes*out){
 HANDLE f=CreateFileA(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);if(f==INVALID_HANDLE_VALUE)return false;
 DWORD high=0,n=GetFileSize(f,&high),got=0,extra=0;uint8_t x,*data=NULL;
 bool ok=!high&&n!=INVALID_FILE_SIZE&&n>0&&n<=limit;
 if(ok){data=malloc(n);ok=data&&ReadFile(f,data,n,&got,NULL)&&got==n&&ReadFile(f,&x,1,&extra,NULL)&&!extra;}
 if(!CloseHandle(f))ok=false;if(!ok){free(data);return false;}*out=(MarvelCookedBytes){data,n};return true;
}
int main(void){
 volatile uint32_t*w=marvel_smoke_record;w[0]=0x4d415256;w[1]=0x424f4f54;w[2]=1;w[3]=0x45465831;
 XVideoSetMode(640,480,32,REFRESH_DEFAULT);
 MarvelCookedBytes manifest={0};if(!actual_file("D:\\MarvelNative\\manifest\\OriginalEffects.msfx",65536,&manifest))goto failed;
 const uint8_t*m=manifest.data;size_t n=manifest.size;
 if(n<12||memcmp(m,"MSFX",4)||read_u32(m+4)!=1||read_u32(m+8)!=9||!digest(m,n,"d1d758d2079b81fc29cbf6a47e16ea838d9a661a6f0a3b08603907e7fb304b6e"))goto failed;
 w[10]=1;size_t at=12;
 for(unsigned i=0;i<9;i++){
  w[2]=10+i;if(n-at<4)goto failed;size_t k=read_u32(m+at);at+=4;
  if(k!=strlen(keys[i])||k>n-at||memcmp(m+at,keys[i],k))goto failed;at+=k;
  if(n-at<36)goto failed;size_t z=read_u32(m+at);at+=4;const uint8_t*expected=m+at;at+=32;
  if(z<128||z>128u*1024u||z%4)goto failed;
  char path[160];snprintf(path,sizeof path,"D:\\Marvel\\%s.fxb",keys[i]);
  MarvelCookedBytes raw={0};if(!actual_file(path,128u*1024u,&raw)||raw.size!=z)goto failed;
  uint8_t*b=(uint8_t*)raw.data,h[32];marvel_source_sha256(b,z,h);if(memcmp(h,expected,32))goto failed;
  w[9]+=z;MarvelOriginalEffectProgram p={0};if(!marvel_original_effect_decode(&p,raw))goto failed;w[4]++;
  unsigned base=16+i*10;w[base]=p.vertex.instructions;w[base+1]=p.pixel.instructions;
  MarvelSourceShaderResult a={0},c={0};if(!go(&p.vertex,&a))goto failed;w[5]++;
  if(!go(&p.pixel,&c))goto failed;w[6]++;w[base+2]=a.mask[0];w[base+3]=c.mask[0];w[base+4]=c.discarded;
  if(a.mask[0]!=15||a.output[0].c[0]!=.5f||a.output[0].c[1]!=.5f||a.output[0].c[2]!=.5f||a.output[0].c[3]!=1.f)goto failed;
  if(i<2&&(c.discarded||c.mask[0]!=15||c.output[0].c[0]!=.25f||c.output[0].c[1]!=.5f||c.output[0].c[2]!=.75f||c.output[0].c[3]!=1.f))goto failed;
  if(i==7?!c.discarded:(c.discarded||c.mask[0]!=15))goto failed;
  for(unsigned j=0;j<4;j++){uint32_t v;memcpy(&v,&c.output[0].c[j],4);w[base+5+j]=v;}
  MarvelOriginalEffectProgram rejected={0};uint8_t save=b[0];b[0]^=1;if(marvel_original_effect_decode(&rejected,raw))goto failed;b[0]=save;
  w[7]++;free(b);
 }
 if(at!=n)goto failed;
 {uint32_t rgba[4]={0xff0000ffu,0xff00ff00u,0xffff0000u,0x00000000u};MarvelSourceShaderSurface t={rgba,2,2,2};MarvelShaderVec c;
  if(!marvel_source_shader_point_clamp(&t,-.5f,.1f,&c)||c.c[0]!=1||c.c[1]!=0||c.c[2]!=0||c.c[3]!=1)goto failed;w[8]++;
  if(!marvel_source_shader_point_clamp(&t,1,.1f,&c)||c.c[0]!=0||c.c[1]!=1||c.c[2]!=0||c.c[3]!=1)goto failed;w[8]++;
  if(!marvel_source_shader_point_clamp(&t,.1f,1,&c)||c.c[0]!=0||c.c[1]!=0||c.c[2]!=1||c.c[3]!=1)goto failed;w[8]++;
 }
 free((void*)manifest.data);w[2]=20;w[1]=0x4c4f4144;while(1)Sleep(1000);
failed:w[1]=0x4641494c;while(1)Sleep(1000);
}
