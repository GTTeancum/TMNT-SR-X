/* Actual typed original Scene common Character wire-only projection.
 * No effective class owner, no native Enemy class/body/Init claim. */
#include "marvel_stage01_native_common_character.h"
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
    size_t enemies=0,breakables=0;
    for(size_t i=0;i<c.object_count;++i) {
        const MarvelStage01TypedActor *a=c.objects+i;
        if(a->is_texture)continue;
        bool enemy=a->type==MARVEL_COOKED_STAGE_ENEMY||a->type==MARVEL_COOKED_STAGE_ENEMY_RUSHER||
            a->type==MARVEL_COOKED_STAGE_TROOPER_SHIELD||a->type==MARVEL_COOKED_STAGE_BEETLE;
        bool breakable=a->type==MARVEL_COOKED_STAGE_BREAKABLE||a->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE;
        if(!enemy&&!breakable)continue;
        MarvelStage01WireCharClass wire={0};
        if(!marvel_stage01_project_catalog_wire_charclass(&c,i,&wire)){
            fprintf(stderr,"wire native common Character source projection refused row %zu\n",i);return 2;
        }
        assert(wire.accepted&&wire.serialized.collisionBox.w>0&&wire.serialized.collisionBox.h>0);
        CharClass full;
        assert(!marvel_stage01_complete_common_charclass(&wire,NULL,&full));
        if(enemy)++enemies;else ++breakables;
    }
    assert(enemies==211&&breakables==13);
    printf("Actual original serialized native common Character fields projected for %zu enemies + %zu breakables; missing effective class/global source lease refused complete class.\n",enemies,breakables);
    free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)sr.data);
}
