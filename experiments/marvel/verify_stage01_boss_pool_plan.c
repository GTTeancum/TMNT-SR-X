/* Actual typed original source pool requests; pure source plan only.
 * No native pool or actor initialization is claimed by this test. */
#include "marvel_stage01_instanced_group_pool.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv)
{
    assert(argc==2);FILE*f=fopen(argv[1],"rb");
    assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
    uint8_t*data=malloc(n);assert(data&&fread(data,1,n,f)==(size_t)n);fclose(f);
    MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};
    c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);
    c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
    MarvelCookedSceneData scene;assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){data,n},&scene));
    MarvelStage01BossPoolPlanRow p[6];size_t total;
    assert(marvel_stage01_boss_pool_plan(&c,28,p,&total)&&total==100);
    const size_t order[]={349,347,345,350,346,348},count[]={16,16,22,22,12,12};
    for(size_t i=0;i<6;++i){assert(p[i].source_ordinal==order[i]&&p[i].final_count==count[i]);
        printf("Source Enemy ordinal %zu exact per-member AddPool growth => %zu detached bodies\n",p[i].source_ordinal,p[i].final_count);}
    assert(!marvel_stage01_boss_pool_plan(&c,29,p,&total));
    /* Mutation of actual source group's membership is not equivalent. */
    for(size_t i=0;i<c.group_count;++i)if(marvel_cooked_string_equals(c.groups[i].name,"#Boss_wave4P")){
        const size_t first=c.groups[i].first_member;MarvelCookedGuid original=c.members[first];
        c.members[first]=c.members[first+1];assert(!marvel_stage01_boss_pool_plan(&c,28,p,&total));
        c.members[first]=original;break;}
    assert(marvel_stage01_boss_pool_plan(&c,28,p,&total)&&total==100);
    puts("Original 6 distinct SceneInstance pool source keys, 100 source-authored detached clone requests; no native registrations claimed.");
    free(c.objects);free(c.fields);free(c.groups);free(c.members);free(data);return 0;
}
