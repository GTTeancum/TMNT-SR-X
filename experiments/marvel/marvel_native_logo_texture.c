#include "marvel_native_logo_texture.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <citro2d.h>
#include <math.h>
#include <string.h>
#include <stdlib.h>
static bool bytes(MarvelCookedReader*r,void*out,size_t n){MarvelCookedBytes b;if(!marvel_cooked_read_bytes(r,n,&b))return false;memcpy(out,b.data,n);return true;}
static bool number(MarvelCookedReader*r,size_t*out){uint8_t b[4];if(!bytes(r,b,4))return false;*out=(uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;return true;}
static bool key(MarvelCookedReader*r,const char*expected){size_t n;MarvelCookedBytes b;return number(r,&n)&&n==strlen(expected)&&marvel_cooked_read_bytes(r,n,&b)&&!memcmp(b.data,expected,n);}
static bool hash(MarvelCookedBytes b,const uint8_t want[32]){uint8_t h[32];if(!b.data||!b.size)return false;marvel_source_sha256(b.data,b.size,h);return !memcmp(h,want,32);}
static bool pow2(size_t n){return n>=8&&n<=1024&&!(n&(n-1));}
bool marvel_native_logo_texture_prepare(MarvelNativeLogoTextureOwner*o,MarvelCookedBytes manifest,uint64_t generation){
 if(!o||o->prepared||o->live||!generation)return false;
 MarvelNativeLogoTextureOwner q={.generation=generation};MarvelCookedReader r={.bytes=manifest};uint8_t magic[4];size_t v,n;
 if(!bytes(&r,magic,4)||memcmp(magic,"MLTX",4)||!number(&r,&v)||v!=1||!number(&r,&n)||n!=1||
    !key(&r,MARVEL_ORIGINAL_FMOD_LOGO_KEY)||!bytes(&r,q.source_sha,32)||!key(&r,MARVEL_NATIVE_FMOD_LOGO_KEY)||!bytes(&r,q.native_sha,32)||
    !number(&r,&q.width)||!q.width||!number(&r,&q.height)||!q.height||!number(&r,&q.native_width)||!pow2(q.native_width)||
    !number(&r,&q.native_height)||!pow2(q.native_height)||q.width>q.native_width||q.height>q.native_height||
    !number(&r,&q.format)||q.format!=GPU_RGBA8||!number(&r,&q.decoded_bytes)||q.decoded_bytes!=q.native_width*q.native_height*4u||
    !number(&r,&q.file_bytes)||!q.file_bytes||r.at!=manifest.size)return false;
 q.prepared=true;*o=q;return true;
}
bool marvel_native_logo_texture_live(const MarvelNativeLogoTextureOwner*o){
 return o&&o->prepared&&o->live&&o->resource&&o->lease&&o->generation&&o->source&&o->source->owns&&o->original.data&&o->original.size&&
    o->source->owns(o->source->ctx,MARVEL_ORIGINAL_FMOD_LOGO_KEY,o->original,o->generation)&&o->texture.data&&
    o->texture.width==o->native_width&&o->texture.height==o->native_height&&(size_t)o->texture.fmt==o->format&&o->texture.size==o->decoded_bytes;
}
bool marvel_native_logo_texture_load(MarvelNativeLogoTextureOwner*o,const MarvelControllerOriginalContent*source,uint64_t*serial){
 if(!o||!o->prepared||o->live||!source||!source->read||!source->owns||!serial||*serial>UINT64_MAX-2)return false;
 uint64_t generation;MarvelCookedBytes raw;
 if(!source->read(source->ctx,MARVEL_ORIGINAL_FMOD_LOGO_KEY,&raw,&generation)||generation!=o->generation||
    !source->owns(source->ctx,MARVEL_ORIGINAL_FMOD_LOGO_KEY,raw,generation)||!hash(raw,o->source_sha))return false;
 size_t n=0;void*b=dataReadFile(MARVEL_NATIVE_FMOD_LOGO_KEY,&n);bool ok=b&&n==o->file_bytes&&hash((MarvelCookedBytes){b,n},o->native_sha);free(b);
 if(!ok||!dataLoadTexture(MARVEL_NATIVE_FMOD_LOGO_KEY,&o->texture))return false;
 dataDecodeFinish();
 if(!o->texture.data||o->texture.width!=o->native_width||o->texture.height!=o->native_height||
    (size_t)o->texture.fmt!=o->format||o->texture.size!=o->decoded_bytes){
  if(o->texture.data)C3D_TexDelete(&o->texture);memset(&o->texture,0,sizeof o->texture);return false;
 }
 o->source=source;o->original=raw;o->resource=++*serial;o->lease=++*serial;o->live=true;
 if(!marvel_native_logo_texture_live(o)){C3D_TexDelete(&o->texture);memset(&o->texture,0,sizeof o->texture);o->source=NULL;o->original=(MarvelCookedBytes){0};o->resource=o->lease=0;o->live=false;return false;}
 return true;
}
bool marvel_native_logo_texture_draw(const MarvelNativeLogoTextureOwner*o,MarvelNativeMenuRect d,float z,uint32_t color){
 if(!marvel_native_logo_texture_live(o)||!isfinite(d.x)||!isfinite(d.y)||!isfinite(d.w)||!isfinite(d.h)||d.w<0||d.h<0||!isfinite(z))return false;
 if(!d.w||!d.h)return true;
 Tex3DS_SubTexture sub={.width=(uint16_t)o->width,.height=(uint16_t)o->height,.left=0,.right=(float)o->width/o->native_width,
    .top=1,.bottom=1.0f-(float)o->height/o->native_height};
 C2D_Image image={(C3D_Tex*)&o->texture,&sub};C2D_ImageTint tint;C2D_PlainImageTint(&tint,color,1.f);
 C2D_SetTintMode(C2D_TintMult);bool ok=C2D_DrawImageAt(image,d.x,d.y,z,&tint,d.w/o->width,d.h/o->height);C2D_SetTintMode(C2D_TintSolid);return ok;
}
bool marvel_native_logo_texture_release_unloaded(MarvelNativeLogoTextureOwner*o){
 if(!o||o->live||o->texture.data)return false;memset(o,0,sizeof *o);return true;
}
bool marvel_native_logo_texture_retire(MarvelNativeLogoTextureOwner*o,void*ctx,uint64_t frame,bool(*owns_retired)(void*,const MarvelNativeLogoTextureOwner*,uint64_t)){
 if(!o||!o->prepared||!o->live||!o->texture.data||!frame||!owns_retired||!owns_retired(ctx,o,frame))return false;
 C3D_TexDelete(&o->texture);memset(o,0,sizeof *o);return true;
}
