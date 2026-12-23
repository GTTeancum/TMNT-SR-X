/* Host original Scene2d typed census: source Character.Init AddPool calls,
 * not completed pools or native room admission. */
#include "cooked_stage01_catalog.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char **argv)
{
    assert(argc==2);
    FILE *f=fopen(argv[1],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);
    uint8_t *b=malloc((size_t)n);assert(n>0&&b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
    MarvelCookedSceneData sd;MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
    c.objects=calloc(c.object_capacity,sizeof*c.objects);c.fields=calloc(c.field_capacity,sizeof*c.fields);
    c.groups=calloc(c.group_capacity,sizeof*c.groups);c.members=calloc(c.member_capacity,sizeof*c.members);
    assert(c.objects&&c.fields&&c.groups&&c.members);
    assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&sd));
    static const char *const keys[]={"DeathFXPath","PreDeathFXPath","HealthRegenFXPath"};
    unsigned counts[3]={0};
    for(size_t i=0;i<c.object_count;i++)
        for(unsigned k=0;k<3;k++) {
            const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(&c,c.objects+i,"Character",keys[k]);
            if(f&&f->kind==MARVEL_ROLE_STRING&&f->value.text[0].size) {
                assert((k==0&&marvel_cooked_string_equals(f->value.text[0],"FX\\SpawnBin"))||
                    (k==2&&marvel_cooked_string_equals(f->value.text[0],"FX\\HealthRegen")));
                counts[k]++;
            }
        }
    assert(counts[0]==12&&counts[1]==0&&counts[2]==224);
    printf("Actual Stage01 source Character.Init: SpawnBin %u, HealthRegen %u, no PreDeathFX; original size5 persistent AddPool requests only\n",counts[0],counts[2]);
    free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);
    return 0;
}
