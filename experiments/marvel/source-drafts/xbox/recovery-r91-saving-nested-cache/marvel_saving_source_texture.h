#ifndef MARVEL_SAVING_SOURCE_TEXTURE_H
#define MARVEL_SAVING_SOURCE_TEXTURE_H
#include "marvel_renderer_pixel_circle_source.h"
/* Exact actual named source XNB, not an ANM palette/sheet identity. */
static inline bool marvel_saving_source_texture_decode(MarvelCookedBytes raw,uint8_t*d,size_t cap,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!d||cap!=25790||raw.size!=713||
    !mrpc_sha(raw,"a311660a97e66fbce8421acec22cb5df32f159d24acf9f10618962c8f8062bb4"))return false;
 MarvelCookedBytes x={0};uint8_t work[4096];MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,d,cap,work,sizeof work,&x)!=MARVEL_COOKED_INFLATE_OK||c.at!=713||x.data!=d||x.size!=25789||
   !mrpc_sha(x,"372d7f2fcbc6a528617d7041680831c6395a688df02a97961f90d2acfac2da73"))return false;
 MarvelRendererPixelCursor v={d,x.size,0};MxtSource ms={&v,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
 if(mxt_texture_meta(&ms,true,&m)!=MXT_OK||!m.complete_stream_verified||m.format!=MXT_COLOR_RGBA8||m.width!=126||m.height!=51||
   m.mip_count!=1||m.mip[0].offset!=85||m.mip[0].block_bytes!=126u*51u*4u||
   !mrpc_sha((MarvelCookedBytes){d+85,126u*51u*4u},"96c7caef52a2aa8004d850943a97c4eed31cee00ffc41d19dbad42e7aa883213"))return false;
 *out=x;return true;
}
#endif
