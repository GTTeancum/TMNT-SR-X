/* Host genuine original source resource memory census. Actual controller
 * Init source traversal/unique original raw source read, complete typed
 * 13 localization source files. No GPU/Loc runtime/global Init claim. */
#include "marvel_frontend_raw_content_owner.h"
#include "marvel_original_localization.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
FILE*tmnx_fopen(const char*p,const char*m){return fopen(p,m);}
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};
}
typedef struct Visit{
 MarvelNativeControllerOwner*controller;MarvelFrontendRawContentOwner*raw;
 bool*seen;size_t visits,unique,texture_bytes;
}Visit;
static bool visit(void*u,const char*k,bool normal){
 (void)normal;Visit*v=u;const MarvelNativeControllerTexture*t=marvel_native_controller_find(v->controller,k);
 if(!t)return false;size_t i=(size_t)(t-v->controller->entries);MarvelCookedBytes b;uint64_t g;
 if(i>=v->controller->count||!marvel_frontend_raw_content_read(v->raw,k,&b,&g)||!marvel_frontend_raw_content_owns(v->raw,k,b,g))return false;
 if(!v->seen[i]){v->seen[i]=true;++v->unique;v->texture_bytes+=t->decoded_bytes;}
 ++v->visits;return true;
}
int main(int argc,char**argv){
 assert(argc==4);MarvelCookedBytes m=file(argv[2]);MarvelNativeControllerOwner c={0};MarvelFrontendRawContentOwner raw={0};
 assert(marvel_native_controller_prepare(&c,m,1)&&marvel_frontend_raw_content_prepare(&raw,&c,NULL,argv[1],1));
 Visit v={.controller=&c,.raw=&raw,.seen=calloc(c.count,sizeof(bool))};assert(v.seen);
 assert(marvel_controller_source_init_visit(visit,&v)&&v.visits==480&&v.unique==260&&raw.loaded==260);
 printf("ACTUAL original controller source traversal=%zu unique=%zu native logical decoded texture=%zu compressed source raw retained=%zu\n",v.visits,v.unique,v.texture_bytes,raw.source_bytes);
 size_t loc_raw=0,loc_rows=0;MarvelOriginalLocOwner l={0};MarvelCookedBytes loc[MARVEL_ORIGINAL_LANGUAGE_COUNT];
 for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++){
  char p[512];int n=snprintf(p,sizeof p,"%s/%s.decoded",argv[3],marvel_original_loc_languages[i].id);assert(n>0&&(size_t)n<sizeof p);
  loc[i]=file(p);assert(marvel_original_loc_load(&l,i,loc[i],1));loc_raw+=loc[i].size;loc_rows+=l.languages[i].count;
 }
 assert(marvel_original_loc_source_closure(&l));
 /* i386 native MarvelCookedBytes is pointer+size (8 bytes), actual
  * source Loc row is two spans. Host sizeof may be different. */
 size_t loc_rows_i386=loc_rows*16u;
 printf("ACTUAL original localization %zu languages / %zu rows each / %zu rows total / %zu retained decoded source bytes / %zu i386 row bytes\n",l.loaded,l.languages[0].count,loc_rows,loc_raw,loc_rows_i386);
 printf("Major original global controller+localization logical backing/data lower bound %zu bytes; not physical guest or font/UI frame cache\n",v.texture_bytes+raw.source_bytes+loc_raw+loc_rows_i386);
 marvel_original_loc_release(&l);for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++)free((void*)loc[i].data);
 assert(marvel_native_controller_release_unloaded(&c)&&marvel_frontend_raw_content_release(&raw));
 free(v.seen);free((void*)m.data);return 0;
}
