/* Host test on three genuine strict-raw-decoded original files. This
 * positively scopes real typed rows/native factory/derived-role methods
 * and packed CameraBlock geometry. It cannot certify native full room
 * admission, managed Stage/Scene lifecycle or actual camera gameplay. */
#include "marvel_stage01_native_scene_roles.h"
#include "marvel_stage01_native_camblock_writer.h"
#include <assert.h>
#include <float.h>
#include <stdio.h>
#include <stdlib.h>
#include "camblock.h"
_Static_assert(sizeof(LvlCamBlock)==84,"native block wire layout unchanged");
_Static_assert(sizeof(LvlWave)==20,"native wave wire layout unchanged");
_Static_assert(sizeof(((CamBlock*)0)->disabled)==64,"native runtime disabled capacity");
_Static_assert(sizeof(((CamBlock*)0)->duplicate)==64,"native runtime duplicate capacity");

static MarvelCookedBytes read_private(const char *path)
{
    FILE *f=fopen(path,"rb");assert(f&&fseek(f,0,SEEK_END)==0);
    long n=ftell(f);assert(n>0&&fseek(f,0,SEEK_SET)==0);
    uint8_t *b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);
    fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
typedef struct {MarvelCookedTileLayer collision;bool has;} Layers;
static bool layer(void *opaque,size_t ordinal,const MarvelCookedTileLayer *l)
{
    Layers *state=opaque;
    if(ordinal==0&&marvel_cooked_string_equals(l->description,"Collision")) {
        assert(!state->has);state->collision=*l;state->has=true;
    }
    return true;
}
static bool game_objects(void *opaque,size_t ordinal,MarvelCookedBytes desc,bool hidden)
{ (void)opaque;(void)ordinal;(void)desc;(void)hidden;return true; }

/* Scoped native base representation test: constructor already owns real
 * typed data, native membership, and initialized physical object. Original
 * these simple classes have no AddMessageLinks/body/disposal override;
 * set_Disposed(false) in that scoped local native equivalent is inert.
 * The full world's ParisObject default properties/context hooks remain
 * distinct required source services, not proof this test attempts. */
