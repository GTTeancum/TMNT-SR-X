/* Exact authored source wave/Spawner association and InitState input
 * census. Not actual native FSM state execution or source scene admission. */
#include "marvel_stage01_enemy_initial_state.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv)
{
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);
 MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};
 c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);
 c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);MarvelCookedSceneData s;
 assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,n},&s));
 size_t counts[8]={0},actors=0,spawners=0,triggers=0,unavailable=0;
 for(size_t i=0;i<c.object_count;++i)if(marvel_stage01_typed_scalar(&c,c.objects+i,"Enemy","SpawnerHandle")){
    MarvelStage01EnemyInitialState v;++actors;
    if(!marvel_stage01_enemy_initial_state_source(&c,i,&v)){++unavailable;continue;}
    assert(v.source_initial_state<8);++counts[v.source_initial_state];if(v.spawner_resolves)++spawners;if(v.camblock_source)++triggers;
    if(v.source_initial_state==7)printf("Source initial Idle ordinal %zu %.*s\n",i,(int)v.actor->common.name.size,v.actor->common.name.data);
 }
 assert(actors==211);
 printf("%zu source Enemy rows, %zu actual spawner refs, %zu CameraBlock wave group matches, states Hidden=%zu CamBlock=%zu Visibility=%zu Idle=%zu, %zu unresolved source association.\n",
   actors,spawners,triggers,counts[0],counts[1],counts[2],counts[7],unavailable);
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return unavailable?1:0;
}
