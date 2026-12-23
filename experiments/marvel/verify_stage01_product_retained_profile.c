/* Distinct source-owned native metadata artifact must not enter default
 * stock room-slot API. Only explicit product version retained exact
 * Level+Stage lease can qualify metadata framing; no runtime actors. */
#include "level-stage-retained-admission.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
static uint8_t *file(const char *path,size_t *n)
{
    FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));
    long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));*n=(size_t)z;
    uint8_t*b=malloc(*n);assert(b&&fread(b,1,*n,f)==*n);fclose(f);return b;
}
int main(int argc,char **argv)
{
    assert(argc==3);
    size_t n,sn;uint8_t *level=file(argv[1],&n),*stage=file(argv[2],&sn);
    MarvelProductLevelView view;assert(marvel_product_level_profile_parse(level,n,&view));
    assert(marvel_product_level_match_source_stamp(&view,MARVEL_PRODUCT_SOURCE_NATIVE_STAGE,stage,sn));
    const char *path="level/Level01_story.lvl";
    MarvelExpectedStageLease room={"stage/Level/Scene2d/Level01/Level01.stg",stage,sn};
    MarvelLevelStageAdmission a={.expected_level={path,level,n},.expected_rooms=&room,.expected_room_count=1,.native_room_limit=1};
    assert(!marvel_room_exit_load_blob_slots(level,n,1,NULL,0)&&!marvel_level_stage_admit_level(&a,path,level,n));
    a.expected_level_version=LVL_VERSION_MARVEL;
    assert(marvel_level_stage_admit_level(&a,path,level,n));
    const LvlRoom *actual=(const LvlRoom*)(level+view.header->roomsOffset);
    assert(marvel_level_stage_admit_room(&a,level,n,0,actual->stagePath,stage,sn));
    stage[0]^=1;assert(!marvel_product_level_match_source_stamp(&view,MARVEL_PRODUCT_SOURCE_NATIVE_STAGE,stage,sn));
    stage[0]^=1;
    marvel_level_stage_revoke(&a);assert(!a.admitted&&!a.admitted_size);
    printf("Explicit product version retained exact Level/Stage metadata lease accepted, default stock16 path and Stage source stamp mutation refused. No runtime mount.\n");
    free(stage);free(level);
}
