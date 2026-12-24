#include "marvel_native_boot_texture_owner.h"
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

static const char*const source_keys[]={"Global\\pixel","Global\\Circle","HUD\\ArrowLeft","HUD\\ArrowRight","Global\\transparentpixel"};
static const char*const native_keys[]={"ui/Global/pixel.t3x","ui/Global/Circle.t3x","ui/HUD/ArrowLeft.t3x","ui/HUD/ArrowRight.t3x","ui/Global/transparentpixel.t3x"};
static bool valid(MarvelBootTextureId id){return (unsigned)id<MARVEL_BOOT_TEXTURE_COUNT;}
const char *marvel_native_boot_texture_source_key(MarvelBootTextureId id){return valid(id)?source_keys[id]:NULL;}
const char *marvel_native_boot_texture_native_key(MarvelBootTextureId id){return valid(id)?native_keys[id]:NULL;}
bool marvel_native_boot_texture_prepare(MarvelNativeBootTextureOwner*o,MarvelCookedBytes manifest,const uint8_t approved_sha[32]){
 if(!o||o->prepared||!approved_sha||!hash(manifest,approved_sha))return false;
 MarvelNativeBootTextureOwner q={0};MarvelCookedReader r={.bytes=manifest};uint8_t magic[4];size_t v,n;
 if(!bytes(&r,magic,4)||memcmp(magic,"MBTX",4)||!number(&r,&v)||!number(&r,&n)||!((v==1&&n==4)||(v==2&&n==MARVEL_BOOT_TEXTURE_COUNT)))return false;
 for(unsigned i=0;i<n;i++){
  MarvelNativeBootTexture*t=q.entries+i;
  if(!key(&r,source_keys[i])||!bytes(&r,t->source_sha,32)||!key(&r,native_keys[i])||!bytes(&r,t->native_sha,32)||
   !number(&r,&t->width)||!t->width||!number(&r,&t->height)||!t->height||!number(&r,&t->native_width)||!pow2(t->native_width)||
   !number(&r,&t->native_height)||!pow2(t->native_height)||t->width>t->native_width||t->height>t->native_height||
   !number(&r,&t->format)||t->format!=GPU_RGBA8||!number(&r,&t->decoded_bytes)||t->decoded_bytes!=t->native_width*t->native_height*4u||
   !number(&r,&t->file_bytes)||!t->file_bytes)return false;
 }
 if(r.at!=manifest.size)return false;q.count=n;q.prepared=true;*o=q;return true;
}
bool marvel_native_boot_texture_live(const MarvelNativeBootTextureOwner*o,MarvelBootTextureId id){
 if(!o||!o->prepared||!valid(id)||(size_t)id>=o->count)return false;
 const MarvelNativeBootTexture*t=o->entries+id;
 return t->live&&t->resource&&t->lease&&t->generation&&t->source&&t->source->owns&&t->original.data&&t->original.size&&
 t->source->owns(t->source->ctx,source_keys[id],t->original,t->generation)&&t->texture.data&&t->texture.width==t->native_width&&
 t->texture.height==t->native_height&&(size_t)t->texture.fmt==t->format&&t->texture.size==t->decoded_bytes;
}
bool marvel_native_boot_texture_load(MarvelNativeBootTextureOwner*o,MarvelBootTextureId id,const MarvelControllerOriginalContent*source,uint64_t*serial){
 if(!o||!o->prepared||!valid(id)||(size_t)id>=o->count||!source||!source->read||!source->owns||!serial||*serial>UINT64_MAX-2)return false;
 MarvelNativeBootTexture*t=o->entries+id;uint64_t generation=0;MarvelCookedBytes raw={0};
 if(!source->read(source->ctx,source_keys[id],&raw,&generation)||!generation||!source->owns(source->ctx,source_keys[id],raw,generation))return false;
 if(t->live)return t->source==source&&t->generation==generation&&t->original.data==raw.data&&t->original.size==raw.size&&marvel_native_boot_texture_live(o,id);
 if(!hash(raw,t->source_sha))return false;
 size_t n=0;void*b=dataReadFile(native_keys[id],&n);bool ok=b&&n==t->file_bytes&&hash((MarvelCookedBytes){b,n},t->native_sha);free(b);
 if(!ok||!dataLoadTexture(native_keys[id],&t->texture))return false;dataDecodeFinish();
 if(!t->texture.data||t->texture.width!=t->native_width||t->texture.height!=t->native_height||(size_t)t->texture.fmt!=t->format||t->texture.size!=t->decoded_bytes){
  if(t->texture.data)C3D_TexDelete(&t->texture);memset(&t->texture,0,sizeof t->texture);return false;
 }
 t->source=source;t->original=raw;t->generation=generation;t->resource=++*serial;t->lease=++*serial;t->live=true;
 if(!marvel_native_boot_texture_live(o,id)){C3D_TexDelete(&t->texture);memset(&t->texture,0,sizeof t->texture);t->source=NULL;t->original=(MarvelCookedBytes){0};t->generation=t->resource=t->lease=0;t->live=false;return false;}
 return true;
}
bool marvel_native_boot_texture_draw(const MarvelNativeBootTextureOwner*o,MarvelBootTextureId id,MarvelNativeMenuRect d,float z,uint32_t color){
 if(!marvel_native_boot_texture_live(o,id)||!isfinite(d.x)||!isfinite(d.y)||!isfinite(d.w)||!isfinite(d.h)||d.w<0||d.h<0||!isfinite(z))return false;
 if(!d.w||!d.h)return true;const MarvelNativeBootTexture*t=o->entries+id;
 Tex3DS_SubTexture sub={.width=(uint16_t)t->width,.height=(uint16_t)t->height,.left=0,.right=(float)t->width/t->native_width,.top=1,.bottom=1.0f-(float)t->height/t->native_height};
 C2D_Image image={(C3D_Tex*)&t->texture,&sub};C2D_ImageTint tint;C2D_PlainImageTint(&tint,color,1.f);
 C2D_SetTintMode(C2D_TintMult);bool ok=C2D_DrawImageAt(image,d.x,d.y,z,&tint,d.w/t->width,d.h/t->height);C2D_SetTintMode(C2D_TintSolid);return ok;
}
bool marvel_native_boot_texture_release_unloaded(MarvelNativeBootTextureOwner*o){
 if(!o||!o->prepared)return false;for(unsigned i=0;i<MARVEL_BOOT_TEXTURE_COUNT;i++)if(o->entries[i].live||o->entries[i].texture.data)return false;
 memset(o,0,sizeof *o);return true;
}
bool marvel_native_boot_texture_retire(MarvelNativeBootTextureOwner*o,MarvelBootTextureId id,void*ctx,uint64_t frame,bool(*owns_retired)(void*,const MarvelNativeBootTextureOwner*,MarvelBootTextureId,uint64_t)){
 if(!o||!o->prepared||!valid(id)||(size_t)id>=o->count||!o->entries[id].live||!o->entries[id].texture.data||!frame||!owns_retired||!owns_retired(ctx,o,id,frame))return false;
 MarvelNativeBootTexture*t=o->entries+id;C3D_TexDelete(&t->texture);memset(&t->texture,0,sizeof t->texture);t->source=NULL;t->original=(MarvelCookedBytes){0};t->generation=t->resource=t->lease=0;t->live=false;return true;
}
