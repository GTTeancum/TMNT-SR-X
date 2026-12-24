/* Actual original typed Rocket attached/detached ParticleProject, exact
 * start cluster reference and sidecar projection; no fake runtime emission. */
#include "marvel_particle_project_native.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv){assert(argc==3);for(int i=1;i<=2;i++){
 MarvelCookedBytes b=file(argv[i]);MarvelParticleNativeProject p={0};assert(marvel_particle_native_project_read(b,&p)&&p.exact_decoded&&p.omitted_behavior_neutral&&!p.resources_bound&&p.project.particlePatternCount==3&&p.library.sourceStartEmitterClusters==p.source_start_emitter_clusters);
 size_t matches=0;for(int j=0;j<p.project.particlePatternCount;j++){
  int32_t id=p.source_start_emitter_clusters[j];assert(id==(i==2&&j==0?1:0));
  if(id>0)for(int k=0;k<p.project.emitterInstanceCount;k++)if(p.emitters[k].clusterId==id){printf("source pattern%d cluster%d -> emitter instance%d pattern%d\n",j,id,k,p.emitters[k].patternId);++matches;}
 }
 if(i==1)assert(matches==0);else assert(matches>0);
 printf("actual typed Rocket project %zu bytes, %zu matching original start-emitter references, represented exact original metadata, no runtime emit\n",b.size,matches);
 marvel_particle_native_project_free(&p);assert(!marvel_particle_native_project_read((MarvelCookedBytes){b.data,b.size-1},&p));free((void*)b.data);}
}
