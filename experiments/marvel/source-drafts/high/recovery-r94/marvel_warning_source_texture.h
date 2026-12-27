#ifndef MARVEL_WARNING_SOURCE_TEXTURE_H
#define MARVEL_WARNING_SOURCE_TEXTURE_H
#include "marvel_renderer_pixel_circle_source.h"
/* Actual original Popup Warning TexturePath #15273, plain Texture2D.
 * Exact original source raw/decoded and source logical RGBA8 mip, not
 * the native padded MMTX physical backing. */
static inline bool marvel_warning_source_texture_decode(MarvelCookedBytes raw,uint8_t*d,size_t cap,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!d||cap!=2390||raw.size!=111||
    !mrpc_sha(raw,"0f550194852608fad9686eb8898ccfd7e9e35693f7188e06723a190d7d992ec5"))return false;
 MarvelCookedBytes x={0};uint8_t work[4096];MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,d,cap,work,sizeof work,&x)!=MARVEL_COOKED_INFLATE_OK||c.at!=111||x.data!=d||x.size!=2389||
   !mrpc_sha(x,"e97e5b3fe96003d779921a5ec4c1fa651bdc27a946d2059f6ab777bae19b3f54"))return false;
 MarvelRendererPixelCursor v={d,x.size,0};MxtSource ms={&v,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
 if(mxt_texture_meta(&ms,true,&m)!=MXT_OK||!m.complete_stream_verified||m.format!=MXT_COLOR_RGBA8||m.width!=24||m.height!=24||
   m.mip_count!=1||m.mip[0].offset!=85||m.mip[0].block_bytes!=24u*24u*4u||
   !mrpc_sha((MarvelCookedBytes){d+85,24u*24u*4u},"fdf80be3706e7fc638875ae4bfc8a6349a6b1446f40993366dde4851e40908ec"))return false;
 *out=x;return true;
}
#endif
