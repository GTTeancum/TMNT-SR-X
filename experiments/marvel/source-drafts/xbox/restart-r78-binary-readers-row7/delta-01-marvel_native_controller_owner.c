#include "marvel_native_controller_owner.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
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
static bool pow2(size_t a){return a>=8&&a<=1024&&!(a&(a-1));}
static void release_metadata(MarvelNativeControllerOwner*o){
 if(o->entries)for(size_t i=0;i<o->count;i++){free(o->entries[i].source_key);free(o->entries[i].native_key);}
 free(o->entries);memset(o,0,sizeof *o);
}
bool marvel_native_controller_release_unloaded(MarvelNativeControllerOwner*o){
 if(!o||o->live_count||o->initialized)return false;
 if(o->entries)for(size_t i=0;i<o->count;i++)if(o->entries[i].live)return false;
 release_metadata(o);return true;
}
void marvel_native_controller_release(MarvelNativeControllerOwner*o){
 if(!o)return;
 if(o->entries)for(size_t i=0;i<o->count;i++)if(o->entries[i].live)C3D_TexDelete(&o->entries[i].texture);
 release_metadata(o);
}
static MarvelNativeControllerTexture*find(MarvelNativeControllerOwner*o,const char*k){
 if(!o||!k||!*k)return NULL;
 for(size_t i=0;i<o->count;i++)if(o->entries[i].source_key&&!strcmp(o->entries[i].source_key,k))return o->entries+i;
 return NULL;
}
const MarvelNativeControllerTexture*marvel_native_controller_find(const MarvelNativeControllerOwner*o,const char*k){
 if(!o||!o->prepared||!k)return NULL;
 for(size_t i=0;i<o->count;i++)if(!strcmp(o->entries[i].source_key,k))return o->entries+i;
 return NULL;
}
static bool canonical(const char*s,const char*n){
 const char prefix[]="Global\\Controller\\";
 if(!s||!n||strncmp(s,prefix,sizeof prefix-1)||strchr(s,'/')||strstr(s,".."))return false;
 char native[256];int len=snprintf(native,sizeof native,"ui/%s.t3x",s);
 if(len<0||(size_t)len>=sizeof native)return false;
 for(char*p=native;*p;p++)if(*p=='\\')*p='/';
 return !strcmp(native,n);
}
bool marvel_native_controller_prepare(MarvelNativeControllerOwner*o,MarvelCookedBytes manifest,uint64_t gen){
 if(!o||o->entries||o->prepared||!gen)return false;
 MarvelCookedReader r={.bytes=manifest};uint8_t magic[4];size_t version,count;
 if(!raw(&r,magic,4)||memcmp(magic,"MCBT",4)||!u32read(&r,&version)||version!=1||!u32read(&r,&count)||!count||count>1024)return false;
 o->entries=calloc(count,sizeof *o->entries);if(!o->entries)return false;o->count=count;
 for(size_t i=0;i<count;i++){
  MarvelNativeControllerTexture*t=o->entries+i;char *key=txt(&r);
  if(!key||find(o,key)){free(key);goto fail;}t->source_key=key;
  if(!raw(&r,t->source_sha,32))goto fail;
  t->native_key=txt(&r);
  if(!canonical(t->source_key,t->native_key)||!raw(&r,t->native_sha,32)||
     !u32read(&r,&t->width)||!t->width||!u32read(&r,&t->height)||!t->height||
     !u32read(&r,&t->native_width)||!pow2(t->native_width)||!u32read(&r,&t->native_height)||!pow2(t->native_height)||
     t->width>t->native_width||t->height>t->native_height||
     !u32read(&r,&t->format)||t->format!=GPU_RGBA8||!u32read(&r,&t->decoded_bytes)||
     t->decoded_bytes!=t->native_width*t->native_height*4u||!u32read(&r,&t->file_bytes)||!t->file_bytes)goto fail;
 }
 if(r.at!=manifest.size)goto fail;
 o->source_generation=gen;o->prepared=true;return true;
fail:release_metadata(o);return false;
}
typedef struct Closure {
 MarvelNativeControllerOwner*o;uint8_t*seen;size_t visits,unique;
} Closure;
static bool closure_visit(void*u,const char*k,bool normal){
 Closure*c=u;MarvelNativeControllerTexture*t=find(c->o,k);(void)normal;
 if(!t)return false;
 size_t index=(size_t)(t-c->o->entries);c->visits++;
 if(!c->seen[index]){c->seen[index]=1;c->unique++;}return true;
}
bool marvel_native_controller_manifest_closure(MarvelNativeControllerOwner*o,size_t*visits,size_t*unique){
 if(!o||!o->prepared||!visits||!unique)return false;
 uint8_t*seen=calloc(o->count,1);if(!seen)return false;
 Closure c={o,seen,0,0};bool ok=marvel_controller_source_init_visit(closure_visit,&c);
 free(seen);if(!ok)return false;*visits=c.visits;*unique=c.unique;return true;
}
static bool texture_live(const MarvelNativeControllerTexture*t,const MarvelControllerOriginalContent*c){
 return t&&c&&c->owns&&t->live&&t->resource&&t->lease&&t->source_generation&&
  t->source_raw.data&&t->texture.data&&t->texture.width==t->native_width&&t->texture.height==t->native_height&&
  (size_t)t->texture.fmt==t->format&&t->texture.size==t->decoded_bytes&&
  c->owns(c->ctx,t->source_key,t->source_raw,t->source_generation);
}
typedef struct Init {MarvelNativeControllerOwner*o;const MarvelControllerOriginalContent*c;} Init;
static bool load_visit(void*u,const char*k,bool normal){
 Init*i=u;MarvelNativeControllerOwner*o=i->o;MarvelNativeControllerTexture*t=find(o,k);
 if(!t)return false;
 MarvelCookedBytes source;uint64_t gen=0;
 /* Source eager ContentManager call is reached on every source occurrence,
  * including repeated aliases. Its exact retained source must be stable. */
 if(!i->c->read(i->c->ctx,k,&source,&gen)||gen!=o->source_generation||!i->c->owns(i->c->ctx,k,source,gen))return false;
 if(t->live){
  if(t->source_raw.data!=source.data||t->source_raw.size!=source.size||!texture_live(t,i->c))return false;
 }else{
  if(!hash(source,t->source_sha))return false;
  size_t n=0;void*b=dataReadFile(t->native_key,&n);
  bool ok=b&&n==t->file_bytes&&hash((MarvelCookedBytes){b,n},t->native_sha);free(b);
  if(!ok||!dataLoadTexture(t->native_key,&t->texture))return false;
  dataDecodeFinish();
  if(!t->texture.data||t->texture.width!=t->native_width||t->texture.height!=t->native_height||
      (size_t)t->texture.fmt!=t->format||t->texture.size!=t->decoded_bytes){C3D_TexDelete(&t->texture);return false;}
  t->source_raw=source;t->source_generation=gen;
  t->resource=(uint64_t)(t-o->entries)*2u+1u;t->lease=t->resource+1u;t->live=true;o->live_count++;
 }
 if(normal&&t->width>o->max_button_width)o->max_button_width=t->width;
 o->visit_count++;return true;
}
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct {MarvelNativeControllerOwner*o;const MarvelControllerOriginalContent*c;const MarvelNativeControllerSourceLoadOps*s;} SourceInit;
static bool source_visit(void*u,const char*k,bool normal){
 SourceInit*i=u;MarvelNativeControllerOwner*o=i->o;MarvelNativeControllerTexture*t=find(o,k);MarvelCookedBytes raw={0};uint64_t gen=0;bool hit=false;
 if(!t||!i->s->begin(i->s->ctx,o,t,k,normal,&raw,&gen,&hit))return false;
 bool ok=gen==o->source_generation&&i->c->owns(i->c->ctx,k,raw,gen);
 if(ok&&hit)ok=t->live&&t->source_raw.data==raw.data&&t->source_raw.size==raw.size&&texture_live(t,i->c);
 else if(ok){
  ok=!t->live&&hash(raw,t->source_sha)&&*i->s->serial<=UINT64_MAX-3;
  if(ok){
   size_t n=0;void*b=dataReadFile(t->native_key,&n);ok=b&&n==t->file_bytes&&hash((MarvelCookedBytes){b,n},t->native_sha);free(b);
   if(ok)ok=dataLoadTexture(t->native_key,&t->texture);
   if(ok){dataDecodeFinish();ok=t->texture.data&&t->texture.width==t->native_width&&t->texture.height==t->native_height&&
     (size_t)t->texture.fmt==t->format&&t->texture.size==t->decoded_bytes;}
   if(ok){t->source_raw=raw;t->source_generation=gen;t->resource=++*i->s->serial;t->lease=++*i->s->serial;t->live=true;o->live_count++;}
   else if(t->texture.data){C3D_TexDelete(&t->texture);memset(&t->texture,0,sizeof t->texture);}
  }
 }
 /* Always complete actual source Monitor finally. Partial typed/native
    ownership stays retained on failure, never fake Unload or restart. */
 if(!i->s->end(i->s->ctx,o,t,hit,ok)||!ok)return false;
 if(normal&&t->width>o->max_button_width)o->max_button_width=t->width;
 o->visit_count++;return true;
}
bool marvel_native_controller_init_source(MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c,const MarvelNativeControllerSourceLoadOps*s){
 if(!o||!o->prepared||o->initialized||o->live_count||!c||!c->owns||!s||!s->serial||!s->begin||!s->end||!s->finish)return false;
 size_t visits=0,unique=0;
 if(!marvel_native_controller_manifest_closure(o,&visits,&unique)||visits!=480||unique!=260||o->count!=285)return false;
 SourceInit i={o,c,s};
 if(!marvel_controller_source_init_visit(source_visit,&i)||o->visit_count!=visits||o->live_count!=unique)return false;
 o->initialized=true;return marvel_native_controller_live(o,c)&&s->finish(s->ctx,o);
}
#endif
bool marvel_native_controller_init(MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c){
 if(!o||!o->prepared||o->initialized||o->live_count||!c||!c->read||!c->owns)return false;
 size_t visits,unique;
 if(!marvel_native_controller_manifest_closure(o,&visits,&unique))return false;
 Init init={o,c};
 if(!marvel_controller_source_init_visit(load_visit,&init)||o->visit_count!=visits||o->live_count!=unique){marvel_native_controller_release(o);return false;}
 o->initialized=true;return marvel_native_controller_live(o,c);
}
bool marvel_native_controller_live(const MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c){
 if(!o||!o->prepared||!o->initialized||!o->live_count||!o->visit_count||!o->max_button_width)return false;
 size_t n=0;
 for(size_t i=0;i<o->count;i++)if(o->entries[i].live){if(!texture_live(o->entries+i,c))return false;n++;}
 return n==o->live_count;
}
const MarvelNativeControllerTexture*marvel_native_controller_button(const MarvelNativeControllerOwner*o,const MarvelControllerOriginalContent*c,int button,int family,bool flashing){
 if(!o||!o->initialized)return NULL;
 const char*key=marvel_controller_source_key(button,family,flashing);
 const MarvelNativeControllerTexture*t=marvel_native_controller_find(o,key);
 return texture_live(t,c)?t:NULL;
}
