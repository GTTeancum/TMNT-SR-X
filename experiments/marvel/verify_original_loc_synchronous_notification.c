/* Host fixture using the actual independently decoded thirteen original
 * source language tables; not a native boot or source global bus claim. */
#include "marvel_original_localization.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define B(s) ((MarvelCookedBytes){(const uint8_t*)s,sizeof(s)-1u})
typedef struct {MarvelOriginalLocOwner*loc;MarvelOriginalLocRuntimeOps*ops;unsigned notices;bool jp;int expected;} Fixture;
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
static bool owns(void*u,const char*k,MarvelCookedBytes bytes,uint64_t gen){
 Fixture*f=u;if(gen!=1)return false;
 for(size_t i=0;i<f->loc->loaded;i++)if(!strcmp(k,marvel_original_loc_languages[i].source_key))return bytes.data==f->loc->languages[i].source.data&&bytes.size==f->loc->languages[i].source.size;
 return false;
}
static bool jp(void*u,bool japanese){Fixture*f=u;int i=-1;uint64_t s=0;
 assert(!marvel_original_loc_notification_current(f->loc,f->ops,&i,&s)&&f->loc->selecting&&!f->loc->initialized);
 f->jp=japanese;return true;
}
static bool notice(void*u){
 Fixture*f=u;int i=-1;uint64_t s=0;MarvelCookedBytes v={0};char b[128];
 assert(marvel_original_loc_notification_current(f->loc,f->ops,&i,&s)&&i==f->expected&&s==f->notices+1);
 assert(!marvel_original_loc_live(f->loc,f->ops)&&f->jp==(i==2));
 assert(marvel_original_loc_read(f->loc,f->ops,B("mnuPressAnyButton"),b,sizeof b,&v)&&v.data&&v.size);
 int n=marvel_original_loc_index(f->loc,B("mnuPressAnyButton"));assert(n>=0&&v.data==f->loc->languages[i].rows[n].value.data);
 ++f->notices;return true;
}
int main(int argc,char**argv){
 assert(argc==2);MarvelOriginalLocOwner loc={0};MarvelCookedBytes inputs[13];
 for(size_t i=0;i<13;i++){char p[512];int n=snprintf(p,sizeof p,"%s/%s.decoded",argv[1],marvel_original_loc_languages[i].id);assert(n>0&&(size_t)n<sizeof p);
  inputs[i]=file(p);assert(marvel_original_loc_load(&loc,i,inputs[i],1));}
 assert(loc.languages[0].count==1815&&marvel_original_loc_source_closure(&loc));
 Fixture f={.loc=&loc,.expected=0};MarvelOriginalLocRuntimeOps ops={&f,owns,jp,notice};f.ops=&ops;
 assert(marvel_original_loc_select(&loc,0,&ops)&&loc.initialized&&f.notices==1);
 assert(marvel_original_loc_select(&loc,0,&ops)&&f.notices==1);
 f.expected=2;assert(marvel_original_loc_select(&loc,2,&ops)&&loc.initialized&&f.notices==2);
 int i=-1;uint64_t s=0;assert(!marvel_original_loc_notification_current(&loc,&ops,&i,&s));
 marvel_original_loc_release(&loc);for(size_t j=0;j<13;j++)free((void*)inputs[j].data);
 puts("Original 13x1815 source Loc rows, synchronous selected-table read and exact one-notice-per-change host fixture PASS");return 0;
}
