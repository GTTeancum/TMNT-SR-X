#ifndef MARVEL_TRIBUTE_PLAIN_TEXTURE_SOURCE_H
#define MARVEL_TRIBUTE_PLAIN_TEXTURE_SOURCE_H
#include "marvel_renderer_pixel_circle_source.h"
/* First authored TributeTexture plain XNB, independent actual source
   logical object, never derived Animator atlas/sheet. Strict source
   byte/EOF/pixel proof alone does not create native texture. */
static inline bool marvel_tribute_plain_texture_decode(MarvelCookedBytes raw,uint8_t*d,size_t cap,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!d||cap!=524858||raw.size!=5266||
    !mrpc_sha(raw,"b95acb4b24b433a80053d9d9b2706dfd2f3e9b30c810c424d39b644daea46013"))return false;
 MarvelCookedBytes x={0};uint8_t work[4096];MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,d,cap,work,sizeof work,&x)!=MARVEL_COOKED_INFLATE_OK||c.at!=5266||x.data!=d||x.size!=524857||
    !mrpc_sha(x,"35c87d8fff118c84220ee79a6434958af61c9922bbe4a316b0e22e0a20244bbf"))return false;
 MarvelRendererPixelCursor q={d,x.size,0};MxtSource ms={&q,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
 if(mxt_texture_meta(&ms,true,&m)!=MXT_OK||!m.complete_stream_verified||m.format!=MXT_COLOR_RGBA8||m.width!=387||m.height!=339||
    m.mip_count!=1||m.mip[0].offset!=85||m.mip[0].block_bytes!=387u*339u*4u||d[3]!='w'||d[4]!=5||
    !mrpc_sha((MarvelCookedBytes){d+85,387u*339u*4u},"aaf4860ff745a2b21b399cbd5398786f9dfbaa329d841b7f5837a3fe736861e7"))return false;
 *out=x;return true;
}
#endif
