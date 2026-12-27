/* Actual authorized original MainMenu source, strict source tag/event
   admission and real C cache stack. Host fixture only, no actual Main
   loader/process or source physical control execution. */
#include "marvel_original_main_gamemenu.c"
#include <assert.h>
#include <stdio.h>
#include <zlib.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
 uint8_t raw[2814],b[19221],h[32];assert(fread(raw,1,sizeof raw,f)==sizeof raw&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));
 marvel_source_sha256(raw,sizeof raw,h);
 static const uint8_t sha[32]={0x5c,0x3f,0xf3,0x6f,0xfc,0xb5,0x18,0xf9,0xb7,0x2a,0xd8,0xb0,0xbc,0x82,0xc2,0x82,0xb2,0xc6,0xfa,0x59,0x0b,0x10,0x6b,0x8a,0x62,0x3c,0xb0,0x2c,0x56,0x7f,0x28,0xcc};
 assert(!memcmp(h,sha,32));z_stream s={0};s.next_in=raw;s.avail_in=sizeof raw;s.next_out=b;s.avail_out=sizeof b;
 assert(inflateInit2(&s,-15)==Z_OK&&inflate(&s,Z_FINISH)==Z_STREAM_END&&s.total_in==sizeof raw&&s.total_out==19220&&inflateEnd(&s)==Z_OK);
 MarvelCookedBytes input={b,19220};assert(exact_decoded(input));b[17]^=1;assert(!exact_decoded(input));b[17]^=1;
 static MarvelFrontendNode nodes[38];static MarvelFrontendField fields[512];static MarvelMainMenuReadPlan plan;
 MarvelFrontendMenu m={.nodes=nodes,.capacity=38,.fields=fields,.field_capacity=512};
 static const uint8_t k[]="Menu\\Project\\MainMenu";assert(marvel_cooked_frontend_menu_read((MarvelCookedBytes){k,sizeof k-1},input,&m)&&m.count==38&&m.field_count==479);
 assert(marvel_main_gamemenu_build_read_plan(&plan,&m));size_t counts[7]={0},stack[1024],depth=0;
 size_t spec_count=0;const MarvelOriginalBinaryReaderSpec*spec=marvel_original_binary_reader_specs(&spec_count);
 for(size_t i=0;i<plan.count;i++){
  const MarvelMainMenuReadEvent*e=plan.events+i;assert(e->kind>=1&&e->kind<=6);++counts[e->kind];
  if(e->kind==MMRC_CONTROL_BEGIN||e->kind==MMRC_VALUE_BEGIN){
   size_t found=0;for(size_t j=0;j<spec_count;j++)found+=marvel_cooked_string_equals(e->tag,spec[j].name);
   assert(found==1&&e->mate>i);stack[depth++]=i;
  }else if(e->kind==MMRC_CONTROL_END||e->kind==MMRC_VALUE_END){
   assert(depth&&stack[--depth]==e->mate&&plan.events[e->mate].mate==i);
  }else{
   assert(i&&plan.events[i-1].kind==MMRC_CONTROL_END&&plan.events[i-1].node==e->node);
   if(e->kind==MMRC_CHILD_ADD)assert(depth&&plan.events[stack[depth-1]].kind==MMRC_CONTROL_BEGIN&&plan.events[stack[depth-1]].node==e->parent);
   else assert(!depth&&e->parent==SIZE_MAX);
  }
 }
 assert(!depth&&counts[MMRC_CONTROL_BEGIN]==38&&counts[MMRC_CONTROL_END]==38&&counts[MMRC_VALUE_BEGIN]==counts[MMRC_VALUE_END]&&
   counts[MMRC_ROOT_ADD]==m.roots&&counts[MMRC_ROOT_ADD]+counts[MMRC_CHILD_ADD]==38);
 /* Source mutation of captured same pointer/tag refuses plan. */
 MarvelCookedBytes before=nodes[0].priority_reader;nodes[0].priority_reader=(MarvelCookedBytes){(const uint8_t*)"ParisSerializer.RenderPriorityIDReadWriter",42};
 static MarvelMainMenuReadPlan bad;assert(!marvel_main_gamemenu_build_read_plan(&bad,&m));nodes[0].priority_reader=before;
 /* Actual isolated C cache nonpublication proof. Earlier source stack
    parent, then actual GameMenu stack item before nested load, then real
    child item publication; GameMenu never receives Obj or Time. */
 MarvelSourceObjectCache cache={0};MarvelSourceObjectCacheItem *prior=NULL,*game=NULL,*child=NULL;int obj=1;
 assert(marvel_source_object_cache_construct(&cache,1,2)&&marvel_source_object_cache_begin(&cache,"prior","prior",1,&prior)&&
   marvel_source_object_cache_publish(&cache,prior,&obj,3,2)&&marvel_source_object_cache_begin(&cache,key,"MainMenu",3,&game)&&
   marvel_source_object_cache_begin(&cache,"nested/actual","actual",4,&child)&&marvel_source_object_cache_publish(&cache,child,&obj,4,5));
 MarvelOriginalMainGameMenu r={.cache=&cache,.item=game,.prior_parent=prior,.prior_stack=1,.prior_loaded=1};
 assert(marvel_original_main_gamemenu_owns_unpublished(&r)&&game->children.count==1&&game->children.rows[0]==child&&child->parent==game&&cache.loaded.count==2&&cache.stack.count==3);
 assert(marvel_source_object_cache_publish(&cache,game,&obj,5,6)&&!marvel_original_main_gamemenu_owns_unpublished(&r));
 free(prior->children.rows);free(game->children.rows);free(prior);free(game);free(child);free(cache.loaded.rows);free(cache.stack.rows);
 printf("Actual Main raw2814 decoded19220 source 38 controls / 479 fields / %zu roots; plan %zu events, 38 control enter/end, %zu actual nested value enter/end, %zu root adds and %zu child adds; all exact source reader tags resolved. Isolated actual C GameMenu stack nonpublication and nested parent/child proof, invalid publication rejected; no physical source Read.\n",
   m.roots,plan.count,counts[MMRC_VALUE_BEGIN],counts[MMRC_ROOT_ADD],counts[MMRC_CHILD_ADD]);
}