static bool base_leaf(void *opaque,MarvelStage01NativeSceneRole *a)
{
    const Scene *s=opaque;
    if(a->scene!=s||!a->obj.initialized||a->obj.pooled||a->obj.transient||
       a->obj.disposed||a->obj.index<0||a->obj.index>=s->objectCount||
       s->objects[a->obj.index]!=&a->obj)return false;
    a->obj.disposed=false;
    return true;
}
typedef struct {size_t count;MarvelSceneIdentity default_id;} EntranceTest;
static bool entrance(void *ctx,MarvelStage01SceneRoleType role,MarvelSceneIdentity id,
                     const char *name,bool first)
{
    EntranceTest *t=ctx;
    assert(id&&name&&(role==MARVEL_STAGE01_ROLE_SPAWN||role==MARVEL_STAGE01_ROLE_ENTRANCE));
    if(first){assert(!t->count&&!t->default_id);t->default_id=id;}
    ++t->count;
    return true;
}
int main(int argc,char **argv)
{
    assert(argc==4);
    MarvelCookedBytes scene_bytes=read_private(argv[1]),engine_bytes=read_private(argv[2]),
        playfield_bytes=read_private(argv[3]);
    MarvelStage01TypedCatalog c={.object_capacity=1024,.field_capacity=100000,
        .group_capacity=1024,.member_capacity=4096};
    c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);
    c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
    assert(c.objects&&c.fields&&c.groups&&c.members);
    MarvelCookedSceneData scene;
    assert(marvel_stage01_typed_catalog_read(&c,scene_bytes,&scene));
    MarvelCookedBootEngineSettings engine;
    assert(marvel_cooked_boot_engine_settings(engine_bytes,&engine));
    Layers layers={0};
    MarvelCookedPlayfield pf;
    MarvelCookedPlayfieldOps pfops={.ctx=&layers,.tile_layer=layer,.game_object_layer=game_objects};
    assert(marvel_cooked_playfield_read(playfield_bytes,&pfops,&pf)&&layers.has);
    size_t waypoint=SIZE_MAX;
    for(size_t i=0;i<c.object_count;++i)
        if(!c.objects[i].is_texture&&c.objects[i].type==MARVEL_COOKED_STAGE_WAYPOINTS)
            {assert(waypoint==SIZE_MAX);waypoint=i;}
    assert(waypoint!=SIZE_MAX);
    LvlObject rows[128]={0};
    MarvelStage01ActorJoin joins[128]={0};
    MarvelStage01PlacedWriter placed={.catalog=&c,.conversion=1,.rows=rows,.joins=joins,.capacity=128};
    LvlCamBlock blocks[16]={0};
    MarvelStage01CamBlockReceipt block_receipts[16]={0};
    MarvelStage01AuthoredWave source_waves[256];
    MarvelStage01CamBlockWriter bw={.catalog=&c,.conversion=1,.blocks=blocks,.receipts=block_receipts,
        .block_capacity=16,.waves=source_waves,.wave_capacity=256};
    assert(marvel_stage01_camblock_writer_configure(&bw,&engine,waypoint));
    Scene *native=calloc(1,sizeof *native);
    SceneNativeMembership *sidecar=calloc(1,sizeof *sidecar);
    MarvelSceneIdentityOwner ids={0};
    MarvelSceneIdentitySlot identities[128]={0};
    uint64_t native_serial=0,id_serial=0;
    assert(native&&sidecar);
    StageCamera camera;
    const float route[]={bw.path.start_x,bw.path.path_y,bw.path.end_x,bw.path.path_y};
    /* Use actual typed Playfield width/height and authored physical camera
     * start from real source, not a synthetic native stage. This checks
     * only the projected native waypoint segments. */
    const MarvelStage01TypedActor *authored_camera=NULL;
    for(size_t i=0;i<c.object_count;++i)
        if(!c.objects[i].is_texture&&c.objects[i].type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA)
            {assert(!authored_camera);authored_camera=c.objects+i;}
    assert(authored_camera);
    cameraInit(&camera,route,2,(float)layers.collision.width*layers.collision.tile_scale,
        (float)layers.collision.height*layers.collision.tile_scale,authored_camera->common.x,authored_camera->common.y);
    sceneInit(native,&camera,NULL,NULL);
    assert(marvel_stage01_install_native_membership(native,sidecar,&ids,identities,128,&native_serial,&id_serial));
    MarvelStage01NativeSceneRole actors[16]={0};size_t native_count=0;
    MarvelStage01CameraSourceReceipt camera_receipt={0};
    for(size_t i=0;i<c.object_count;++i) {
        const MarvelStage01TypedActor *a=c.objects+i;
        if(a->is_texture)continue;
        if(a->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK) {
            assert(marvel_stage01_emit_native_camblock(&bw,&placed,i));
        }else if(a->type==MARVEL_COOKED_STAGE_BEATEMUP_CAMERA) {
            assert(marvel_stage01_emit_native_camera(&placed,i,&camera_receipt));
        }else if(a->type==MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT||
                 a->type==MARVEL_COOKED_STAGE_ROOM_ENTRANCE||a->type==MARVEL_COOKED_STAGE_WAYPOINTS) {
            assert(native_count<16&&marvel_stage01_emit_native_scene_role(&placed,i));
            MarvelStage01NativeSceneRole *role=actors+native_count++;
            assert(marvel_stage01_native_scene_role_admit(role,native,&c,i,&rows[placed.count-1]));
            MarvelSceneIdentity identity=0;
            assert(marvel_scene_identity_bind(&ids,&role->obj,&identity)&&
                   marvel_stage01_native_scene_role_member(role,native,&ids,identity));
        }
    }
    assert(bw.block_count==16&&bw.wave_count==175&&bw.end_count==0&&
           blocks[0].triggerPoint==TRIGGERED_AT_IGNORE_WAYPOINTS&&blocks[0].pathPosRatio==-FLT_MAX);
    size_t wave_max=0,wave_total=0;
    bool exact_dense_block=false;
    for(size_t i=0;i<bw.block_count;++i) {
        const LvlCamBlock *b=blocks+i;
        assert(b->firstWave==(int)wave_total&&b->waveCount>=0&&b->waveCount<=CAMBLOCK_MAX_WAVES);
        wave_total+=(size_t)b->waveCount;
        if((size_t)b->waveCount>wave_max)wave_max=(size_t)b->waveCount;
        if(block_receipts[i].source_ordinal==24) {
            assert(b->waveCount==46);exact_dense_block=true;
        }
    }
    assert(exact_dense_block&&wave_max==46&&wave_total==175);
    EntranceTest e={0};
    assert(marvel_stage01_visit_native_room_entrances(native,&ids,entrance,&e));
    size_t spawned=0,paths=0;
    for(size_t i=0;i<native_count;++i) {
        MarvelStage01NativeSceneRole *a=actors+i;
        assert(marvel_stage01_native_scene_role_init(a,native,base_leaf,native));
        if(a->role==MARVEL_STAGE01_ROLE_SPAWN) {
            assert(a->player_index==(int)spawned);++spawned;
        } else if(a->role==MARVEL_STAGE01_ROLE_WAYPOINT) {
            assert(marvel_stage01_native_waypoint_matches_camera(a,&camera));++paths;
        }
    }
    float average[2];
    assert(spawned==4&&paths==1&&marvel_stage01_average_native_spawn_points(native,&ids,average));
    size_t ordinals[4096],count=0;
    assert(marvel_stage01_group_source_members(&c,ordinals,4096,&count));
    LvlGroup groups[256]={0};int32_t group_members[4096]={0};LvlWave waves[256]={0};
    /* Deliberately only these supported real source roles emitted; real
     * group members outside this subset are NOT given fake native indexes. */
    assert(!marvel_stage01_emit_native_groups(&placed,ordinals,count,groups,256,group_members,4096));
    assert(!marvel_stage01_finish_native_camblock_waves(&bw,&placed,groups,c.group_count,
                                                       group_members,count,waves,256,NULL,0));
    printf("real typed source native carrier subset: %zu rows, %zu CameraBlocks/%zu waves projected, %zu native marker/route actors, %zu actual entrances\n",
           placed.count,bw.block_count,bw.wave_count,native_count,e.count);
    printf("actual 4 SpawnPoints first-unused indices 0..3, average (%g,%g); native source route length %g matches physical camera path; Intro trigger is source sentinel\n",
           average[0],average[1],camera.pathLength);
    printf("Actual authored ordinal24 dense CamBlock has %zu waves; all %zu retained with native runtime capacity %d. Packed CamBlock/Wave sizes: %zu/%zu.\n",wave_max,wave_total,CAMBLOCK_MAX_WAVES,sizeof(LvlCamBlock),sizeof(LvlWave));
    puts("Missing other actual emitted member rows: native group/wave finalization refused as required.");
    sceneFree(native);
    assert(marvel_stage01_revoke_native_membership(native,sidecar,&ids));
    free(native);free(sidecar);free(c.objects);free(c.fields);free(c.groups);free(c.members);
    free((void*)scene_bytes.data);free((void*)engine_bytes.data);free((void*)playfield_bytes.data);
}
