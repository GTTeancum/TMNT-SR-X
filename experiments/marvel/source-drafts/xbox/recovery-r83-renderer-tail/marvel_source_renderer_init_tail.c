#include "marvel_source_renderer_init_tail.h"
#include <limits.h>
#include <math.h>
#include <string.h>
static void identity(float v[16]){memset(v,0,16*sizeof *v);v[0]=v[5]=v[10]=v[15]=1.f;}
static bool live(const MarvelSourceRendererInitTail*s){return s&&s->renderer_ctor&&s->platform&&s->generation&&s->serial;}
static bool same_viewport(const MarvelSourceViewport*a,const MarvelSourceViewport*b){
 return a&&b&&a->x==b->x&&a->y==b->y&&a->width==b->width&&a->height==b->height&&a->min_depth==b->min_depth&&a->max_depth==b->max_depth;
}
bool marvel_source_renderer_init_ctor(MarvelSourceRendererInitTail*s,const void*platform,uint64_t generation,uint64_t*serial){
 if(!s||s->renderer_ctor||!platform||!generation||!serial)return false;
 /* Actual Renderer #15454 ctor field writes before real device. */
 *s=(MarvelSourceRendererInitTail){.platform=platform,.generation=generation,.serial=serial,.renderer_ctor=true};
 identity(s->default_projection);identity(s->current_projection);return true;
}
bool marvel_source_renderer_device_begin(MarvelSourceRendererInitTail*s){
 if(!live(s)||s->device_begin||s->device_identity||*s->serial>UINT64_MAX-3)return false;
 /* FNA #3349 actual new GraphicsDevice object; fixed modified arrays
    initialized before actual native CreateDevice. */
 s->device_identity=++*s->serial;s->modified_array_identity=++*s->serial;s->modified_vertex_array_identity=++*s->serial;
 s->device_begin=true;return true;
}
bool marvel_source_renderer_device_ctor(MarvelSourceRendererInitTail*s,unsigned dw,unsigned dh){
 if(!live(s)||!s->device_begin||s->device_ctor||!s->device_identity||dw==0||dh==0||dw>INT_MAX||dh>INT_MAX||*s->serial>UINT64_MAX-8)return false;
 s->device_width=dw;s->device_height=dh;
 /* Reached GraphicsDevice #3349 actual source SamplerStateCollection,
    ctor reads static LinearWrap triggering #3742 .cctor. Distinct real
    static state backing and retained slot1. No invented other slot refs. */
 s->sampler_collection_identity=++*s->serial;s->sampler_array_identity=++*s->serial;
 static const char*const names[]={"SamplerState.AnisotropicClamp","SamplerState.AnisotropicWrap","SamplerState.LinearClamp","SamplerState.LinearWrap","SamplerState.PointClamp","SamplerState.PointWrap"};
 for(unsigned i=0;i<6;i++){
  int filter=i<2?2:i<4?0:1,addr=(i%2)==0?1:0;
  s->static_sampler[i]=(MarvelSourceSamplerState){.name=names[i],.identity=++*s->serial,.filter=filter,
    .address_u=addr,.address_v=addr,.address_w=addr,.max_anisotropy=4,.max_mip_level=0,.lod_bias=0};
 }
 s->sampler_slot1=&s->static_sampler[3];s->graphics_viewport=(MarvelSourceViewport){0,0,(int)dw,(int)dh,0,1};
 s->device_ctor=true;return true;
}
bool marvel_source_renderer_init_bind(MarvelSourceRendererInitTail*s,const void*r,uint64_t id){
 if(!live(s)||!s->device_ctor||s->bound||!r||!id||id==s->device_identity)return false;
 s->renderer=r;s->renderer_identity=id;s->bound=true;return true;
}
bool marvel_source_renderer_init_backbuffer(MarvelSourceRendererInitTail*s,unsigned dw,unsigned dh,float sw,float sh,bool fullscreen){
 if(!live(s)||!s->bound||s->backbuffer||!fullscreen||dw!=s->device_width||dh!=s->device_height||
   !isfinite(sw)||!isfinite(sh)||sw<=0||sh<=0)return false;
 /* Original #15599 fullscreen GetDisplaySize and source aspect branch. */
 float source_aspect=sw/sh,device_aspect=(float)dw/(float)dh;
 float scale=source_aspect>=device_aspect?(float)dw/sw:(float)dh/sh;
 if(!isfinite(scale)||scale<=0)return false;
 s->game_scale=scale;s->backbuffer=true;return true;
}
bool marvel_source_renderer_default_viewport(unsigned dw,unsigned dh,float sw,float sh,float scale,MarvelSourceViewport*out){
 if(!out||!dw||!dh||dw>INT_MAX||dh>INT_MAX||!isfinite(sw)||!isfinite(sh)||!isfinite(scale)||sw<=0||sh<=0||scale<=0)return false;
 /* Actual #15601 source Vector2 arithmetic, then #12416 floor and
    FNA Viewport(int x,y,width,height) #3940. */
 float w=sw*scale,h=sh*scale;
 float x=floorf((float)dw/2.f-w/2.f),y=floorf((float)dh/2.f-h/2.f);
 if(!isfinite(w)||!isfinite(h)||!isfinite(x)||!isfinite(y)||x<0||y<0||w<=0||h<=0||
   (double)x>INT_MAX||(double)y>INT_MAX||(double)w>INT_MAX||(double)h>INT_MAX)return false;
 MarvelSourceViewport v={(int)x,(int)y,(int)w,(int)h,0,1};
 if(v.width<=0||v.height<=0||(unsigned)v.x>dw||(unsigned)v.y>dh||
    (unsigned)v.width>dw-(unsigned)v.x||(unsigned)v.height>dh-(unsigned)v.y)return false;
 *out=v;return true;
}
bool marvel_source_renderer_viewport_projection(const MarvelSourceViewport*v,float out[16]){
 if(!v||!out||v->width<=0||v->height<=0||v->min_depth!=0.f||v->max_depth!=1.f)return false;
 /* FNA #1836 actual doubles then float stores, #15536 M33 override.
    Preserve source M43 negative zero; origin x/y not matrix operands. */
 double left=0,right=(double)(float)v->width,bottom=(double)(float)v->height,top=0,nearz=0,farz=1;
 float m[16]={0};
 m[0]=(float)(2.0/(right-left));m[5]=(float)(2.0/(top-bottom));m[10]=1.f;
 m[12]=(float)((left+right)/(left-right));m[13]=(float)((top+bottom)/(bottom-top));m[14]=(float)(nearz/(nearz-farz));m[15]=1.f;
 memcpy(out,m,sizeof m);return true;
}
bool marvel_source_renderer_init_viewport(MarvelSourceRendererInitTail*s,float sw,float sh,
 bool(*set)(uint64_t,unsigned,unsigned,int,int,int,int),bool(*read)(uint64_t,int*,int*,int*,int*)){
 if(!live(s)||!s->backbuffer||s->viewport_default||s->viewport_source_store||s->viewport_native_store||!set||!read||
    sw<=0||sh<=0||(double)sw>UINT_MAX||(double)sh>UINT_MAX||sw!=(float)(unsigned)sw||sh!=(float)(unsigned)sh||
    !marvel_source_renderer_default_viewport(s->device_width,s->device_height,sw,sh,s->game_scale,&s->default_viewport))return false;
 s->viewport_default=true;if(!marvel_source_renderer_viewport_projection(&s->default_viewport,s->default_projection))return false;
 memcpy(s->current_projection,s->default_projection,sizeof s->current_projection);
 /* #15602 currentProjection, #3326 source backing store before physical setter. */
 s->graphics_viewport=s->default_viewport;s->viewport_source_store=true;
 MarvelSourceViewport got={0,0,0,0,0,1};const MarvelSourceViewport*v=&s->graphics_viewport;
 if(!set(s->device_identity,(unsigned)sw,(unsigned)sh,v->x,v->y,v->width,v->height)||
    !read(s->device_identity,&got.x,&got.y,&got.width,&got.height)||!same_viewport(&got,v))return false;
 s->viewport_native_store=true;return true;
}
bool marvel_source_renderer_init_sampler1(MarvelSourceRendererInitTail*s){
 if(!live(s)||!s->device_ctor||!s->viewport_native_store||s->sampler1_set||s->modified_samplers[1]||
    s->sampler_slot1!=&s->static_sampler[3]||!s->static_sampler[4].identity||
    s->static_sampler[4].filter!=1||s->static_sampler[4].address_u!=1||s->static_sampler[4].address_v!=1||s->static_sampler[4].address_w!=1)return false;
 /* Exact FNA #3606 only pointer write and dirty flag. Apply later. */
 s->sampler_slot1=&s->static_sampler[4];s->modified_samplers[1]=true;s->sampler1_set=true;return true;
}
bool marvel_source_renderer_init_finalize(MarvelSourceRendererInitTail*s,
 bool(*read)(uint64_t,int*,int*,int*,int*)){
 if(!live(s)||!s->sampler1_set||!s->viewport_native_store||s->final_projection||!read)return false;
 MarvelSourceViewport got={0,0,0,0,0,1};
 /* Actual #15537 final GraphicsDevice.Viewport getter, then projection
    source field writes; callers must prove preceding real AlphaTestEffect. */
 if(!read(s->device_identity,&got.x,&got.y,&got.width,&got.height)||!same_viewport(&got,&s->graphics_viewport)||
    !marvel_source_renderer_viewport_projection(&got,s->default_projection))return false;
 memcpy(s->current_projection,s->default_projection,sizeof s->current_projection);s->final_projection=true;return true;
}
