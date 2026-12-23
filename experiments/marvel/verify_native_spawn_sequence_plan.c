/* Actual strict Scene source + real original SpawnSequence global source
 * tables. Independent pre-spawn raw action reference plan only, no fake
 * class execution/actor registration. */
#include "marvel_native_spawn_sequence_owner.h"
#include "marvel_stage01_enemy_spawn_sequence_input.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define B(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1u}
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};}
static bool source(void*u,MarvelCookedBytes key,MarvelCookedBytes b,uint64_t g){const MarvelCookedBytes*actual=u;return g==1&&marvel_cooked_string_equals(key,"SpawnSequences\\SpawnSequences")&&b.data==actual->data&&b.size==actual->size;}
typedef struct Tag {MarvelCookedBytes tag;size_t prefix,first;} Tag;
int main(int argc,char**argv){assert(argc==3);MarvelCookedBytes scene=file(argv[1]),seq=file(argv[2]);
 MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);MarvelCookedSceneData s;assert(marvel_stage01_typed_catalog_read(&c,scene,&s));
 const MarvelNativeSpawnSequenceOps ops={.ctx=&seq,.owns_source=source};MarvelNativeSpawnSequenceOwner o={0};uint64_t serial=1;assert(marvel_native_spawn_sequence_prepare(&o,&ops,B("SpawnSequences\\SpawnSequences"),seq,1,&serial));assert(o.catalog.row_count==309&&o.catalog.action_count==1395&&o.catalog.field_count==3046);
 size_t actors=0,players=0,actions=0,invuln=0,prefix=0,triggerfirst=0,notrigger=0,refs=0;Tag tags[32]={0};size_t tc=0;
 for(size_t i=0;i<c.object_count;i++){
  const MarvelStage01TypedActor*a=c.objects+i;if(!marvel_stage01_typed_scalar(&c,a,"Enemy","SpawnSequences"))continue;
  MarvelCookedGuid ids[100];MarvelStage01EnemySpawnSequenceInput v;assert(marvel_stage01_enemy_spawn_sequence_input(&c,i,ids,100,&v));assert(marvel_stage01_enemy_spawn_sequence_input_matches(&v));
  const MarvelSpawnActionSource **list=NULL;size_t n,m;assert(marvel_native_spawn_sequence_plan(&o,ids,v.count,&list,&n,&m));actors++;refs+=m;
  if(!m){assert(!list&&!n);continue;}players++;actions+=n;bool pre=true,has_trigger=false;
  for(size_t j=0;j<n;j++){
   const MarvelSpawnActionSource*ac=list[j];assert(ac>=o.catalog.actions&&ac<o.catalog.actions+o.catalog.action_count);
   if(marvel_cooked_string_equals(ac->tag,"ParisSerializer.SpawnInvulnerabilityActionReadWriter"))invuln++;
   if(marvel_cooked_string_equals(ac->tag,"ParisSerializer.SpawnTriggerActionReadWriter")){if(!j)triggerfirst++;pre=false;has_trigger=true;}
   if(!pre)continue;
   prefix++;size_t k=0;for(;k<tc;k++)if(ac->tag.size==tags[k].tag.size&&!memcmp(ac->tag.data,tags[k].tag.data,ac->tag.size))break;
   if(k==tc){assert(tc<32);tags[tc++].tag=ac->tag;}tags[k].prefix++;if(!j)tags[k].first++;
  }
  if(!has_trigger)notrigger++;
  free(list);
 }
 assert(actors==211&&players==129&&refs==143&&actions==443&&invuln==23&&prefix==15&&triggerfirst==116&&notrigger==0);
 printf("Actual Enemy source plans %zu actors, %zu players, %zu shared action refs after source AddRange/trigger removal, %zu invulnerability occurrences, %zu before trigger, %zu trigger-first, %zu no-trigger.\n",actors,players,actions,invuln,prefix,triggerfirst,notrigger);
 for(size_t i=0;i<tc;i++)printf("  %.*s possible prefix %zu first %zu\n",(int)tags[i].tag.size,tags[i].tag.data,tags[i].prefix,tags[i].first);
 assert(marvel_native_spawn_sequence_release(&o));free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)scene.data);free((void*)seq.data);return 0;}
