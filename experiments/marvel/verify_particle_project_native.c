#include "marvel_particle_project_native.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 return (MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv){
 assert(argc==4);
 const int e[]={1,3,1},ep[]={2,4,2},pp[]={30,23,29};
 for(int i=1;i<argc;i++){
  MarvelCookedBytes b=file(argv[i]);MarvelParticleNativeProject p={0};
  assert(marvel_particle_native_project_read(b,&p));
  assert(p.project.emitterInstanceCount==e[i-1]&&p.project.emitterPatternCount==ep[i-1]&&p.project.particlePatternCount==pp[i-1]);
  assert(p.omitted_behavior_neutral);
  assert(p.library.projects==&p.project&&p.library.patternSets==p.pattern_sets&&!p.resources_bound);
  size_t paths=0;
  for(size_t j=0;j<(size_t)p.project.particlePatternCount;j++)if(p.pattern_source[j].animation_path.size){assert(p.patterns[j].animSet[0]);paths++;}
  printf("Actual typed native particle project %d: bytes=%zu emitters=%d emitter patterns=%d instances=%zu particle patterns=%d retained fields=%zu animation load visits=%zu (no live owner)\n",
   i,b.size,p.project.emitterInstanceCount,p.project.emitterPatternCount,p.instance_count,p.project.particlePatternCount,p.field_count,paths);
  marvel_particle_native_project_free(&p);
  assert(!marvel_particle_native_project_read((MarvelCookedBytes){b.data,b.size-1},&p));
  free((void*)b.data);
 }
}
