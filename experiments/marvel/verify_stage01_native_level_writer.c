/* Host verification of ONE genuine no-subclass-payload authored
 * CutsceneNode's exact LvlObject append and physical native membership,
 * not a completed Level, cast bind, stage mount or source player launch.
 * Usage: verifier <private strict-raw-decoded Level01 Scene bytes>. */
#include "marvel_stage01_native_level_writer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool qualify_real_node(void *owner,uint64_t conversion,
    const MarvelStage01TypedActor *actor,const MarvelStage01PlacedRoleEmission *role)
{
    /* This positively typed scope has no additional source fields. No
     * fake writer or section emission for the other real actor types. */
    return owner && conversion && actor && role && !actor->is_texture &&
        actor->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE &&
        actor->field_count==0 &&
        marvel_cooked_string_equals(actor->common.reader_name,"ParisSerializer.CutsceneNodeReadWriter") &&
        !strcmp(role->carrier_type,"CutsceneNode") &&
        role->packed_kind==LVL_OBJ_OTHER && role->packed_data==-1 &&
        role->native_kind==OBJ_MARVEL_CUTSCENE_NODE && role->flags==0 &&
        role->box.x==0 && role->box.y==0 && role->box.w==0 && role->box.h==0;
}
int main(int argc,char **argv)
{
    assert(argc==2);
    FILE *fp=fopen(argv[1],"rb");
    assert(fp&&fseek(fp,0,SEEK_END)==0);
    long end=ftell(fp);
    assert(end>0&&fseek(fp,0,SEEK_SET)==0);
    uint8_t *bytes=malloc((size_t)end);
    assert(bytes&&fread(bytes,1,(size_t)end,fp)==(size_t)end);
    fclose(fp);
    MarvelStage01TypedCatalog catalog={.object_capacity=1024,.field_capacity=100000,
        .group_capacity=1024,.member_capacity=4096};
    catalog.objects=calloc(catalog.object_capacity,sizeof *catalog.objects);
    catalog.fields=calloc(catalog.field_capacity,sizeof *catalog.fields);
    catalog.groups=calloc(catalog.group_capacity,sizeof *catalog.groups);
    catalog.members=calloc(catalog.member_capacity,sizeof *catalog.members);
    assert(catalog.objects&&catalog.fields&&catalog.groups&&catalog.members);
    MarvelCookedSceneData scene_data={0};
    assert(marvel_stage01_typed_catalog_read(&catalog,(MarvelCookedBytes){bytes,(size_t)end},
                                            &scene_data));
    size_t ordinal=SIZE_MAX;
    for(size_t i=0;i<catalog.object_count;++i)
        if(!catalog.objects[i].is_texture&&
           catalog.objects[i].type==MARVEL_COOKED_STAGE_CUTSCENE_NODE&&
           marvel_cooked_string_equals(catalog.objects[i].common.name,"Player0Spawn")){
            assert(ordinal==SIZE_MAX);
            ordinal=i;
        }
    assert(ordinal!=SIZE_MAX);
    /* Writer's unit-scoped conversion counter is not a real Level/Stage
     * package authority, just the retained single test emission. */
    LvlObject row={0};
    MarvelStage01ActorJoin join={0};
    MarvelStage01PlacedWriter writer={.catalog=&catalog,.conversion=1,.rows=&row,
                                       .joins=&join,.capacity=1};
    const MarvelStage01PlacedRoleEmission role={.carrier_type="CutsceneNode",
        .packed_kind=LVL_OBJ_OTHER,.packed_data=-1,.native_kind=OBJ_MARVEL_CUTSCENE_NODE};
    assert(marvel_stage01_emit_placed_row(&writer,ordinal,&role,qualify_real_node,&catalog));
    assert(writer.count==1 && join.source_ordinal==ordinal &&
           !memcmp(join.source_guid.identity,catalog.objects[ordinal].common.id.identity,
                   sizeof join.source_guid.identity));
    assert(row.pos[0]==catalog.objects[ordinal].common.x&&row.pos[1]==catalog.objects[ordinal].common.y&&
           row.pos[2]==catalog.objects[ordinal].common.z);
    Scene *scene=calloc(1,sizeof *scene);
    SceneNativeMembership *membership=calloc(1,sizeof *membership);
    assert(scene&&membership);
    sceneInit(scene,NULL,NULL,NULL);
    uint64_t native=0,serial=0;
    MarvelSceneIdentityOwner ids={0};
    MarvelSceneIdentitySlot slots[1]={0};
    assert(marvel_stage01_install_native_membership(scene,membership,&ids,
        slots,1,&native,&serial));
    MarvelStage01NativeCutsceneNode actual={0};
    assert(marvel_stage01_native_cutscene_node_admit(&actual,scene,&catalog,ordinal,&row));
    MarvelSceneIdentity id=0;
    assert(marvel_scene_identity_bind(&ids,&actual.obj,&id) &&
           marvel_stage01_native_cutscene_node_member(&actual,scene,&ids,id));
    printf("genuine decoded typed catalog: %zu rows; original CutsceneNode source ordinal=%zu; "
           "exact native LvlObject + actual native registered marker accepted, id=%llu\n",
           catalog.object_count,ordinal,(unsigned long long)id);
    sceneFree(scene);
    assert(!marvel_stage01_native_cutscene_node_member(&actual,scene,&ids,id));
    assert(marvel_stage01_revoke_native_membership(scene,membership,&ids));
    /* A reached duplicate/overflow refusal must not fabricate another row. */
    assert(!marvel_stage01_emit_placed_row(&writer,ordinal,&role,qualify_real_node,&catalog));
    assert(writer.failed && writer.count==1);
    puts("native retirement + rejected duplicate append verified; no full native paired artifact or runtime claim");
    free(scene);free(membership);free(catalog.objects);free(catalog.fields);
    free(catalog.groups);free(catalog.members);free(bytes);
}
