#include "marvel_particle_fx_native.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct {size_t count;} Context;
static void report(const char*which,size_t i,const MarvelParticleFXSource*s){
 assert(s->count==1&&s->defs[0].delay==0&&s->defs[0].time_limit==0&&s->time_limit==0&&s->start_auto_scroll);
 printf("%s %zu exact source ParticleFX project %.*s, definition Delay=0 TimeLimit=0, source AutoScroll=true\n",
   which,i,(int)s->defs[0].project_key.size,s->defs[0].project_key.data);
}
static bool row(void*u,size_t i,const MarvelCookedObjectPrefix*p,MarvelCookedReader*r){
 if(marvel_cooked_stage01_role_type(p->reader_name)==MARVEL_COOKED_STAGE_PARTICLE_FX){
   MarvelParticleFXSource s={0};assert(marvel_particle_fx_source_read(p,*r,1,1,&s));
   assert(i==174||i==407||i==408);report("Scene ordinal",i,&s);((Context*)u)->count++;
 }
 r->at=r->bytes.size;return true;
}
static bool gm(void*u,size_t g,MarvelCookedGuid i){(void)u;(void)g;(void)i;return true;}
static bool gc(void*u,size_t g,int32_t id,MarvelCookedBytes n,int32_t x){(void)u;(void)g;(void)id;(void)n;(void)x;return true;}
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv){
 assert(argc==3);MarvelCookedBytes scene=file(argv[1]),actor=file(argv[2]);Context c={0};
 MarvelCookedSceneOps ops={.ctx=&c,.read_native_row=row,.group_member=gm,.group_complete=gc};MarvelCookedSceneData d={0};
 assert(marvel_cooked_scene_read(scene,&ops,&d)&&c.count==3);
 MarvelParticleFXSource s={0};assert(marvel_particle_fx_loose_read(actor,1,1,&s));report("Loose actor",0,&s);
 assert(marvel_cooked_string_equals(s.defs[0].project_key,"Particles\\SpawnBin"));
 assert(!marvel_particle_fx_loose_read((MarvelCookedBytes){actor.data,actor.size-1},1,1,&s));
 free((void*)scene.data);free((void*)actor.data);return 0;
}
