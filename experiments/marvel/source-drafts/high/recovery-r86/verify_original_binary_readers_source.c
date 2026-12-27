/* Actual authorized original bytes and retained dictionary implementation
 * host fixture. Synthetic process/lock authority only; no original native
 * startup, actual ContentManager read, Scene constructor, or guest. */
#include "marvel_original_binary_readers.c"
#include <assert.h>
#include <SDL_thread.h>
static const char*fixture_path;
FILE*tmnx_fopen(const char*path,const char*mode){
 assert(!strcmp(path,"D:/Marvel/ParisSerializers.dll")&&!strcmp(mode,"rb"));
 return fopen(fixture_path,mode);
}
bool marvel_product_global_services_identity_begin(MarvelProductGlobalServices*g){return g&&g->serial;}
bool marvel_product_global_services_identity_end(MarvelProductGlobalServices*g){return g&&g->serial;}
static bool fixture_application(void*u,uint64_t gen,const MarvelStage01NativeBootRuntime*b){
 return u==b&&gen==11;
}
int main(int argc,char**argv){
 assert(argc==2);fixture_path=argv[1];FILE*f=fopen(fixture_path,"rb");assert(f);
 uint8_t*b=malloc(MARVEL_BINARY_ASSEMBLY_SIZE+1),h[32];
 assert(b&&fread(b,1,MARVEL_BINARY_ASSEMBLY_SIZE,f)==MARVEL_BINARY_ASSEMBLY_SIZE&&fgetc(f)==EOF&&feof(f)&&!ferror(f)&&!fclose(f));
 assert(marvel_original_binary_reader_assembly_verify((MarvelCookedBytes){b,MARVEL_BINARY_ASSEMBLY_SIZE},h));
 b[247126]^=1;assert(!marvel_original_binary_reader_assembly_verify((MarvelCookedBytes){b,MARVEL_BINARY_ASSEMBLY_SIZE},h));b[247126]^=1;
 assert(!marvel_original_binary_reader_assembly_verify((MarvelCookedBytes){b,MARVEL_BINARY_ASSEMBLY_SIZE-1},h));
 assert(!marvel_original_binary_reader_assembly_verify((MarvelCookedBytes){b,MARVEL_BINARY_ASSEMBLY_SIZE+1},h));free(b);
 static MarvelStage01NativeBootRuntime boot;static MarvelProductGlobalServices g;
 static MarvelProductProcessCtor p;uint64_t serial=14;
 const MarvelProductProcessCtorOps ops={.ctx=&boot,.owns_application=fixture_application};
 g.generation=11;g.serial=&serial;
 p=(MarvelProductProcessCtor){.source=&ops,.globals=&g,.boot=&boot,.generation=11,.serial=&serial,.prepared=true,.source_working_directory="D:/"};
 MarvelOriginalBinaryReaders provision={0};assert(marvel_original_binary_readers_prepare(&provision,&p)&&!live(&provision)&&!provision.constructed);
 p.thread=SDL_ThreadID();assert(live(&provision));
 MarvelOriginalBinaryReaders r={.process=&p,.generation=11,.prepared=true,.constructed=true,.manager_identity=12,.readwriters_identity=13,.linked_types_identity=14};
 r.readwriters=calloc(MARVEL_BINARY_READER_COUNT,sizeof *r.readwriters);
 r.linked_types=calloc(MARVEL_BINARY_READER_COUNT,sizeof *r.linked_types);
 assert(r.readwriters&&r.linked_types&&!register_readers(&r));
 assert(original_assembly_load(&r)&&r.assembly_loaded&&r.assembly_identity==15&&!original_assembly_load(&r));
 assert(register_readers(&r)&&!register_readers(&r)&&r.count==399&&r.linked_count==399&&serial==414);
 size_t n=0;const MarvelOriginalBinaryReaderSpec *s=marvel_original_binary_reader_specs(&n);
 unsigned game=0,engine=0;
 for(size_t i=0;i<n;i++){
  const MarvelOriginalBinaryReader*x=r.readwriters[i];
  assert(x->identity==16+i&&x->source==s+i&&r.linked_types[i]==x&&marvel_original_binary_readers_owns_registered(&r,x));
  game+=s[i].linked_assembly==1;engine+=s[i].linked_assembly==2;
  for(size_t j=0;j<i;j++)assert(s[i].type_def!=s[j].type_def&&
   (s[i].linked_assembly!=s[j].linked_assembly||s[i].linked_type_def!=s[j].linked_type_def));
 }
 assert(n==399&&game==204&&engine==195);
 static const uint8_t en[]="ParisSerializer.EngineSettingsReadWriter", sc[]="ParisSerializer.Scene2dReadWriter";
 MarvelCookedBytes e={en,sizeof en-1},z={sc,sizeof sc-1};
 const MarvelOriginalBinaryReader*x=reader(&r,e,286,2951),*y=reader(&r,z,386,2599);
 assert(marvel_original_binary_readers_linked_type(&r,2,2876)&&!marvel_original_binary_readers_linked_type(&r,3,2876));
 assert(x&&y&&x!=y&&marvel_original_binary_readers_linked_type(&r,2,2599)==&y->linked_type&&reader(&r,z,386,2599)==y&&!reader(&r,z,386,2951)&&!reader(&r,e,386,2599)&&!reader(&r,z,186,2599));
 MarvelOriginalBinaryReader corrupt=*y;
 assert(!marvel_original_binary_readers_owns_registered(&r,&corrupt));
 r.engine_reader=x;r.engine_read=true;assert(marvel_original_binary_readers_owns_engine(&r));
 ++p.generation;assert(!marvel_original_binary_readers_owns_engine(&r));--p.generation;
 for(size_t i=0;i<n;i++)free(r.readwriters[i]);free(r.readwriters);free(r.linked_types);
 printf("Exact source assembly519680 SHA, mutated/truncated/extended rejects; isolated actual C reader registry399 separate objects, 204 Game/195 ParisEngine linked Types, distinct identity/token lookup and invalid type/foreign owner/generation rejects. Synthetic host process authority only.\n");
}
