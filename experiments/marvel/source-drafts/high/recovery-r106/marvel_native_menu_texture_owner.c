#include "marvel_native_menu_texture_owner.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <citro2d.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
static const char*const keys[]={
 "Menu\\Window\\DarkNinePatch","Menu\\Cursor\\CursorNineSlice","Menu\\Icons\\Locked","Menu\\Window\\CountdownNinePatch"
};
static bool raw(MarvelCookedReader*r,void*out,size_t n){
 MarvelCookedBytes b;if(!marvel_cooked_read_bytes(r,n,&b))return false;memcpy(out,b.data,n);return true;
}
static bool u32read(MarvelCookedReader*r,size_t*out){
 uint8_t b[4];if(!raw(r,b,4))return false;*out=(uint32_t)b[0]|(uint32_t)b[1]<<8|(uint32_t)b[2]<<16|(uint32_t)b[3]<<24;return true;
}
static char*txt(MarvelCookedReader*r){
 size_t n;if(!u32read(r,&n)||!n||n>=256)return NULL;
 char*p=malloc(n+1);if(!p)return NULL;if(!raw(r,p,n)||memchr(p,0,n)){free(p);return NULL;}p[n]=0;return p;
}
static bool hash(MarvelCookedBytes b,const uint8_t want[32]){
 uint8_t h[32];if(!b.data||!b.size)return false;marvel_source_sha256(b.data,b.size,h);return !memcmp(h,want,32);
}
static bool equal(MarvelCookedBytes a,const char*b){return a.data&&b&&a.size==strlen(b)&&!memcmp(a.data,b,a.size);}
static bool pow2(size_t n){return n>=8&&n<=1024&&!(n&(n-1));}
static void release_metadata(MarvelNativeMenuTextureOwner*o){
 for(size_t i=0;i<4;i++){free(o->entries[i].source_key);free(o->entries[i].native_key);}
 memset(o,0,sizeof *o);
}
bool marvel_native_menu_texture_release_unloaded(MarvelNativeMenuTextureOwner*o){
 if(!o||o->loaded_count)return false;
 for(size_t i=0;i<4;i++)if(o->entries[i].live)return false;
 release_metadata(o);return true;
}
void marvel_native_menu_texture_release(MarvelNativeMenuTextureOwner*o){
 if(!o)return;
 for(size_t i=0;i<4;i++)if(o->entries[i].live)C3D_TexDelete(&o->entries[i].texture);
 release_metadata(o);
}
bool marvel_native_menu_texture_prepare(MarvelNativeMenuTextureOwner*o,MarvelCookedBytes manifest,uint64_t generation){
 if(!o||o->prepared||!generation)return false;
 MarvelCookedReader r={.bytes=manifest};uint8_t magic[4];size_t version,n;
 if(!raw(&r,magic,4)||memcmp(magic,"MMTX",4)||!u32read(&r,&version)||version!=1||!u32read(&r,&n)||n!=4)return false;
 for(size_t i=0;i<4;i++){
  MarvelNativeControllerTexture*t=o->entries+i;t->source_key=txt(&r);
  if(!t->source_key||strcmp(t->source_key,keys[i])||!raw(&r,t->source_sha,32))goto fail;
  t->native_key=txt(&r);if(!t->native_key||!raw(&r,t->native_sha,32))goto fail;
  char key[256];size_t len=strlen(t->source_key);if(len+8>=sizeof key)goto fail;
  memcpy(key,"ui/",3);memcpy(key+3,t->source_key,len);memcpy(key+3+len,".t3x",5);
  for(char*p=key;*p;p++)if(*p=='\\')*p='/';
  if(strcmp(key,t->native_key)||!u32read(&r,&t->width)||!t->width||!u32read(&r,&t->height)||!t->height||
      !u32read(&r,&t->native_width)||!pow2(t->native_width)||!u32read(&r,&t->native_height)||!pow2(t->native_height)||
      t->width>t->native_width||t->height>t->native_height||!u32read(&r,&t->format)||t->format!=GPU_RGBA8||
      !u32read(&r,&t->decoded_bytes)||t->decoded_bytes!=t->native_width*t->native_height*4u||!u32read(&r,&t->file_bytes)||!t->file_bytes)goto fail;
 }
 if(r.at!=manifest.size)goto fail;
 o->generation=generation;o->prepared=true;return true;
fail:release_metadata(o);return false;
}
const MarvelNativeControllerTexture*marvel_native_menu_texture_find(const MarvelNativeMenuTextureOwner*o,MarvelCookedBytes key){
 if(!o||!o->prepared)return NULL;
 for(size_t i=0;i<4;i++)if(equal(key,o->entries[i].source_key))return o->entries+i;
 return NULL;
}
bool marvel_native_menu_texture_owns(const MarvelNativeMenuTextureOwner*o,const MarvelControllerOriginalContent*c,const MarvelNativeControllerTexture*t){
 if(!o||!o->prepared||!t||!c||!c->owns)return false;
 bool present=false;for(size_t i=0;i<4;i++)if(t==o->entries+i)present=true;
 return present&&t->live&&t->resource&&t->lease&&t->source_generation==o->generation&&t->texture.data&&
   t->texture.width==t->native_width&&t->texture.height==t->native_height&&(size_t)t->texture.fmt==t->format&&
   t->texture.size==t->decoded_bytes&&c->owns(c->ctx,t->source_key,t->source_raw,t->source_generation);
}
/* Native import consumes the same actual retained raw occurrence. It
 * never creates a second ContentManager file read via this leaf. */
