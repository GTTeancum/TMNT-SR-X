/* Pure actual original authored GUID census, not runtime registry
 * authority or dynamic source collision decision. Compare complete
 * original Scene rows against each actual typed loose effect source. */
#include "cooked_stage01_catalog.h"
#include "marvel_particle_fx_native.h"
#include "marvel_stage01_attack_fx_input.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv){
 assert(argc>=4&&!(argc&1));MarvelCookedBytes raw=file(argv[1]);
 MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};
 c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);
 c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);
 MarvelCookedSceneData s;assert(marvel_stage01_typed_catalog_read(&c,raw,&s)&&c.object_count==417);
 MarvelCookedGuid*ids=calloc((size_t)(argc-2)/2,sizeof*ids);assert(ids);
 for(int i=2;i<argc;i+=2){
  MarvelCookedBytes b=file(argv[i+1]),key={(const uint8_t*)argv[i],strlen(argv[i])};MarvelCookedGuid id;
  MarvelParticleFXSource p;MarvelStage01AttackFXInput f;
  if(marvel_particle_fx_loose_read(b,1,1,&p))id=p.prefix.id;
  else{assert(marvel_stage01_attack_fx_input_read(b,key,&f));id=f.prefix.id;}
  assert(memcmp(id.identity,(MarvelCookedGuid){0}.identity,16));
  size_t matches=0,loose=0;
  printf("ACTUAL SOURCE %s GUID ",argv[i]);for(size_t k=0;k<16;k++)printf("%02x",id.identity[k]);
  for(size_t k=0;k<c.object_count;k++)if(!memcmp(c.objects[k].common.id.identity,id.identity,16)){
   printf(" AUTHORED %zu TYPE %d NAME %.*s",k,c.objects[k].type,(int)c.objects[k].common.name.size,c.objects[k].common.name.data);++matches;
  }
  for(size_t k=0;k<(size_t)(i-2)/2;k++)if(!memcmp(ids[k].identity,id.identity,16))++loose;
  ids[(i-2)/2]=id;printf(" ACTUAL AUTHORED_MATCHES %zu PRIOR_LOOSE_MATCHES %zu\n",matches,loose);
  free((void*)b.data);
 }
 free(ids);free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)raw.data);return 0;
}
