#ifndef MARVEL_RENDERER_PIXEL_CIRCLE_SOURCE_H
#define MARVEL_RENDERER_PIXEL_CIRCLE_SOURCE_H
#include "cooked_deflate.h"
#include "opening_texture_xnb_meta.h"
#include "marvel_source_sha256.h"
/* Exact authorized original Renderer.CreatePixelTexture #15562 inputs.
   Physical native MBTX lease verification remains separate. */
typedef struct MarvelRendererPixelSource {
 const char *key,*basename,*binary_path,*json_path,*raw_sha,*decoded_sha;
 size_t raw_bytes,decoded_bytes;
 unsigned width,height,native_axis;
} MarvelRendererPixelSource;
static inline const MarvelRendererPixelSource*marvel_renderer_pixel_source(unsigned i){
 static const MarvelRendererPixelSource rows[]={
 {"global/pixel","pixel","D:/Content/Global/pixel.zpbn","D:/Content/Global/pixel.zjson",
  "9b020f5bfe79ac47d382fdbf2ea900b4c6022450cae3784e5b84fe8dd889342a","f8392d3f80870b27352dcbfb4abec90f0323693e9d079370b4224613999be173",72,89,1,1,8},
 {"global/circle","Circle","D:/Content/Global/Circle.zpbn","D:/Content/Global/Circle.zjson",
  "34b5e48044d53df2dd8960a96eaefe73dd91a645fb13f28e7b892805d4cf6aae","fcea66f67d85a9c18b33895aa367d39f5b2a030f56d08a681dcc06a566f42ef2",138,2585,25,25,32}};
 return i<2?rows+i:NULL;
}
typedef struct {const uint8_t*data;size_t size,at;} MarvelRendererPixelCursor;
static inline bool mrpc_pull(void*u,void*buf,size_t cap,size_t*n){MarvelRendererPixelCursor*c=u;size_t z=c->size-c->at;if(z>cap)z=cap;memcpy(buf,c->data+c->at,z);c->at+=z;*n=z;return true;}
static inline bool mrpc_read(void*u,uint8_t*b,unsigned n){MarvelRendererPixelCursor*c=u;if(n>c->size-c->at)return false;memcpy(b,c->data+c->at,n);c->at+=n;return true;}
static inline bool mrpc_skip(void*u,uint32_t n){MarvelRendererPixelCursor*c=u;if(n>c->size-c->at)return false;c->at+=n;return true;}
static inline bool mrpc_eof(void*u,uint32_t n){MarvelRendererPixelCursor*c=u;return c->at==c->size&&c->size==n;}
static inline bool mrpc_sha(MarvelCookedBytes b,const char*want){uint8_t h[32];static const char hex[]="0123456789abcdef";if(!b.data||!b.size||!want)return false;marvel_source_sha256(b.data,b.size,h);for(unsigned i=0;i<32;i++)if(want[2*i]!=hex[h[i]>>4]||want[2*i+1]!=hex[h[i]&15])return false;return true;}
static inline bool marvel_renderer_pixel_source_verify(unsigned i,MarvelCookedBytes raw){
 const MarvelRendererPixelSource*p=marvel_renderer_pixel_source(i);
 if(!p||raw.size!=p->raw_bytes||!mrpc_sha(raw,p->raw_sha))return false;
 uint8_t decoded[2585],staging[256];MarvelCookedBytes b={0};MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,decoded,sizeof decoded,staging,sizeof staging,&b)!=MARVEL_COOKED_INFLATE_OK||
  b.data!=decoded||b.size!=p->decoded_bytes||c.at!=raw.size||!mrpc_sha(b,p->decoded_sha))return false;
 MarvelRendererPixelCursor d={b.data,b.size,0};MxtSource s={&d,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
 return mxt_texture_meta(&s,true,&m)==MXT_OK&&m.complete_stream_verified&&m.format==MXT_COLOR_RGBA8&&m.width==p->width&&m.height==p->height&&
  m.mip_count==1&&m.mip[0].offset==85&&m.mip[0].block_bytes==p->width*p->height*4&&
  (i||((decoded[85]&decoded[86]&decoded[87]&decoded[88])==255));
}
#endif
