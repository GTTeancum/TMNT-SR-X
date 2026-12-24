/* Host source contract test, not original product GlobalInit or actual OS
 * choice. Actual original 13 typed Loc files and actual private native
 * manifest bytes; explicit test-only OS/message callbacks, no GPU call,
 * no source Save/selected player/context/consent. */
#include "marvel_product_frontend_content_owner.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
FILE *tmnx_fopen(const char*p,const char*m){return fopen(p,m);}
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};
}
static void digest(const char*s,uint8_t out[32]){
 for(size_t i=0;i<32;i++){unsigned n;assert(sscanf(s+i*2,"%2x",&n)==1);out[i]=(uint8_t)n;}
}
typedef struct Fixture {
 MarvelCookedBytes loc[MARVEL_ORIGINAL_LANGUAGE_COUNT];
 MarvelRetainedAnimOwner *master;
 size_t reads,japanese_visits,notices;
 bool epoch,allow_change,japanese;
} Fixture;
static bool epoch(void*u,uint64_t g){Fixture*f=u;return f->epoch&&g==7;}
static bool host_step(void*u,MarvelProductResourceStep s){(void)u;return s==MARVEL_PRODUCT_RESOURCE_LOC_INIT;}
static bool cooked(void*u,const char*k,MarvelCookedBytes*out,uint64_t*g){
 Fixture*f=u;if(!f->epoch||f->reads>=MARVEL_ORIGINAL_LANGUAGE_COUNT||strcmp(k,marvel_original_loc_languages[f->reads].source_key))return false;
 *out=f->loc[f->reads++];*g=7;return true;
}
static bool owns(void*u,const char*k,MarvelCookedBytes b,uint64_t g){
 Fixture*f=u;if(!epoch(u,g))return false;
 for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++)if(!strcmp(k,marvel_original_loc_languages[i].source_key))return f->loc[i].data==b.data&&f->loc[i].size==b.size;
 return false;
}
static bool os(void*u,MarvelCookedBytes*out){(void)u;*out=(MarvelCookedBytes){(const uint8_t*)"ja-JP",5};return true;}
static bool language(void*u,int i){return ((Fixture*)u)->allow_change&&i==0;}
static bool japanese(void*u,bool b){Fixture*f=u;f->japanese=b;++f->japanese_visits;return true;}
static bool notice(void*u){Fixture*f=u;assert(f->japanese_visits==f->notices+1);++f->notices;return true;}
static bool master(void*u,const MarvelRetainedAnimOwner*m,uint64_t g){Fixture*f=u;return epoch(u,g)&&m==f->master&&m->accepted_manifest;}
/* Unreached original context/render callbacks are explicitly unavailable
 * in this test. Any attempt to access actual ContextManager must fail. */
