/* Host test only. Feed privately decoded actual Level01.zpbn to stdin.
 * Constructs a single test native marker from the genuine typed source
 * row, not a complete canonical Level writer or room/mount/runtime proof. */
#include "marvel_stage01_native_cutscene_node.h"
#include <stdio.h>
#include <string.h>

static uint8_t payload[4*1024*1024];
static MarvelStage01TypedActor objects[600];
static MarvelCookedRoleField fields[100000];
static MarvelStage01TypedGroup groups[300];
static MarvelCookedGuid members[4000];
static MarvelStage01TypedCatalog catalog={
    .objects=objects,.object_capacity=600,
    .fields=fields,.field_capacity=100000,
    .groups=groups,.group_capacity=300,
    .members=members,.member_capacity=4000
};
static Scene scene;
static MarvelStage01NativeCutsceneNode node,bad_node;
static MarvelSceneIdentitySlot identity_slots[8];
static uint64_t serial;
static bool lifetime(void *ctx,const Scene *s,const SceneObject *obj,uint64_t *out)
{
    /* Actual test storage remains allocated for the entire visit. This
     * fixture owner is NOT the product's scene-generation owner. */
    if (ctx!=&node||s!=&scene||obj!=&node.obj||!node.admitted) return false;
    *out=1;
    return true;
}
int main(void)
{
    const size_t len=fread(payload,1,sizeof payload,stdin);
    MarvelCookedSceneData scene_data;
    if (!feof(stdin)||!len||!marvel_stage01_typed_catalog_read(&catalog,
            (MarvelCookedBytes){payload,len},&scene_data)) return 1;
    size_t i=0;
    while (i<catalog.object_count&&
           !marvel_cooked_string_equals(objects[i].common.name,"Player0Spawn")) ++i;
    if (i==catalog.object_count||objects[i].type!=MARVEL_COOKED_STAGE_CUTSCENE_NODE||
        objects[i].field_count!=0) return 2;
    const MarvelCookedObjectPrefix *source=&objects[i].common;
    LvlObject row={.kind=LVL_OBJ_OTHER,.startActive=source->starts_active,
        .pos={source->x,source->y,source->z}};
    memcpy(row.type,"CutsceneNode",sizeof "CutsceneNode");
    if (source->name.size>=sizeof row.name) return 3;
    memcpy(row.name,source->name.data,source->name.size);

    sceneInit(&scene,NULL,NULL,NULL);
    /* The serialized cast's different Y is intentionally not a valid
     * marker source-row projection. Prove mismatched native row refuses. */
    LvlObject wrong=row;
    wrong.pos[1]+=2.f;
    if (marvel_stage01_native_cutscene_node_admit(&bad_node,&scene,&catalog,i,&wrong)||
        scene.objectCount) return 4;

    if (!marvel_stage01_native_cutscene_node_admit(&node,&scene,&catalog,i,&row)||
        scene.objectCount!=1||scene.objects[0]!=&node.obj||scene.levelCount!=1) return 5;
    MarvelSceneIdentityOwner ids={.ctx=&node,.scene=&scene,.slots=identity_slots,
        .capacity=8,.serial=&serial,.read_lifetime=lifetime};
    MarvelSceneIdentity id;
    if (!marvel_scene_identity_bind(&ids,&node.obj,&id)||
        !marvel_stage01_native_cutscene_node_member(&node,&scene,&ids,id)) return 6;
    printf("Authentic source node row %zu registered in host native scene; pos=(%g,%g,%g)\n",
        i,node.obj.pos.x,node.obj.pos.y,node.obj.pos.z);
    node.obj.pos.y+=2.f;
    node.obj.active=!node.obj.startActive;
    node.obj.vt->reset(&node.obj,&scene);
    if (node.obj.active!=node.obj.startActive||node.obj.pos.y!=source->y||
        !marvel_stage01_native_cutscene_node_member(&node,&scene,&ids,id)) return 7;
    if (marvel_stage01_native_cutscene_node_admit(&node,&scene,&catalog,i,&row)||scene.objectCount!=1) return 8;
    puts("Native common reset restored original source position and duplicate admission refused");
    return 0;
}
