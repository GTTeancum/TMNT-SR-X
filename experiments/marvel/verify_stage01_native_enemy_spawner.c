/* Host typed actual source metadata and Enemy.SpawnerHandle cross-joins.
 * Not a stock LvlSpawner, actual animator/Enemy FSM/Scene admission pending. */
#include "marvel_stage01_native_enemy_spawner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static MarvelCookedBytes file(const char *path)
{
    FILE *f=fopen(path,"rb");assert(f&&fseek(f,0,SEEK_END)==0);
    long n=ftell(f);assert(n>0&&fseek(f,0,SEEK_SET)==0);
    uint8_t *b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);
    fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char **argv)
{
    assert(argc==2);
    MarvelCookedBytes sr=file(argv[1]);MarvelCookedSceneData scene;
    MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,.group_capacity=1024,.member_capacity=4096};
    c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);
    c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
    assert(marvel_stage01_typed_catalog_read(&c,sr,&scene));
    LvlObject rows[16]={0};MarvelStage01ActorJoin joins[16]={0};
    MarvelStage01PlacedWriter w={.catalog=&c,.conversion=1,.rows=rows,.joins=joins,.capacity=16};
    size_t count=0,links=0;
    for(size_t i=0;i<c.object_count;++i) {
        const MarvelStage01TypedActor *a=c.objects+i;
        if(a->is_texture||a->type!=MARVEL_COOKED_STAGE_ANIMATED_SPAWNER)continue;
        MarvelStage01EnemySpawnerSource src;
        assert(marvel_stage01_enemy_spawner_source(&c,i,&src)&&marvel_stage01_emit_native_enemy_spawner(&w,i));
        size_t owners=0;
        for(size_t k=0;k<c.object_count;++k)if(marvel_stage01_enemy_spawner_source_owner(&c,k,&src))++owners;
        printf("Spawner %zu original authored idle frame %d, source Enemy owner handles %zu\n",i,src.idle_start,owners);
        links+=owners;++count;
    }
    assert(count==11&&w.count==11);
    printf("Actual 11 source AnimatedEnemySpawner carriers emitted, %zu source Enemy SpawnerHandle GUID joins. No stock pool fallback or live actor claim.\n",links);
    free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)sr.data);
}
