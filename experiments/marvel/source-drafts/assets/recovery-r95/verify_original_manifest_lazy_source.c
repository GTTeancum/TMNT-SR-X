/* Test-only host source process scope. Real original file stream and actual
 * leaf invocation; fixture process/manager/source static IDs are NOT a
 * product original root, native guest, or live source manager claim. */
#include "marvel_original_manifest_files.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Fixture {const char*path;FILE*file;MarvelCookedBytes raw;unsigned phase,opens,closes,registrations,visits;} Fixture;
static bool visit(void*u,const MarvelOriginalManifestFiles*m,uint64_t process,uint64_t manager,uint64_t gen,const char*cwd,const char*path,bool first){
 Fixture*f=u;if(process!=31||gen!=33||(manager!=32&&manager!=34)||strcmp(cwd,"D:/")||strncmp(path,"D:/Content/",11))return false;
 if(first?f->phase!=0||m->initialized:f->phase!=3||!m->initialized)return false;
 f->visits++;return true;
}
static bool read_manifest(void*u,MarvelOriginalManifestFiles*m,uint64_t manager,const char*key,MarvelCookedBytes*out,uint64_t*id){
 Fixture*f=u;assert(m->process==31&&m->generation==33&&manager==32&&f->phase==0&&!strcmp(key,"manifest.json")&&!f->file);
 f->file=fopen(f->path,"rb");assert(f->file&&!fseek(f->file,0,SEEK_END));long n=ftell(f->file);assert(n==164660);rewind(f->file);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f->file)==(size_t)n&&fgetc(f->file)==EOF&&feof(f->file)&&!ferror(f->file));
 f->raw=(MarvelCookedBytes){b,(size_t)n};*out=f->raw;*id=35;f->phase=1;f->opens++;return true;
}
static bool owns_read(void*u,const MarvelOriginalManifestFiles*m,uint64_t manager,const char*key,MarvelCookedBytes b,uint64_t id){
 Fixture*f=u;return m->process==31&&manager==32&&!strcmp(key,"manifest.json")&&id==35&&f->phase==1&&f->file&&b.data==f->raw.data&&b.size==f->raw.size&&feof(f->file)&&!ferror(f->file);
}
static bool close_read(void*u,MarvelOriginalManifestFiles*m,uint64_t manager,MarvelCookedBytes b,uint64_t id){
 Fixture*f=u;assert(owns_read(u,m,manager,"manifest.json",b,id)&&!fclose(f->file));f->file=NULL;free((void*)b.data);f->raw=(MarvelCookedBytes){0};f->phase=2;f->closes++;return true;
}
static bool register_static(void*u,MarvelOriginalManifestFiles*m,uint64_t process,uint64_t gen,uint64_t*out){
 Fixture*f=u;assert(process==31&&gen==33&&f->phase==2&&!f->file&&!f->raw.data&&m->index.text&&m->index.slots&&m->index.count==0&&!m->identity);
 *out=36;f->phase=3;f->registrations++;return true;
}
static bool owns_static(void*u,const MarvelOriginalManifestFiles*m,uint64_t process,uint64_t gen,uint64_t id){
 Fixture*f=u;return f->phase==3&&process==31&&gen==33&&id==36&&m->identity==36&&m->index.count==2979&&m->index.rooted_count==48;
}
int main(int argc,char**argv){
 assert(argc==2);Fixture f={.path=argv[1]};MarvelOriginalManifestFiles m={0};MarvelOriginalManifestFilesOps ops={&f,visit,read_manifest,owns_read,close_read,register_static,owns_static};bool x=false;
 assert(marvel_original_manifest_file_exists(&m,&ops,31,32,33,"D:/","D:/Content/Global/EngineSettings.zpbn",&x)&&x);
 assert(m.initialized&&m.index.count==2979&&f.opens==1&&f.closes==1&&f.registrations==1);
 assert(marvel_original_manifest_file_exists(&m,&ops,31,34,33,"D:/","D:/Content/BG/Prologue/Main01.zpbn",&x)&&!x);
 assert(marvel_original_manifest_file_exists(&m,&ops,31,34,33,"D:/","D:/Content/BG/Prologue/Main01.zxnb",&x)&&x);
 assert(marvel_original_manifest_file_exists(&m,&ops,31,32,33,"D:/","D:/Content/BG/Prologue/Main00.zjson",&x)&&!x);
 assert(f.visits==4&&f.opens==1&&f.closes==1&&f.registrations==1);
 assert(!marvel_original_manifest_file_exists(&m,&ops,99,34,33,"D:/","D:/Content/BG/Prologue/Main01.zxnb",&x));
 assert(!marvel_original_manifest_file_exists(&m,&ops,31,34,99,"D:/","D:/Content/BG/Prologue/Main01.zxnb",&x));
 /* Test process ends; production static has no per-context release API. */
 marvel_original_manifest_index_release(&m.index);
 printf("Host test-only process chronology: actual original stream Open/EOF/Deserialize/Close once, static registration before 2979 Adds, 4 Contains across 2 test manager IDs, wrong process/gen refused. No native source root.\n");
}
