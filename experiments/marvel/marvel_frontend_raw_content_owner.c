#include "marvel_frontend_raw_content_owner.h"
#include "marvel_source_sha256.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern FILE *tmnx_fopen(const char *,const char *);
static bool safe_key(const char*k){
 if(!k||!*k||*k=='\\'||strchr(k,'/')||strchr(k,':')||strstr(k,".."))return false;
 const char*p=k;
 while(*p){
  const char*q=strchr(p,'\\');size_t n=q?(size_t)(q-p):strlen(p);
  if(!n||(n==1&&p[0]=='.'))return false;
  for(size_t i=0;i<n;i++)if((unsigned char)p[i]<32||(unsigned char)p[i]>=127||strchr("*?\"<>|",p[i]))return false;
  if(!q)return true;
  p=q+1;
 }
 return false;
}
static bool prefix(const char*k,const char*p){return !strncmp(k,p,strlen(p));}
static bool add(MarvelFrontendRawContentOwner*o,const MarvelNativeControllerTexture*t,const char*pre,bool controller){
 if(!t||!safe_key(t->source_key)||!prefix(t->source_key,pre)||o->count>=o->capacity)return false;
 for(size_t i=0;i<o->count;i++)if(!strcmp(o->rows[i].key,t->source_key))return false;
 size_t n=strlen(t->source_key);char*k=malloc(n+1);if(!k)return false;memcpy(k,t->source_key,n+1);
 MarvelFrontendRawContentRow*r=o->rows+o->count++;r->key=k;r->controller_key=controller;memcpy(r->source_sha,t->source_sha,32);return true;
}
bool marvel_frontend_raw_content_prepare(MarvelFrontendRawContentOwner*o,
 const MarvelNativeControllerOwner*c,const MarvelNativeMenuTextureOwner*m,const char*root,uint64_t gen){
 if(!o||o->ready||o->rows||!root||!*root||!gen||(!c&&!m)||
    (c&&(!c->prepared||!c->entries||c->source_generation!=gen||c->initialized||c->live_count||!c->count||c->count>1024))||
    (m&&(!m->prepared||m->generation!=gen||m->loaded_count)))return false;
 o->capacity=(c?c->count:0)+(m?4:0);o->rows=calloc(o->capacity,sizeof *o->rows);if(!o->rows)return false;
 if(c)for(size_t i=0;i<c->count;i++)if(!add(o,c->entries+i,"Global\\Controller\\",true))goto fail;
 if(m)for(size_t i=0;i<4;i++)if(!add(o,m->entries+i,"Menu\\",false))goto fail;
 o->generation=gen;o->source_root=root;o->controller=c;o->menu=m;
 o->content=(MarvelControllerOriginalContent){o,marvel_frontend_raw_content_read,marvel_frontend_raw_content_owns};
 o->ready=true;return true;
fail:for(size_t i=0;i<o->count;i++)free(o->rows[i].key);free(o->rows);memset(o,0,sizeof *o);return false;
}
static MarvelFrontendRawContentRow*find(MarvelFrontendRawContentOwner*o,const char*k){
 if(!o||!o->ready||o->failed||!safe_key(k))return NULL;
 for(size_t i=0;i<o->count;i++)if(!strcmp(o->rows[i].key,k)){
  MarvelFrontendRawContentRow*r=o->rows+i;
  if(r->controller_key){if(!o->controller||!o->controller->prepared||o->controller->source_generation!=o->generation)return NULL;}
  else if(!o->menu||!o->menu->prepared||o->menu->generation!=o->generation)return NULL;
  return r;
 }
 return NULL;
}
bool marvel_frontend_raw_content_owns(void*u,const char*k,MarvelCookedBytes b,uint64_t gen){
 MarvelFrontendRawContentOwner*o=u;MarvelFrontendRawContentRow*r=find(o,k);
 return r&&r->loaded&&gen==o->generation&&b.data&&b.data==r->bytes.data&&b.size&&b.size==r->bytes.size;
}
bool marvel_frontend_raw_content_read(void*u,const char*k,MarvelCookedBytes*out,uint64_t*gen){
 MarvelFrontendRawContentOwner*o=u;MarvelFrontendRawContentRow*r=find(o,k);
 if(!r||!out||!gen||o->visits==SIZE_MAX)return false;
 if(!r->loaded){
  char path[1024];int n=snprintf(path,sizeof path,"%s/%s.zxnb",o->source_root,k);
  if(n<0||(size_t)n>=sizeof path)return false;
  for(char*p=path+strlen(o->source_root);*p;p++)if(*p=='\\')*p='/';
  FILE*f=tmnx_fopen(path,"rb");if(!f)return false;
  if(fseek(f,0,SEEK_END)){fclose(f);return false;}
  long size=ftell(f);
  if(size<=0||size>8*1024*1024||fseek(f,0,SEEK_SET)||(size_t)size>SIZE_MAX-o->source_bytes){fclose(f);return false;}
  uint8_t*b=malloc((size_t)size);if(!b){fclose(f);return false;}
  bool read=fread(b,1,(size_t)size,f)==(size_t)size&&fgetc(f)==EOF&&!ferror(f);
  bool closed=fclose(f)==0;uint8_t raw_sha[32];
  if(!read||!closed){free(b);return false;}
  marvel_source_sha256(b,(size_t)size,raw_sha);
  if(memcmp(raw_sha,r->source_sha,32)){free(b);return false;}
  r->bytes=(MarvelCookedBytes){b,(size_t)size};r->loaded=true;++o->loaded;o->source_bytes+=(size_t)size;
 }
 ++o->visits;*out=r->bytes;*gen=o->generation;
 return marvel_frontend_raw_content_owns(o,k,*out,*gen);
}
bool marvel_frontend_raw_content_release(MarvelFrontendRawContentOwner*o){
 if(!o||!o->ready||!o->rows)return false;
 /* Native owner release clears owner metadata; do not dereference the
  * stale approved pointers after those owner rows are destroyed. */
 if((o->controller&&(o->controller->initialized||o->controller->live_count))||
    (o->menu&&o->menu->loaded_count))return false;
 for(size_t i=0;i<o->count;i++){free((void*)o->rows[i].bytes.data);free(o->rows[i].key);}
 free(o->rows);memset(o,0,sizeof *o);return true;
}
