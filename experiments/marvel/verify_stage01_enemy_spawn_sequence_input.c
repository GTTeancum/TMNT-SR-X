/* Original Scene row IDs + actual strict global SpawnSequence catalog.
 * Data/reference proof, not native player construction or action execution. */
#include "marvel_stage01_enemy_spawn_sequence_input.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p)
{FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};}
int main(int argc,char**argv)
{
 assert(argc==3);MarvelCookedBytes scene=file(argv[1]),seq=file(argv[2]);
 MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};
 c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);
 c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
 MarvelCookedSceneData s;assert(marvel_stage01_typed_catalog_read(&c,scene,&s));
 MarvelCookedSpawnSequences cat={.row_capacity=500,.action_capacity=2000,.field_capacity=5000};
 cat.rows=calloc(cat.row_capacity,sizeof *cat.rows);cat.actions=calloc(cat.action_capacity,sizeof *cat.actions);cat.fields=calloc(cat.field_capacity,sizeof *cat.fields);
 assert(marvel_cooked_spawn_sequence_catalog_read(seq,&cat)&&cat.row_count==309);
 size_t actors=0,refs=0,found=0,missing=0,empty=0,active=0,actions=0,invuln=0,max=0,local=0;
 for(size_t i=0;i<c.object_count;++i){
    const MarvelStage01TypedActor*a=c.objects+i;
    if(!marvel_stage01_typed_scalar(&c,a,"Enemy","SpawnSequences"))continue;
    MarvelCookedGuid ids[100];MarvelStage01EnemySpawnSequenceInput v;
    assert(marvel_stage01_enemy_spawn_sequence_input(&c,i,ids,100,&v));
    assert(marvel_stage01_enemy_spawn_sequence_input_matches(&v));
    ++actors;if(v.count>max)max=v.count;refs+=v.count;
    if(memcmp(v.local_attack_reference->value.guid[0].identity,(MarvelCookedGuid){0}.identity,16))++local;
    bool yes=false;
    for(size_t k=0;k<v.count;++k){
       if(!memcmp(ids[k].identity,(MarvelCookedGuid){0}.identity,16)){++empty;continue;}
       const MarvelSpawnSequenceSource*r=marvel_cooked_spawn_sequence_catalog_find(&cat,ids+k);
       if(!r){++missing;continue;}
       ++found;yes=true;actions+=r->action_count;
       for(size_t j=0;j<r->action_count;++j){
         const MarvelSpawnActionSource*ac=cat.actions+r->first_action+j;
         if(marvel_cooked_string_equals(ac->tag,"ParisSerializer.SpawnInvulnerabilityActionReadWriter"))++invuln;
       }
    }
    if(yes)++active;
    if(v.count){ids[0].identity[0]^=1;assert(!marvel_stage01_enemy_spawn_sequence_input_matches(&v));}
 }
 assert(actors==211);
 printf("%zu exact Enemy source SpawnSequenceLists (%zu nonnull players), %zu refs, %zu exact found/%zu missing/%zu empty, max %zu rows per actor, %zu shared action occurrences incl %zu invulnerability; %zu actual nonempty local SpawnSequenceAttackID.\n",actors,active,refs,found,missing,empty,max,actions,invuln,local);
 free(cat.rows);free(cat.actions);free(cat.fields);free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)scene.data);free((void*)seq.data);return 0;
}
