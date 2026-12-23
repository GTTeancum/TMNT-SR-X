/* One genuine source ordered partial native Level writer transaction.
 * Real original Scene/EngineSettings/Playfield/RenderPriorities, actual
 * canonical source native ANM files and 30 typed Cutscene programs.
 * This proves complete placed metadata/group/waves only, never assembles/mounts TLVL or claims runtime. */
#include "marvel_stage01_native_basic_writer.h"
#include "marvel_stage01_native_cinematic_writer.h"
#include "marvel_stage01_native_camblock_writer.h"
#include "marvel_stage01_native_scene_roles.h"
#include "marvel_stage01_native_sound_trigger.h"
#include "marvel_stage01_native_enemy_spawner.h"
#include "marvel_stage01_native_gameplay_roles.h"
#include "marvel_stage01_native_enemy_carrier.h"
#include "marvel_stage01_paired_stage_metadata_gate.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char *path)
{
    FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));
    long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
    uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
    return (MarvelCookedBytes){b,(size_t)n};
}
static MarvelStage01TypedActor actors[600];
static MarvelCookedRoleField fields[100000];
static MarvelStage01TypedGroup groups[300];
static MarvelCookedGuid members[4000];
static LvlObject rows[600];
static MarvelStage01ActorJoin joins[600];
static LvlBasicAnim basic_records[60];
static MarvelStage01BasicReceipt basic_receipts[60];
static AnimSet sets[60];
static char keys[60][96];
static MarvelNYCutCast casts[30][256];
static MarvelNYCutChapter chapters[30][32];
static MarvelNYCutAction actions[30][1024];
static MarvelCookedVoice voices[30][128];
static MarvelNYCutProgram programs[30];
static MarvelCookedBytes cut_payload[30];
static LvlCutscene cuts[30];
static LvlCutscenePlayer controllers[30];
static LvlCutsceneCast native_casts[1024];
static LvlCutsceneAction native_actions[4096];
static LvlCutsceneVO native_vos[128];
static MarvelStage01NativeCinematicSections sections[30];
static MarvelStage01CinematicCastReceipt cast_receipts[1024];
static MarvelStage01CinematicActionReceipt action_receipts[4096];
static LvlCamBlock blocks[16];
static MarvelStage01CamBlockReceipt block_receipts[16];
static MarvelStage01AuthoredWave source_waves[256];
static MarvelStage01NativeSections out;
static bool terrain_layer(void *ctx,size_t i,const MarvelCookedTileLayer *l)
{
    MarvelStage01NativeContent *c=ctx;(void)i;
    if(marvel_cooked_string_equals(l->description,"Collision")){c->collision=*l;c->has_collision=true;}
    else if(marvel_cooked_string_equals(l->description,"Ground")){c->visible_ground=*l;c->has_ground=true;}
    return true;
}
static bool terrain_objects(void *ctx,size_t i,MarvelCookedBytes description,bool hidden)
{
    (void)i;(void)description;(void)hidden;((MarvelStage01NativeContent*)ctx)->has_object_layer=true;return true;
}
int main(int argc,char **argv)
{
    assert(argc==9);
    MarvelCookedBytes scene_raw=file(argv[1]),engine_raw=file(argv[2]),
        pf=file(argv[3]),priorities=file(argv[4]);
    MarvelCookedSceneData scene;MarvelCookedBootEngineSettings engine;
    MarvelStage01TypedCatalog c={.objects=actors,.object_capacity=600,.fields=fields,.field_capacity=100000,
        .groups=groups,.group_capacity=300,.members=members,.member_capacity=4000};
    assert(marvel_stage01_typed_catalog_read(&c,scene_raw,&scene)&&marvel_cooked_boot_engine_settings(engine_raw,&engine));
    MarvelStage01PlacedWriter p={.catalog=&c,.conversion=1,.rows=rows,.joins=joins,.capacity=600};
    MarvelStage01BasicWriter bw={.catalog=&c,.conversion=1,.records=basic_records,.receipts=basic_receipts,.capacity=60};
    MarvelStage01CinematicWriter cw={.catalog=&c,.conversion=1,.cuts=cuts,.controllers=controllers,
        .casts=native_casts,.actions=native_actions,.vos=native_vos,.sections=sections,.cast_receipts=cast_receipts,
        .action_receipts=action_receipts,.cut_capacity=30,.cast_capacity=1024,.action_capacity=4096,.vo_capacity=128};
    MarvelStage01CamBlockWriter cam={.catalog=&c,.conversion=1,.blocks=blocks,.receipts=block_receipts,
        .block_capacity=16,.waves=source_waves,.wave_capacity=256};
    assert(marvel_stage01_camblock_writer_configure(&cam,&engine,16));
    MarvelStage01CameraSourceReceipt camera={0};
    size_t source_nodes=0,source_curves=0,source_sound=0,source_spawn=0,source_static=0,source_gameplay=0,source_enemies=0,missing=0;
    for(size_t i=0;i<c.object_count;++i) {
        const MarvelStage01TypedActor *a=c.objects+i;
        if(a->is_texture)continue;
        switch(a->type) {
        case MARVEL_COOKED_STAGE_CAMERA_BLOCK:assert(marvel_stage01_emit_native_camblock(&cam,&p,i));break;
        case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA:assert(marvel_stage01_emit_native_camera(&p,i,&camera));break;
        case MARVEL_COOKED_STAGE_WAYPOINTS:case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:
            assert(marvel_stage01_emit_native_scene_role(&p,i));++source_static;break;
        case MARVEL_COOKED_STAGE_CUTSCENE_NODE:assert(marvel_stage01_emit_native_cutscene_node(&p,i));++source_nodes;break;
        case MARVEL_COOKED_STAGE_CURVE:assert(marvel_stage01_emit_native_curve(&p,i));++source_curves;break;
        case MARVEL_COOKED_STAGE_SOUND_TRIGGER:assert(marvel_stage01_emit_native_sound_trigger(&p,i));++source_sound;break;
        case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:assert(marvel_stage01_emit_native_enemy_spawner(&p,i));++source_spawn;break;
        case MARVEL_COOKED_STAGE_BASIC_ANIMATED:case MARVEL_COOKED_STAGE_BASIC_SHADOW: {
            size_t n=bw.count;assert(n<60);
            const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(&c,a,"BasicAnimatedGameObject","AnimationSet");
            assert(f&&f->kind==MARVEL_ROLE_STRING);MarvelCookedBytes b=f->value.text[0];
            assert(b.size+10<sizeof keys[n]);memcpy(keys[n],"anim/",5);
            for(size_t k=0;k<b.size;++k)keys[n][5+k]=b.data[k]=='\\'?'/':(char)b.data[k];
            memcpy(keys[n]+5+b.size,".anm",5);
            char filename[1024];snprintf(filename,sizeof filename,"%s/%s",argv[5],keys[n]);
            MarvelCookedBytes anm=file(filename);assert(animDataParse(sets+n,(void*)anm.data,anm.size));
            const MarvelStage01BasicMaterial material={.source_ordinal=i,.set=sets+n,.canonical_native_key=keys[n],
                .original_playfield=pf,.original_priorities=priorities};
            assert(marvel_stage01_emit_native_basic(&bw,&p,i,&material));break;
        }
        case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER: {
            size_t n=cw.count;assert(n<30);
            char filename[1024];snprintf(filename,sizeof filename,"%s/cinematic_%zu",argv[6],i);
            cut_payload[n]=file(filename);
            const MarvelNYCutBuffers buffer={casts[n],chapters[n],actions[n],256,32,1024};
            MarvelCookedActionIssue issue={0};
            assert(marvel_ny_cut_program_read_complete(cut_payload[n],&buffer,voices[n],128,programs+n,&issue));
            const MarvelCookedRoleField *path=marvel_stage01_typed_scalar(&c,a,"CutscenePlayer","CutscenePath");
            assert(path&&path->kind==MARVEL_ROLE_STRING);
            const MarvelStage01CinematicRoomSource src={.room=&c,.scene_payload=scene_raw,.logical_key=path->value.text[0],
                .selected_payload=cut_payload[n],.actor_ordinal=i,.actor_guid=a->common.id,.program=programs+n};
            assert(marvel_stage01_emit_native_cinematic(&cw,&p,&src));break;
        }
        case MARVEL_COOKED_STAGE_BREAKABLE:case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:
        case MARVEL_COOKED_STAGE_HEALTH_PICKUP:case MARVEL_COOKED_STAGE_ENERGY_PICKUP:
        case MARVEL_COOKED_STAGE_CUBE_PICKUP:case MARVEL_COOKED_STAGE_PARTICLE_FX:
            assert(marvel_stage01_emit_native_gameplay_role(&p,i));++source_gameplay;break;
        case MARVEL_COOKED_STAGE_ENEMY:case MARVEL_COOKED_STAGE_ENEMY_RUSHER:
        case MARVEL_COOKED_STAGE_TROOPER_SHIELD:case MARVEL_COOKED_STAGE_BEETLE:
            assert(marvel_stage01_emit_native_enemy_carrier(&p,i));++source_enemies;break;
        default:++missing;break;
        }
    }
    assert(p.count==412&&missing==0&&c.object_count==417);
    assert(source_nodes==46&&source_curves==4&&source_sound==3&&source_spawn==11&&source_static==5&&source_gameplay==25&&source_enemies==211);
    assert(bw.count==60&&cw.count==30&&cam.block_count==16&&cam.wave_count==175);
    assert(marvel_stage01_finish_native_cinematics(&cw,&p,&out)&&marvel_stage01_finish_native_basic(&bw,&p,&out));
    size_t ordinals[4096],member_count=0,resolved=0,absent=0;
    assert(marvel_stage01_group_source_members(&c,ordinals,4096,&member_count)&&member_count==255);
    for(size_t i=0;i<member_count;++i) {
        size_t n=0;
        for(size_t j=0;j<p.count;++j)if(p.joins[j].source_ordinal==ordinals[i]) {
            assert(p.joins[j].emitted_index==j);++n;
        }
        assert(n<=1);if(n)++resolved;else ++absent;
    }
    LvlGroup g[300]={0};int32_t indices[4096]={0};LvlWave waves[256]={0};
    assert(marvel_stage01_emit_native_groups(&p,ordinals,member_count,g,300,indices,4096));
    assert(marvel_stage01_finish_native_camblock_waves(&cam,&p,g,c.group_count,indices,member_count,waves,256,NULL,0));
    assert(resolved==255&&absent==0);
    MarvelStage01NativeContent original={.scene_bytes=scene_raw,.playfield_bytes=pf,.scene=scene};
    const MarvelCookedPlayfieldOps terrain_ops={.ctx=&original,.tile_layer=terrain_layer,.game_object_layer=terrain_objects};
    assert(marvel_cooked_playfield_read(pf,&terrain_ops,&original.playfield)&&original.has_collision);
    original.height_count=(size_t)original.collision.width*original.collision.height;
    original.height_rows=calloc(original.height_count,sizeof *original.height_rows);
    assert(original.height_rows&&marvel_cooked_heightmap(&original.collision,marvel_stage01_collision_mask,NULL,
        original.height_rows,original.height_count));
    MarvelCookedBytes native_stage=file(argv[7]);
    MarvelStage01StageAppend appends[417]={0};
    FILE *receipt=fopen(argv[8],"rb");assert(receipt);
    for(size_t i=0;i<417;++i){
        unsigned role;char guid[37];MarvelStage01StageAppend *a=appends+i;
        assert(fscanf(receipt,"%u %zu %zu %zu %36s",&role,&a->index,&a->source_ordinal,&a->byte_offset,guid)==5);
        assert(role<3&&marvel_cooked_guid_text((MarvelCookedBytes){(const uint8_t*)guid,strlen(guid)},&a->guid));
        a->role=(MarvelStage01StageRole)role;
    }
    fclose(receipt);
    const MarvelStage01PairedStageInput paired={.original=&original,.conversion=1,
        .actual_stage_key="stage/Level/Scene2d/Level01/Level01.stg",.actual_scene_key="Level/Scene2d/Level01/Level01",
        .decoded_stage=native_stage.data,.stage_extent=native_stage.size,.independent_sheet_count=8};
    assert(marvel_stage01_verify_paired_stage_metadata(&paired,&p,&bw,appends,417));
    appends[0].byte_offset+=1;
    assert(!marvel_stage01_verify_paired_stage_metadata(&paired,&p,&bw,appends,417));
    appends[0].byte_offset-=1;
    printf("Same original source and actual paired Stage metadata/terrain gate passed 417 append identities; wrong offset refused.\n");
    free(original.height_rows);free((void*)native_stage.data);

    printf("Actual one source ordered placed metadata writer: %zu of 412 placed actors, %zu remaining; both Basic and cinematic metadata sections closed.\n",p.count,missing);
    printf("All %zu group source GUID refs read; %zu already have actual emitted indexes, %zu missing, native group/wave metadata sections closed: %zu source groups, %zu actual waves.\n",
        member_count,resolved,absent,c.group_count,cam.wave_count);
    for(size_t i=0;i<bw.count;++i)animDataFree(sets+i);
    for(size_t i=0;i<cw.count;++i)free((void*)cut_payload[i].data);
    free((void*)scene_raw.data);free((void*)engine_raw.data);free((void*)pf.data);free((void*)priorities.data);
}
