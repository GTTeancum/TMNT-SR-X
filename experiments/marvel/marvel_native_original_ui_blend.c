#include "marvel_native_original_ui_blend.h"
#include <citro2d.h>
bool marvel_native_original_ui_blend_begin(MarvelNativeUiBlendScope*s,MarvelNativeUiBlendState actual){
 if(!s||s->active)return false;
 C2D_Flush();
 s->previous=actual;s->active=true;
 C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA,GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
 return true;
}
bool marvel_native_original_ui_blend_end(MarvelNativeUiBlendScope*s){
 if(!s||!s->active)return false;
 C2D_Flush();MarvelNativeUiBlendState p=s->previous;
 C3D_AlphaBlend(p.eq_rgb,p.eq_a,p.src_rgb,p.dst_rgb,p.src_a,p.dst_a);s->active=false;return true;
}
uint32_t marvel_native_original_ui_premult_color(uint32_t rgba){
 uint32_t a=rgba>>24;if(a==0)return 0;if(a==255)return rgba;
 uint32_t out=0;for(unsigned i=0;i<4;i++)out|=(((rgba>>(8*i))&255u)*a/255u)<<(8*i);
 return out;
}
