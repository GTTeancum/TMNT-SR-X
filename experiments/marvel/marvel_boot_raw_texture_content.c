#include "marvel_boot_raw_texture_content.h"
#include "marvel_source_sha256.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern FILE *tmnx_fopen(const char *,const char *);
static int row(const MarvelBootRawTextureContent*o,const char*k){
 if(!o||!o->ready||!o->native||!o->native->prepared||!k||!o->owns_source_manager)return -1;
 for(unsigned i=0;i<MARVEL_BOOT_TEXTURE_COUNT;i++)if((o->mask&(1u<<i))&&!strcmp(k,marvel_native_boot_texture_source_key(i))&&
   o->owns_source_manager(o->ctx,k,o->generation))return (int)i;
 return -1;
}
bool marvel_boot_raw_texture_prepare(MarvelBootRawTextureContent*o,const MarvelNativeBootTextureOwner*n,const char*root,uint64_t gen,unsigned mask,void*ctx,bool(*owns)(void*,const char*,uint64_t)){
 if(!o||o->ready||!n||!n->prepared||!root||strcmp(root,"D:/Marvel")||!gen||!mask||
   n->count>MARVEL_BOOT_TEXTURE_COUNT||mask&~((1u<<n->count)-1u)||!owns)return false;
 for(unsigned i=0;i<MARVEL_BOOT_TEXTURE_COUNT;i++)if((mask&(1u<<i))&&!owns(ctx,marvel_native_boot_texture_source_key(i),gen))return false;
 *o=(MarvelBootRawTextureContent){.native=n,.root=root,.ctx=ctx,.owns_source_manager=owns,.generation=gen,.mask=mask,.ready=true};
 o->content=(MarvelControllerOriginalContent){o,marvel_boot_raw_texture_read,marvel_boot_raw_texture_owns};return true;
}
bool marvel_boot_raw_texture_owns(void*u,const char*k,MarvelCookedBytes b,uint64_t g){
 MarvelBootRawTextureContent*o=u;int i=row(o,k);
 return i>=0&&g==o->generation&&b.data&&b.size&&b.data==o->retained[i].data&&b.size==o->retained[i].size;
}
bool marvel_boot_raw_texture_read(void*u,const char*k,MarvelCookedBytes*out,uint64_t*g){
 MarvelBootRawTextureContent*o=u;int i=row(o,k);if(i<0||!out||!g)return false;
 if(!o->retained[i].data){
  char path[128];int n=snprintf(path,sizeof path,"%s/%s.zxnb",o->root,k);
  if(n<0||(size_t)n>=sizeof path)return false;for(char*p=path+strlen(o->root);*p;p++)if(*p=='\\')*p='/';
  FILE*f=tmnx_fopen(path,"rb");if(!f)return false;
  if(fseek(f,0,SEEK_END)){fclose(f);return false;}
  long size=ftell(f);
  if(size<=0||size>1024*1024||fseek(f,0,SEEK_SET)){fclose(f);return false;}
  uint8_t*b=malloc((size_t)size);if(!b){fclose(f);return false;}
  bool read=fread(b,1,(size_t)size,f)==(size_t)size&&fgetc(f)==EOF&&!ferror(f);
  bool closed=fclose(f)==0;uint8_t sha[32];
  if(!read||!closed){free(b);return false;}marvel_source_sha256(b,(size_t)size,sha);
  if(memcmp(sha,o->native->entries[i].source_sha,32)||row(o,k)!=i){free(b);return false;}
  o->retained[i]=(MarvelCookedBytes){b,(size_t)size};
 }
 *out=o->retained[i];*g=o->generation;return marvel_boot_raw_texture_owns(o,k,*out,*g);
}
bool marvel_boot_raw_texture_release(MarvelBootRawTextureContent*o,void*ctx,bool(*owns_retired)(void*,const MarvelBootRawTextureContent*)){
 if(!o||!o->ready||!o->native||!o->native->prepared||!owns_retired||!owns_retired(ctx,o))return false;
 for(unsigned i=0;i<MARVEL_BOOT_TEXTURE_COUNT;i++)if((o->mask&(1u<<i))&&
   o->native->entries[i].live&&o->native->entries[i].source==&o->content)return false;
 for(unsigned i=0;i<MARVEL_BOOT_TEXTURE_COUNT;i++)free((void*)o->retained[i].data);
 memset(o,0,sizeof *o);return true;
}
