#ifndef MARVEL_PROLOGUE_SWARMER_TEXTURE_SOURCE_H
#define MARVEL_PROLOGUE_SWARMER_TEXTURE_SOURCE_H
#include "marvel_renderer_pixel_circle_source.h"
/* Actual named #16992 plain Texture2D source, separate from ANM sheet.
 * Exact physical source qualification does NOT create FNA cache object
 * or native texture lease. Source route must independently prove the
 * actual original selected manager, manifest and FNA owner. */
static inline bool marvel_prologue_swarmer_texture_decode(MarvelCookedBytes raw,uint8_t*d,size_t cap,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!d||cap!=574650||raw.size!=29163||
    !mrpc_sha(raw,"c4e4671a73be480d9a19ace604787f8fb858252b285529692859643e0ed695b5"))return false;
 MarvelCookedBytes x={0};uint8_t work[4096];MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,d,cap,work,sizeof work,&x)!=MARVEL_COOKED_INFLATE_OK||c.at!=29163||x.data!=d||x.size!=574649||
   !mrpc_sha(x,"e53bd5d57f61ef99b04d19e7a62f66bdf3f4a38f7311261b87a69ecdbea99e05"))return false;
 MarvelRendererPixelCursor v={d,x.size,0};MxtSource ms={&v,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
 if(mxt_texture_meta(&ms,true,&m)!=MXT_OK||!m.complete_stream_verified||m.format!=MXT_COLOR_RGBA8||m.width!=379||m.height!=379||
   m.mip_count!=1||m.mip[0].offset!=85||m.mip[0].block_bytes!=379u*379u*4u||
   !mrpc_sha((MarvelCookedBytes){d+85,379u*379u*4u},"d9d9cdfa844f6fc25913a9f0f2adc18114f83adb907186433d9ffbd6190f6cdb"))return false;
 *out=x;return true;
}
#endif
