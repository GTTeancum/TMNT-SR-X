/* Actual authorized original typed files, test-only host scope. No native root/physical input. */
#include "marvel_stage01_source_input_registry.h"
#include "marvel_source_object_cache.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct H {MarvelCookedBytes raw[3];} H;
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};}
static bool content(void*ctx,uint64_t gen,MarvelCookedBytes key,MarvelCookedBytes b){
 H*h=ctx;static const char*k[]={"Global\\InputActionSets","InputActions\\Menu","InputActions\\Player"};
 if(gen!=1)return false;for(unsigned i=0;i<3;i++)if(marvel_cooked_string_equals(key,k[i]))return b.data==h->raw[i].data&&b.size==h->raw[i].size;return false;
}
static bool missing(void*u,uint64_t s,uint64_t g,MarvelCookedBytes f){(void)u;(void)s;(void)g;(void)f;return false;}
static bool defaults(void*u,uint64_t s,uint64_t g){(void)u;(void)s;(void)g;return false;}
static bool visit(void*u,uint64_t c,uint64_t x,uint64_t v){(void)u;(void)c;(void)x;(void)v;return false;}
static bool tick(void*u,uint64_t c,uint64_t v){(void)u;(void)c;(void)v;return false;}
int main(int argc,char**argv){
 assert(argc==5);MarvelCookedBytes engine_bytes=file(argv[1]);MarvelCookedBootEngineSettings engine={0};assert(marvel_cooked_boot_engine_settings(engine_bytes,&engine));
 H h={{file(argv[2]),file(argv[3]),file(argv[4])}};
 MarvelSourceInputRegistryOps ops={&h,content,missing,defaults,visit,tick};
 uint64_t seq=100;MarvelSourceInputRegistry*r=calloc(1,sizeof*r),*legacy=calloc(1,sizeof*legacy),*bad=calloc(1,sizeof*bad);assert(r&&legacy&&bad);
 assert(marvel_source_input_registry_product_ctor(r,1,&seq));
 assert(marvel_source_input_registry_source_list(r,&ops,&seq,1,&engine,h.raw[0]));
 assert(!r->ready&&!r->source_serializing&&r->source_list.count==2&&r->source_list.identity!=r->source_list.items_identity&&r->source_list.item_identity[0]!=r->source_list.item_identity[1]);
 /* Distinct test-only typed cache manager and actual list/set projections;
    no fabricated root/previous original settings callbacks. */
 MarvelSourceObjectCache cache={0};MarvelSourceObjectCacheItem*item[3]={0};
 assert(marvel_source_object_cache_construct(&cache,11,1));
 assert(marvel_source_object_cache_begin(&cache,"global/inputactionsets","InputActionSets",1,&item[0]));
 assert(marvel_source_object_cache_publish(&cache,item[0],&r->source_list,r->source_list.identity,2));
 assert(marvel_source_input_registry_source_select_paths(r,&seq)&&r->source_serializing&&r->path_list_identity&&r->source_paths[0].data==r->source_list.path[0].data);
 assert(marvel_source_input_registry_source_set(r,0,&seq,h.raw[1])&&r->record_count==17&&!r->source_set_count&&!r->ready);
 assert(marvel_source_object_cache_begin(&cache,"inputactions/menu","Menu",3,&item[1])&&item[1]->parent==item[0]);
 assert(marvel_source_object_cache_publish(&cache,item[1],&r->menu,r->set_identity[0],4));
 assert(marvel_source_input_registry_source_add(r,0,&r->menu,r->set_identity[0])&&r->source_set_count==1);
 assert(marvel_source_input_registry_source_set(r,1,&seq,h.raw[2])&&r->record_count==32&&r->source_set_count==1&&!r->ready);
 assert(marvel_source_object_cache_begin(&cache,"inputactions/player","Player",5,&item[2])&&item[2]->parent==item[1]);
 assert(marvel_source_object_cache_publish(&cache,item[2],&r->player,r->set_identity[1],6));
 assert(marvel_source_input_registry_source_add(r,1,&r->player,r->set_identity[1])&&marvel_source_input_registry_source_finish(r));
 assert(r->ready&&!r->source_serializing&&r->source_set_count==2&&cache.loaded.count==3&&cache.stack.count==3);
 assert(marvel_source_input_registry_load(legacy,&ops,&seq,1,&engine,h.raw[0],h.raw[1],h.raw[2]));
 for(unsigned i=0;i<32;i++){assert(r->record[i].identity&&r->record[i].action->name.size==legacy->record[i].action->name.size&&!memcmp(r->record[i].action->name.data,legacy->record[i].action->name.data,r->record[i].action->name.size));}
 #define ROOT() (memset(bad,0,sizeof*bad),marvel_source_input_registry_product_ctor(bad,1,&seq),marvel_source_input_registry_source_list(bad,&ops,&seq,1,&engine,h.raw[0]))
 assert(ROOT()&&!marvel_source_input_registry_source_set(bad,0,&seq,h.raw[1]));
 assert(ROOT()&&marvel_source_input_registry_source_select_paths(bad,&seq)&&!marvel_source_input_registry_source_set(bad,1,&seq,h.raw[2]));
 assert(ROOT()&&marvel_source_input_registry_source_select_paths(bad,&seq)&&!marvel_source_input_registry_source_set(bad,0,&seq,h.raw[2]));
 assert(ROOT()&&marvel_source_input_registry_source_select_paths(bad,&seq)&&marvel_source_input_registry_source_set(bad,0,&seq,h.raw[1])&&!marvel_source_input_registry_source_add(bad,0,&bad->player,bad->set_identity[0]));
 assert(ROOT()&&marvel_source_input_registry_source_select_paths(bad,&seq)&&!marvel_source_input_registry_source_finish(bad));
 assert(ROOT()&&marvel_source_input_registry_source_select_paths(bad,&seq)&&marvel_source_input_registry_source_set(bad,0,&seq,h.raw[1])&&!marvel_source_input_registry_source_add(bad,0,&bad->menu,bad->set_identity[0]+1));
 puts("HOST original three typed sources: actual list2, select paths2, Menu17/2 then Player15/2, 32 original action names equal old typed source, same distinct cache objects/parent chain, six wrong order/object/path/identity/premature negatives PASS");
 for(unsigned i=0;i<3;i++){free(item[i]->children.rows);free(item[i]);free((void*)h.raw[i].data);}free(cache.loaded.rows);free(cache.stack.rows);free((void*)engine_bytes.data);free(r);free(legacy);free(bad);
}
