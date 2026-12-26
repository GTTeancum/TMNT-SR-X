#include "marvel_postboot_menu_cache_identity.h"
#include "cooked_stage01_frontend_menu.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* Host index-unit fixture + four actual independently decoded typed
 * CharacterSelectPanel source objects. Numeric identities below are
 * deliberately fixture identities only (no product source registry). */
static MarvelCookedBytes bytes(const char*base,const char*name){
 char path[1024];int q=snprintf(path,sizeof path,"%s/%s.decoded",base,name);assert(q>0&&(size_t)q<sizeof path);
 FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};
}
static MarvelFrontendMenu typed(MarvelCookedBytes b,const char*key){
 MarvelFrontendMenu m={.nodes=calloc(128,sizeof *m.nodes),.fields=calloc(2048,sizeof *m.fields),.capacity=128,.field_capacity=2048};
 assert(m.nodes&&m.fields&&marvel_cooked_frontend_menu_read((MarvelCookedBytes){(const uint8_t*)key,strlen(key)},b,&m));return m;
}
int main(int argc,char**argv){
 assert(argc==2);
 const char*root="Menu/Project/CharacterSelect",*panel="Menu/Project/CharacterSelectPanel";
 MarvelPostbootMenuCacheIndex index={0},bad={0};size_t found=SIZE_MAX;
 uint64_t manager=900,other=901;
 MarvelCookedBytes rb=bytes(argv[1],"CharacterSelect");
 MarvelFrontendMenu r=typed(rb,"Menu\\Project\\CharacterSelect");assert(r.count==39&&r.field_count==294);
 assert(marvel_postboot_menu_index_publish(&index,manager,root,100,0));
 assert(marvel_postboot_menu_index_find(&index,manager,root,&found)&&found==0&&index.rows[found].object==100);
 assert(!marvel_postboot_menu_index_publish(&index,manager,root,101,0)); /* ordinary hit must not create */
 assert(marvel_postboot_menu_index_find(&index,other,root,&found)&&found==SIZE_MAX);
 MarvelCookedBytes raw[4];MarvelFrontendMenu panels[4];static const size_t ord[]={3,7,11,15};
 for(size_t j=0;j<4;j++){
  const MarvelFrontendNode*n=r.nodes+ord[j];const MarvelFrontendField*f=marvel_cooked_frontend_field(&r,ord[j],"MenuPath");
  assert(marvel_cooked_string_equals(n->base.reader_name,"ParisSerializer.SubMenuControlReadWriter"));
  assert(f&&f->kind==MARVEL_FRONTEND_STRING&&marvel_cooked_string_equals(f->value.text,"Menu\\Project\\CharacterSelectPanel"));
  uint64_t setter=200+ord[j],id=300+j;
  assert(marvel_postboot_menu_index_force_remove(&index,manager,panel,setter));
  assert(marvel_postboot_menu_index_find(&index,manager,panel,&found)&&found==SIZE_MAX);
  if(j){assert(index.rows[j].object==id-1&&!index.rows[j].current);assert(index.rows[j].source_setter==200+ord[j-1]);}
  raw[j]=bytes(argv[1],"CharacterSelectPanel");panels[j]=typed(raw[j],"Menu\\Project\\CharacterSelectPanel");
  assert(panels[j].count==18&&panels[j].field_count==150&&panels[j].source.data==raw[j].data);
  for(size_t k=0;k<j;k++)assert(raw[k].data!=raw[j].data&&raw[k].size==raw[j].size&&!memcmp(raw[k].data,raw[j].data,raw[j].size)&&
      panels[k].nodes!=panels[j].nodes&&panels[k].fields!=panels[j].fields);
  assert(marvel_postboot_menu_index_publish(&index,manager,panel,id,setter));
  assert(marvel_postboot_menu_index_find(&index,manager,panel,&found)&&found==j+1&&index.rows[found].object==id);
  assert(!marvel_postboot_menu_index_force_remove(&index,manager,panel,setter)); /* exact same source setter cannot issue second ctor */
  assert(!marvel_postboot_menu_index_publish(&index,manager,panel,id+100,0)); /* ordinary current object identity retained */
  printf("actual source panel ordinal%zu 18/150; fixture new object%llu prior lookup removed\n",ord[j],(unsigned long long)id);
 }
 assert(index.count==5&&index.rows[0].current&&index.rows[4].current);
 for(size_t j=1;j<=3;j++)assert(!index.rows[j].current&&index.rows[j].object==299+j);
 assert(!marvel_postboot_menu_index_force_remove(&index,manager,panel,999)); /* capacity */
 assert(marvel_postboot_menu_index_publish(&bad,manager,panel,10,20));
 assert(!marvel_postboot_menu_index_publish(&bad,other,root,10,21)); /* duplicate object */
 assert(!marvel_postboot_menu_index_publish(&bad,other,root,11,20)); /* duplicate setter */
 assert(marvel_postboot_menu_index_force_remove(&bad,manager,panel,21));
 /* Deliberately no publish: failed source load cannot reconstruct old cache hit. */
 assert(marvel_postboot_menu_index_find(&bad,manager,panel,&found)&&found==SIZE_MAX&&bad.count==1&&bad.rows[0].object==10&&!bad.rows[0].current);
 for(size_t j=0;j<4;j++){free(panels[j].nodes);free(panels[j].fields);free((void*)raw[j].data);}
 free(r.nodes);free(r.fields);free((void*)rb.data);
 puts("Actual four distinct original typed source buffers + ordinary lookup/force-remove/failed-load/duplicate identity logical index HOST PASS. No source manager or guest activated.");
}
