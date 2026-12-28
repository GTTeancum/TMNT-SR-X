#ifndef MARVEL_FMOD_LOGO_SOURCE_FILE_H
#define MARVEL_FMOD_LOGO_SOURCE_FILE_H
#include "marvel_renderer_pixel_circle_source.h"
static inline bool marvel_fmod_logo_source_file_decode(MarvelCookedBytes raw,uint8_t*d,size_t cap,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!d||cap!=975654||raw.size!=16971||
    !mrpc_sha(raw,"1346aa4daa35f61d34f539cf2e7d240851cf88463b8b515d38cb7c1edcb3edc2"))return false;
 MarvelCookedBytes x={0};uint8_t work[4096];MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,d,cap,work,sizeof work,&x)!=MARVEL_COOKED_INFLATE_OK||c.at!=16971||x.data!=d||x.size!=975653||
    !mrpc_sha(x,"c1ec8f804839991bb613e74de843772553d64ff48b229c6a36cc6d35f8bf9c86"))return false;
 MarvelRendererPixelCursor q={d,x.size,0};MxtSource ms={&q,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
 if(mxt_texture_meta(&ms,true,&m)!=MXT_OK||!m.complete_stream_verified||m.format!=MXT_COLOR_RGBA8||m.width!=964||m.height!=253||
    m.mip_count!=1||m.mip[0].offset!=85||m.mip[0].block_bytes!=964u*253u*4u||d[3]!='w'||d[4]!=5||
    !mrpc_sha((MarvelCookedBytes){d+85,964u*253u*4u},"c9e40c0544cc8f257b73081c4f76f93af281746ddf0719a113cfc24ae6b3b61a"))return false;
 *out=x;return true;
}
#endif
