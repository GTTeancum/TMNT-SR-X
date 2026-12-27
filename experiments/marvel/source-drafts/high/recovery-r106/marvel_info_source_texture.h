#ifndef MARVEL_INFO_SOURCE_TEXTURE_H
#define MARVEL_INFO_SOURCE_TEXTURE_H
#include "marvel_renderer_pixel_circle_source.h"
/* Actual original Popup Info TexturePath #15273, plain Texture2D.
 * Exact original source raw/decoded and source logical RGBA8 mip, not
 * the native padded MMTX physical backing. */
static inline bool marvel_info_source_texture_decode(MarvelCookedBytes raw,uint8_t*d,size_t cap,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!d||cap!=2390||raw.size!=146||
    !mrpc_sha(raw,"355fdccd27db3f1fc33c9847fd8e01edf4c1d4bf09b750347426fbf0483f611f"))return false;
 MarvelCookedBytes x={0};uint8_t work[4096];MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,d,cap,work,sizeof work,&x)!=MARVEL_COOKED_INFLATE_OK||c.at!=146||x.data!=d||x.size!=2389||
   !mrpc_sha(x,"8d3698e433eb9257d63157f8aa7c4d690d60447755e18da3b44e3171e12b4b84"))return false;
 MarvelRendererPixelCursor v={d,x.size,0};MxtSource ms={&v,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
 if(mxt_texture_meta(&ms,true,&m)!=MXT_OK||!m.complete_stream_verified||m.format!=MXT_COLOR_RGBA8||m.width!=24||m.height!=24||
   m.mip_count!=1||m.mip[0].offset!=85||m.mip[0].block_bytes!=24u*24u*4u||
   !mrpc_sha((MarvelCookedBytes){d+85,24u*24u*4u},"3885d13ed9921049dce625a00c505b725597439b3df22c7bc01391b7060fdd24"))return false;
 *out=x;return true;
}
#endif