static bool load_retained(MarvelNativeMenuTextureOwner*o,const MarvelControllerOriginalContent*c,MarvelNativeControllerTexture*t,MarvelCookedBytes source,uint64_t gen,const MarvelNativeControllerTexture**out){
 if(!o||!c||!c->owns||!t||!out||gen!=o->generation||!c->owns(c->ctx,t->source_key,source,gen))return false;
 if(t->live){
  if(t->source_raw.data!=source.data||t->source_raw.size!=source.size||!marvel_native_menu_texture_owns(o,c,t))return false;
  *out=t;return true;
 }
 if(!hash(source,t->source_sha))return false;
 size_t n=0;void*b=dataReadFile(t->native_key,&n);bool ok=b&&n==t->file_bytes&&hash((MarvelCookedBytes){b,n},t->native_sha);free(b);
 if(!ok||!dataLoadTexture(t->native_key,&t->texture))return false;
 dataDecodeFinish();
 if(!t->texture.data||t->texture.width!=t->native_width||t->texture.height!=t->native_height||
     (size_t)t->texture.fmt!=t->format||t->texture.size!=t->decoded_bytes){C3D_TexDelete(&t->texture);return false;}
 t->source_raw=source;t->source_generation=gen;t->resource=(uint64_t)(t-o->entries)*2u+1u;t->lease=t->resource+1u;
 t->live=true;o->loaded_count++;*out=t;return marvel_native_menu_texture_owns(o,c,t);
}
bool marvel_native_menu_texture_load(MarvelNativeMenuTextureOwner*o,const MarvelControllerOriginalContent*c,MarvelCookedBytes key,const MarvelNativeControllerTexture**out){
 if(!o||!c||!c->read||!c->owns||!out)return false;
 MarvelNativeControllerTexture*t=(MarvelNativeControllerTexture*)marvel_native_menu_texture_find(o,key);
 if(!t)return false;
 MarvelCookedBytes source;uint64_t gen;
 if(!c->read(c->ctx,t->source_key,&source,&gen))return false;
 return load_retained(o,c,t,source,gen,out);
}
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
bool marvel_native_menu_texture_load_retained_warning(MarvelNativeMenuTextureOwner*o,const MarvelControllerOriginalContent*c,MarvelCookedBytes source,uint64_t gen,const MarvelNativeControllerTexture**out){
 const MarvelCookedBytes key={(const uint8_t*)keys[3],strlen(keys[3])};
 if(!o||!c||!c->owns||!out||*out||o->loaded_count||source.size!=111||gen!=o->generation)return false;
 MarvelNativeControllerTexture*t=(MarvelNativeControllerTexture*)marvel_native_menu_texture_find(o,key);
 if(!t||t!=o->entries+3||t->live||t->texture.data||t->source_raw.data||t->width!=24||t->height!=24||t->native_width!=32||
    t->native_height!=32||t->format!=GPU_RGBA8||t->decoded_bytes!=4096||t->file_bytes!=4117||!hash(source,t->source_sha))return false;
 if(!load_retained(o,c,t,source,gen,out))return false;
 /* Actual same physical owner and independent bytes proof after import.
  * Underlying native lease remains retained; a failed readback cannot
  * certify a typed FNA/Paris source publication. */
 size_t n=0;void*b=dataReadFile(t->native_key,&n);bool ok=b&&n==t->file_bytes&&hash((MarvelCookedBytes){b,n},t->native_sha);free(b);
 return ok&&*out==t&&marvel_native_menu_texture_owns(o,c,t);
}
bool marvel_native_menu_texture_load_retained_info(MarvelNativeMenuTextureOwner*o,const MarvelControllerOriginalContent*c,MarvelCookedBytes source,uint64_t gen,const MarvelNativeControllerTexture**out){
 const MarvelCookedBytes key={(const uint8_t*)keys[0],strlen(keys[0])};
 if(!o||!c||!c->owns||!out||*out||o->loaded_count!=1||!o->entries[3].live||source.size!=146||gen!=o->generation)return false;
 MarvelNativeControllerTexture*t=(MarvelNativeControllerTexture*)marvel_native_menu_texture_find(o,key);
 if(!t||t!=o->entries||t->live||t->texture.data||t->source_raw.data||t->width!=24||t->height!=24||t->native_width!=32||
    t->native_height!=32||t->format!=GPU_RGBA8||t->decoded_bytes!=4096||t->file_bytes!=4117||!hash(source,t->source_sha))return false;
 if(!load_retained(o,c,t,source,gen,out))return false;
 /* Actual same physical owner and independent bytes proof after import.
  * Underlying native lease remains retained; a failed readback cannot
  * certify a typed FNA/Paris source publication. */
 size_t n=0;void*b=dataReadFile(t->native_key,&n);bool ok=b&&n==t->file_bytes&&hash((MarvelCookedBytes){b,n},t->native_sha);free(b);
 return ok&&*out==t&&marvel_native_menu_texture_owns(o,c,t);
}
#endif
bool marvel_native_menu_texture_draw_rect(const MarvelNativeMenuTextureOwner*o,const MarvelControllerOriginalContent*c,const MarvelNativeControllerTexture*t,
 size_t x,size_t y,size_t w,size_t h,MarvelNativeMenuRect d,float depth,uint32_t color){
 if(!marvel_native_menu_texture_owns(o,c,t)||x>t->width||y>t->height||w>t->width-x||h>t->height-y||
    !isfinite(d.x)||!isfinite(d.y)||!isfinite(d.w)||!isfinite(d.h)||d.w<0||d.h<0||!isfinite(depth))return false;
 if(!w||!h||!d.w||!d.h)return true;
 Tex3DS_SubTexture sub={.width=(uint16_t)w,.height=(uint16_t)h,.left=(float)x/t->texture.width,.right=(float)(x+w)/t->texture.width,
  .top=1.0f-(float)y/t->texture.height,.bottom=1.0f-(float)(y+h)/t->texture.height};
 C2D_Image img={(C3D_Tex*)&t->texture,&sub};C2D_ImageTint tint;C2D_PlainImageTint(&tint,color,1.0f);
 C2D_SetTintMode(C2D_TintMult);bool ok=C2D_DrawImageAt(img,d.x,d.y,depth,&tint,d.w/w,d.h/h);C2D_SetTintMode(C2D_TintSolid);
 return ok;
}
