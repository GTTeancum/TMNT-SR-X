#ifndef MARVEL_BUTTON_TEXTURE_SOURCE_VERIFY_H
#define MARVEL_BUTTON_TEXTURE_SOURCE_VERIFY_H
#include "marvel_renderer_pixel_circle_source.h"
/* Current exact original ButtonRender #16038 source set consists of
   small single-level Color Texture2D XNB. Native MCBT digest and actual
   source key remain independently mandatory; metadata cannot authorize a key. */
static inline bool marvel_button_texture_source_verify(MarvelCookedBytes raw,unsigned w,unsigned h){
 if(!raw.data||!raw.size||!w||!h||w>64||h>64||w*h*4u+85u>4096)return false;
 uint8_t decoded[4096],staging[4096];MarvelCookedBytes b={0};MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,decoded,sizeof decoded,staging,sizeof staging,&b)!=MARVEL_COOKED_INFLATE_OK||c.at!=raw.size||
  b.data!=decoded||b.size!=85u+w*h*4u)return false;
 MarvelRendererPixelCursor d={b.data,b.size,0};MxtSource s={&d,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
 return mxt_texture_meta(&s,true,&m)==MXT_OK&&m.complete_stream_verified&&m.format==MXT_COLOR_RGBA8&&m.width==w&&m.height==h&&
  m.mip_count==1&&m.mip[0].offset==85&&m.mip[0].block_bytes==w*h*4u;
}
#endif
