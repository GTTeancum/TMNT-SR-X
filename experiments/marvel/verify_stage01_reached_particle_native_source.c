/* Actual original reached ParticleProject typed native projection only.
 * No fake native asset owner, no playback or original actor pool readiness. */
#include "marvel_particle_project_native.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
int main(int argc,char**argv){
 assert(argc>=2);
 for(int i=1;i<argc;i++){
  FILE*f=fopen(argv[i],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
  uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);MarvelCookedBytes source={b,(size_t)n};
  MarvelParticleNativeProject p={0};assert(marvel_particle_native_project_read(source,&p));
  printf("%s native typed source %zu bytes, patterns=%d fields=%zu neutral=%d resources_bound=%d\n",argv[i],source.size,p.project.particlePatternCount,p.field_count,p.omitted_behavior_neutral,p.resources_bound);
  assert(p.exact_decoded&&!p.resources_bound);
  for(int j=0;j<p.project.particlePatternCount;j++){
   const MarvelParticleNativePatternSource*r=p.pattern_source+j;
   printf(" pattern[%d] %.*s start=%.*s idle=%.*s end=%.*s\n",j,
    (int)r->animation_path.size,r->animation_path.data?(const char*)r->animation_path.data:"",
    (int)r->start.size,r->start.data?(const char*)r->start.data:"",
    (int)r->idle.size,r->idle.data?(const char*)r->idle.data:"",
    (int)r->end.size,r->end.data?(const char*)r->end.data:"");
  }
  for(size_t j=0;j<p.field_count;j++){
   const MarvelParticleProjectField*f=p.fields+j;
   if(strcmp(f->owner,"ParticlePattern"))continue;
   if((!strcmp(f->name,"DisappearAtTarget")||!strcmp(f->name,"EndHoldLastFrame")||!strcmp(f->name,"IdleHoldLastFrame")||!strcmp(f->name,"SpawnEmitterOnStartClusterID"))&&f->value.i!=0)printf(" nonneutral %s [%zu] %d\n",f->name,f->ordinal,f->value.i);
   if(((!strcmp(f->name,"StartScale")||!strcmp(f->name,"EndScale"))&&f->value.f[0]!=1.0f)||((!strcmp(f->name,"ScaleSpeed")||!strcmp(f->name,"StartScaleDelay"))&&f->value.f[0]!=0.0f))printf(" nonneutral %s [%zu] %g\n",f->name,f->ordinal,f->value.f[0]);
  }
  marvel_particle_native_project_free(&p);assert(!marvel_particle_native_project_read((MarvelCookedBytes){b,(size_t)n-1},&p));free(b);
 }
}
