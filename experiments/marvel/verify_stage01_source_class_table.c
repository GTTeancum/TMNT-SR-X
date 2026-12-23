/* Actual typed original emitted class census and source enum IDs, not
 * actual native FSM visits or combat. */
#include "marvel_stage01_source_class_owner.h"
#include "marvel_stage01_enemy_local_attacks.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv)
{
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
    uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);
    MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};
    c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);
    c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
    MarvelCookedSceneData scene;assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,n},&scene));
    size_t actors=0,ids=0,unresolved=0;
    for(size_t i=0;i<c.object_count;++i){
        const MarvelStage01TypedActor*a=c.objects+i;unsigned count=marvel_stage01_source_class_state_count(a->type);
        if(!count)continue;
        ++actors;
        for(unsigned j=0;j<count;++j)assert(marvel_stage01_source_class_state_name(a->type,j));
        assert(!marvel_stage01_source_class_state_name(a->type,count));
        for(size_t j=0;j<a->field_count;++j){const MarvelCookedRoleField*v=c.fields+a->first_field+j;
            if(v->kind==MARVEL_ROLE_STRING&&v->width==2&&!strcmp(v->owner,"EnemyAttackSettings")&&!strcmp(v->name,"EnemyAttackState")){
                ++ids;
                if(marvel_stage01_source_attack_state_index(a->type,v->value.text[1])<0){
                    ++unresolved;
                    if(v->value.text[1].size)printf("Unresolved original state @%zu %.*s\n",i,(int)v->value.text[1].size,v->value.text[1].data);
                }
            }
        }
    }
    assert(actors==224);
    assert(marvel_stage01_source_attack_state_index(MARVEL_COOKED_STAGE_ENEMY,(MarvelCookedBytes){(const uint8_t*)"GrabAttack",10})==6);
    assert(marvel_stage01_source_attack_state_index(MARVEL_COOKED_STAGE_BEETLE,(MarvelCookedBytes){(const uint8_t*)"ElectroBeam (Beetle)",20})==9);
    printf("%zu actual authored class main source FSM tables, %zu authored attack-state IDs, %zu unresolved retained; no FSM execution.\n",actors,ids,unresolved);
    free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;
}
