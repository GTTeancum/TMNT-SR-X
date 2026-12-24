#include "marvel_original_effect_program.h"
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
 *out=r;printf(" result mask=%u, discard=%d, out=%f,%f,%f,%f",r.mask[0],r.discarded,r.output[0].c[0],r.output[0].c[1],r.output[0].c[2],r.output[0].c[3]);return true;
}
int main(int argc,char**argv){
 assert(argc==10);for(int i=1;i<argc;i++){FILE*f=fopen(argv[i],"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));size_t n=(size_t)z;unsigned char*b=malloc(n);assert(b&&fread(b,1,n,f)==n);fclose(f);MarvelOriginalEffectProgram p={0};
 int ok=marvel_original_effect_decode(&p,(MarvelCookedBytes){b,n});printf("%s %d vs=%zu ps=%zu",argv[i],ok,p.vertex.instructions,p.pixel.instructions);if(!ok)return 1;
 MarvelSourceShaderResult a={0},c={0};bool vx=go(&p.vertex,&a),px=go(&p.pixel,&c);
 printf(" exec %d/%d\n",vx,px);assert(vx&&px&&a.mask[0]==15);
 assert(a.output[0].c[0]==.5f&&a.output[0].c[1]==.5f&&a.output[0].c[2]==.5f&&a.output[0].c[3]==1.f);
 if(i==1||i==2)assert(!c.discarded&&c.mask[0]==15&&c.output[0].c[0]==.25f&&c.output[0].c[1]==.5f&&c.output[0].c[2]==.75f&&c.output[0].c[3]==1.f);
 if(i==8)assert(c.discarded);else assert(!c.discarded&&c.mask[0]==15);
 MarvelOriginalEffectProgram rejected={0};uint8_t save=b[0];b[0]^=1;assert(!marvel_original_effect_decode(&rejected,(MarvelCookedBytes){b,n}));b[0]=save;
 free(b);}
 uint32_t rgba[4]={0xff0000ffu,0xff00ff00u,0xffff0000u,0x00000000u};
 MarvelSourceShaderSurface texture={rgba,2,2,2};MarvelShaderVec c;
 assert(marvel_source_shader_point_clamp(&texture,-.5f,.1f,&c)&&c.c[0]==1&&c.c[1]==0&&c.c[2]==0&&c.c[3]==1);
 assert(marvel_source_shader_point_clamp(&texture,1,.1f,&c)&&c.c[0]==0&&c.c[1]==1&&c.c[2]==0&&c.c[3]==1);
 assert(marvel_source_shader_point_clamp(&texture,.1f,1,&c)&&c.c[0]==0&&c.c[1]==0&&c.c[2]==1&&c.c[3]==1);
 puts("18 actual original SM3 programs executed on bounded synthetic operand fixture; no source framebuffer or normal boot claimed.");return 0;
}
