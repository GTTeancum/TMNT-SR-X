#ifndef MARVEL_TRIBUTE_ANIMATOR_FILE_SOURCE_H
#define MARVEL_TRIBUTE_ANIMATOR_FILE_SOURCE_H
#include "marvel_renderer_pixel_circle_source.h"
/* Exact original first Tribute source file only. Strict original raw
   DEFLATE EOF and decoded SHA. No parsed native animation or texture. */
static inline bool marvel_tribute_animator_file_decode(MarvelCookedBytes raw,uint8_t*d,size_t cap,MarvelCookedBytes*out){
 if(!out||out->data||out->size||!d||cap!=1062||raw.size!=274||
    !mrpc_sha(raw,"1ae0bf7a1edbd837d8eff26c63f372f82329a0b96b3b59e46d3ebc855a663f46"))return false;
 MarvelCookedBytes x={0};uint8_t work[4096];MarvelRendererPixelCursor c={raw.data,raw.size,0};
 if(marvel_cooked_inflate(mrpc_pull,&c,d,cap,work,sizeof work,&x)!=MARVEL_COOKED_INFLATE_OK||c.at!=274||x.data!=d||x.size!=1061||
    !mrpc_sha(x,"1eb766c68f1082200af7c4a989bcfaca50953d57f603684597d548fd128c1d81"))return false;
 *out=x;return true;
}
#endif