static bool no_context(void*u,MarvelProductContentContext*c){(void)u;(void)c;return false;}
static bool no_resolve(void*u,const MarvelProductContentContext*c,MarvelCookedBytes k,MarvelProductAnimatorSource*out){(void)u;(void)c;(void)k;(void)out;return false;}
static bool no_asset(void*u,const MarvelProductAnimatorSource*s){(void)u;(void)s;return false;}
static bool no_adopt(void*u,const MarvelProductAnimatorSource*s,const MarvelRetainedAnimAsset*a){(void)u;(void)s;(void)a;return false;}
static bool no_load(void*u,const MarvelProductAnimatorSource*s,bool paged){(void)u;(void)s;(void)paged;return false;}
static bool no_owns_context(void*u,const MarvelProductContentContext*c){(void)u;(void)c;return false;}
static bool no_release(void*u,const MarvelProductContentContext*c,const MarvelFrontendAnimLease*l){(void)u;(void)c;(void)l;return false;}
static bool no_retire(void*u,const MarvelProductContentContext*c,const MarvelRetainedAnimAsset*a){(void)u;(void)c;(void)a;return false;}
static bool no_frame(void*u,uint64_t f){(void)u;(void)f;return false;}
int main(int argc,char**argv){
 assert(argc==4);MarvelCookedBytes cm=file(argv[1]),mm=file(argv[2]);uint8_t want[32],got[32];
 digest("98a85173f06e8e6f29d8b2dbf2a5eae2d8a0195338460a455b69de47a0c21873",want);
 digest("a92f6acef89e0444017379c0b619f3fa3714c7bec963c122abe645fe219e1d6a",got);
 uint8_t actual[32];marvel_source_sha256(mm.data,mm.size,actual);
 size_t want_count=82;
 if(memcmp(actual,got,32)){
  digest("d38219180a1412deeb4d5d9eb0adbd8a3ab0fc88629ab6ed5e9fc6fcbdb10334",got);
  want_count=84;
  if(memcmp(actual,got,32)){
   digest("33a405cf638c9df6a81d10d601cb8d27b053ed8f9134f5731bf2636992ad0ed5",got);
   want_count=90;
   if(memcmp(actual,got,32)){
    digest("fd851b66688849c35e82d73ba7e78f6ba0a90e6bee44a3b78277d77b0edb0d3a",got);
    assert(!memcmp(actual,got,32));want_count=91;
   }
  }
 }
 MarvelRetainedAnimOwner m={0};assert(marvel_retained_anim_manifest_read(&m,mm)&&m.count==want_count);
 Fixture f={.master=&m,.epoch=true};
 for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++){
  char p[512];int n=snprintf(p,sizeof p,"%s/%s.decoded",argv[3],marvel_original_loc_languages[i].id);assert(n>0&&(size_t)n<sizeof p);f.loc[i]=file(p);
 }
 MarvelProductFrontendContentOps ops={.ctx=&f,.owns_epoch=epoch,.owns_reached_resource_step=host_step,.read_cooked=cooked,.owns_cooked=owns,.read_actual_os_locale=os,
  .owns_actual_language_change=language,.set_actual_japanese=japanese,.send_actual_language_changed=notice,.owns_native_manifest=master,
  .read_actual_context=no_context,.resolve_animator=no_resolve,.owns_animator=no_asset,.owns_adopted_master=no_adopt,.owns_native_load_boundary=no_load,.owns_context=no_owns_context,
  .owns_view_release=no_release,.owns_context_retired=no_retire,.owns_completed_frame=no_frame,.owns_promotion=no_adopt,.owns_global_retired=no_frame};
 MarvelProductFrontendContentOwner o={0};uint64_t serial=20,r=0;
 memcpy(got,want,32);got[0]^=1;
 assert(!marvel_product_frontend_content_prepare(&o,&ops,7,&serial,"D:/Marvel",&m,64,cm,got)&&!o.prepared);
 assert(marvel_product_frontend_content_prepare(&o,&ops,7,&serial,"D:/Marvel",&m,64,cm,want)&&o.prepared&&!o.loc_ready&&!o.fonts_ready&&!o.buttons_ready);
 assert(!o.controllers.live_count&&!o.raw_buttons.loaded&&!o.loc.loaded);
 for(size_t i=0;i<m.count;i++)assert(!m.assets[i].live);
 assert(marvel_product_frontend_loc_init(&o,&r)&&r==21&&f.reads==13&&f.japanese&&f.japanese_visits==1&&f.notices==1&&o.loc.selected==2);
 MarvelCookedBytes k={(const uint8_t*)"mnuStory",8},b;
 assert(marvel_product_frontend_read_loc(&o,k,&b)&&b.size);
 assert(!marvel_product_frontend_loc_change(&o,0)&&o.loc.selected==2);
 f.allow_change=true;assert(marvel_product_frontend_loc_change(&o,0)&&!f.japanese&&f.japanese_visits==2&&f.notices==2&&o.loc.selected==0);
 assert(marvel_product_frontend_read_loc(&o,k,&b)&&b.size);
 assert(!o.fonts_ready&&!o.buttons_ready&&!o.controllers.live_count&&!o.raw_buttons.loaded);
 for(size_t i=0;i<m.count;i++)assert(!m.assets[i].live);
 f.epoch=false;assert(!marvel_product_frontend_read_loc(&o,k,&b)&&!marvel_product_frontend_loc_owns(&o,r));
 printf("Host metadata/source contract PASS: actual controller and shared MANB metadata, 13 actual ordered Loc sources / %zu rows each, explicit host fixture OS/language callbacks; no GPU, normal runtime GlobalInit or consent\n",o.loc.languages[0].count);
 /* Metadata-only test cleanup; no fabricated actual completed GPU frame
  * or production source context retirement authority. */
 marvel_original_loc_release(&o.loc);
 assert(marvel_frontend_retained_anim_finish(&o.views)&&marvel_frontend_raw_content_release(&o.raw_buttons)&&marvel_native_controller_release_unloaded(&o.controllers));
 free(o.assets);free(o.leases);
 assert(marvel_retained_anim_release_unloaded(&m));
 for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++)free((void*)f.loc[i].data);
 free((void*)cm.data);free((void*)mm.data);return 0;
}
