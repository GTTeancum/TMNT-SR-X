#ifndef MARVEL_DOTEMU_SOURCE_FILES_H
#define MARVEL_DOTEMU_SOURCE_FILES_H
#include "marvel_renderer_pixel_circle_source.h"
static inline bool marvel_dotemu_animator_file_decode(MarvelCookedBytes raw,uint8_t*d,size_t cap,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!d||cap!=5674||raw.size!=351||
    !mrpc_sha(raw,"ea8448f632bba2c72db40fa64de3101e159f90784c767efc14554018eac24528"))return false;
 MarvelCookedBytes x={0};uint8_t work[4096];MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,d,cap,work,sizeof work,&x)!=MARVEL_COOKED_INFLATE_OK||c.at!=351||x.data!=d||x.size!=5673||
    !mrpc_sha(x,"92e611a25ed18401807b3da47a961ddccd47421f198b9a1fec811092126784b3"))return false;
 *out=x;return true;
}
static inline bool marvel_dotemu_plain_texture_decode(MarvelCookedBytes raw,uint8_t*d,size_t cap,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!d||cap!=10773086||raw.size!=97340||
    !mrpc_sha(raw,"728bc4d4591e99641ae818268a50b702178fc696ca619f55d08c0a9046dfe4ee"))return false;
 MarvelCookedBytes x={0};uint8_t work[4096];MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,d,cap,work,sizeof work,&x)!=MARVEL_COOKED_INFLATE_OK||c.at!=97340||x.data!=d||x.size!=10773085||
    !mrpc_sha(x,"9b89eec6b25c792e88de5b60c88df984a630c22bde9e8896f7a363f1e2cd258e"))return false;
 MarvelRendererPixelCursor q={d,x.size,0};MxtSource ms={&q,mrpc_read,mrpc_skip,mrpc_eof};MxtMeta m={0};
 if(mxt_texture_meta(&ms,true,&m)!=MXT_OK||!m.complete_stream_verified||m.format!=MXT_COLOR_RGBA8||m.width!=1710||m.height!=1575||
    m.mip_count!=1||m.mip[0].offset!=85||m.mip[0].block_bytes!=1710u*1575u*4u||d[3]!='w'||d[4]!=5||
    !mrpc_sha((MarvelCookedBytes){d+85,1710u*1575u*4u},"8cb31a9410f0f67272c74b4d7fe5cb7f0e459e0a9804388862e9a4967b0e6e15"))return false;
 *out=x;return true;
}
#endif
