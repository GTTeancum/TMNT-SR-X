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
#include "marvel_stage01_product_level_writer.h"
#include "marvel_stage01_engine_shared_settings.h"
#include "marvel_stage01_character_pool_source.h"
#include "marvel_stage01_product_read_receipts.h"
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
static bool host_material(void *ctx,const MarvelProductReadReceiptInput *in,size_t source,
    const LvlBasicAnim *actual,MarvelStage01BasicMaterial *out)
{
    const MarvelStage01BasicWriter *bw=ctx;
    if(bw->catalog!=in->catalog)return false;
    for(size_t i=0;i<bw->count;++i)if(bw->receipts[i].source_ordinal==source&&
        !memcmp(actual,bw->records+i,sizeof *actual)){
        *out=bw->receipts[i].material;return true;
    }
    return false;
}
static bool host_owns_material(void *ctx,const MarvelProductReadReceiptInput *in,size_t source,
    const MarvelStage01BasicMaterial *actual)
{
    const MarvelStage01BasicWriter *bw=ctx;
    if(bw->catalog!=in->catalog)return false;
    for(size_t i=0;i<bw->count;++i)if(bw->receipts[i].source_ordinal==source) {
        const MarvelStage01BasicMaterial *m=&bw->receipts[i].material;
        return m->set==actual->set&&m->source_ordinal==actual->source_ordinal&&
            m->canonical_native_key==actual->canonical_native_key&&m->set->blob;
    }
    return false;
}
int main(int argc,char **argv)
{
    assert(argc==13);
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
    MarvelStage01CharacterPoolRequest char_pools[672];size_t char_pool_count=0,spawn_bin=0,health_regen=0;
    assert(marvel_stage01_character_pool_source(&c,char_pools,672,&char_pool_count));
    for(size_t k=0;k<char_pool_count;++k){
        const MarvelStage01CharacterPoolRequest *r=char_pools+k;
        assert(r->size==5&&r->persistent&&r->source_ordinal<c.object_count);
        if(marvel_cooked_string_equals(r->key,"FX\\SpawnBin"))++spawn_bin;
        else if(marvel_cooked_string_equals(r->key,"FX\\HealthRegen"))++health_regen;
        else {fprintf(stderr,"Unexpected actual pool source key %.*s\n",(int)r->key.size,r->key.data);return 3;}
    }
    assert(char_pool_count==236&&spawn_bin==12&&health_regen==224);
    printf("Actual source Character.Init %zu eager pool AddPool requests (SpawnBin %zu, HealthRegen %zu), size5 persistent, no native registered-pool claim.\n",char_pool_count,spawn_bin,health_regen);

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
        .decoded_stage=native_stage.data,.stage_extent=native_stage.size,.independent_sheet_count=8,
        .approved_level_key="level/Level01_story.lvl"};
    assert(marvel_stage01_verify_paired_stage_metadata(&paired,&p,&bw,appends,417));
    appends[0].byte_offset+=1;
    assert(!marvel_stage01_verify_paired_stage_metadata(&paired,&p,&bw,appends,417));
    appends[0].byte_offset-=1;
    printf("Same original source and actual paired Stage metadata/terrain gate passed 417 append identities; wrong offset refused.\n");
    /* Same actual emitted metadata arrays and source owners, no stock
     * unsupported sections are silently completed with zero data. */
    out.objects=(MarvelStage01LevelSection){rows,p.count*sizeof rows[0],p.count,1,true};
    out.camblocks=(MarvelStage01LevelSection){blocks,sizeof blocks,16,1,true};
    out.waves=(MarvelStage01LevelSection){waves,175*sizeof waves[0],175,1,true};
    out.groups=(MarvelStage01LevelSection){g,185*sizeof g[0],185,1,true};
    out.group_members=(MarvelStage01LevelSection){indices,255*sizeof indices[0],255,1,true};
    out.end_blocks=(MarvelStage01LevelSection){.conversion=1,.complete=true};
    MarvelCookedBytes game=file(argv[9]),stages=file(argv[10]),attack_bytes=file(argv[11]);
    MarvelCookedAttackOccurrence *attack_storage=calloc(576,sizeof *attack_storage);
    MarvelCookedAttackCatalog attack_catalog;
    assert(attack_storage&&marvel_cooked_attack_catalog_read(attack_bytes,attack_storage,576,&attack_catalog));
    MarvelProductSharedSetting game_records[76],engine_records[16];MarvelProductSettingsProjection settings;
    size_t engine_count=0;
    assert(marvel_stage01_shared_settings_project(game,game_records,76,&settings)&&settings.count==76);
    assert(marvel_stage01_engine_shared_settings_project(engine_raw,engine_records,16,&engine_count)&&engine_count==16);
    const MarvelProductLevelSources sources={.engine=engine_raw,.game=game,.stages=stages,.scene=scene_raw,
        .playfield=pf,.priorities=priorities,.attacks=attack_bytes,.native_stage=native_stage,
        .attack_catalog=&attack_catalog,.stage_ordinal=0,.raw_room_ordinal=0};
    const MarvelProductMetadataBuild metadata={.stage=&paired,.placed=&p,.basics=&bw,.camera=&cam,
        .cinematics=&cw,.stage_appends=appends,.stage_append_count=417,.native_sections=&out,
        .sources=&sources,.settings=&settings,.engine_settings=engine_records,.engine_setting_count=engine_count};
    size_t output_capacity=2*1024*1024;
    uint8_t *level=malloc(output_capacity);MarvelProductMetadataArtifact artifact={0};
    assert(level&&marvel_stage01_write_product_metadata_level(&metadata,level,output_capacity,&artifact));
    assert(marvel_stage01_verify_product_metadata_level(&metadata,level,artifact.extent));
    const MarvelProductReadReceiptInput read_input={.decoded=level,.extent=artifact.extent,.catalog=&c,
        .scene=scene_raw,.playfield=pf,.priorities=priorities,.native_stage=native_stage,.actual_conversion_owner=1};
    LvlObject *read_rows=calloc(412,sizeof *read_rows);
    MarvelStage01ActorJoin *read_joins=calloc(412,sizeof *read_joins);
    LvlBasicAnim *read_basic=calloc(60,sizeof *read_basic);
    MarvelStage01BasicReceipt *read_basic_receipts=calloc(60,sizeof *read_basic_receipts);
    assert(read_rows&&read_joins&&read_basic&&read_basic_receipts);
    const MarvelProductReadReceiptStorage retained_receipts={read_rows,read_joins,412,read_basic,read_basic_receipts,60};
    const MarvelProductReadReceiptOps host_ops={.ctx=&bw,.read_basic_material=host_material,.owns_basic_material=host_owns_material};
    MarvelProductReadReceipts readback={0};
    assert(marvel_stage01_read_product_metadata_receipts(&read_input,&retained_receipts,&host_ops,&readback));
    assert(readback.placed.count==412&&readback.basics.count==60&&
        !memcmp(readback.placed.rows,rows,412*sizeof rows[0])&&
        !memcmp(readback.basics.records,basic_records,60*sizeof basic_records[0]));
    free(read_rows);free(read_joins);free(read_basic);free(read_basic_receipts);
    puts("Actual immutable profile readback reconstructed serialized 412 append joins +60 exact Basic material receipt planes from real host source/native set owner (not guest lease).");

    const MarvelProductLevelView *v=&artifact.view;
    assert(v->header->version==LVL_VERSION_MARVEL&&v->header->settingsOffset==0&&v->trailer->metadata_only==1&&
        v->trailer->setting_count==92&&v->trailer->join_count==412&&v->trailer->unique_attack_pool_keys==3);
    MarvelProductLevelView check;uint8_t *copy=malloc(artifact.extent);assert(copy);memcpy(copy,level,artifact.extent);
    ((LvlHeader*)copy)->version=LVL_VERSION;
    assert(!marvel_product_level_profile_parse(copy,artifact.extent,&check));
    memcpy(copy,level,artifact.extent);((LvlHeader*)copy)->settingsOffset=sizeof(LvlHeader);
    assert(!marvel_product_level_profile_parse(copy,artifact.extent,&check));
    memcpy(copy,level,artifact.extent);copy[(const uint8_t*)v->sources-level+8]^=1;
    assert(!marvel_stage01_verify_product_metadata_level(&metadata,copy,artifact.extent));
    memcpy(copy,level,artifact.extent);
    ((int32_t*)(copy+v->header->groupMembersOffset))[0]=412;
    assert(!marvel_product_level_profile_parse(copy,artifact.extent,&check));
    memcpy(copy,level,artifact.extent);
    ((LvlCutsceneAction*)(copy+v->header->cutsceneActionsOffset))[0].kind=CS_WAIT;
    assert(!marvel_product_level_profile_parse(copy,artifact.extent,&check));
    MarvelProductCombinedSettings combined;
    assert(marvel_stage01_combined_settings_match(v,game,engine_raw,&combined));
    LvlSettings runtime;
    assert(!marvel_stage01_combined_settings_materialize(&combined,NULL,&runtime));
    free(copy);
    FILE *artifact_file=fopen(argv[12],"wb");assert(artifact_file&&fwrite(level,1,artifact.extent,artifact_file)==artifact.extent&&!fclose(artifact_file));
    printf("Actual sealed product native metadata TLVL size %zu bytes, version %08x, section dispositions %u, source stamps %u, settings %u, attack Init FX pool requests %u (%u unique keys). Native parse and same-source rebuild match; mutated version/settings/source stamp refused. No runtime mount.\n",
        artifact.extent,v->header->version,v->trailer->section_count,v->trailer->source_count,v->trailer->setting_count,
        v->trailer->attack_pool_count,v->trailer->unique_attack_pool_keys);
    free(level);free(attack_storage);free((void*)attack_bytes.data);free((void*)game.data);free((void*)stages.data);
    free(original.height_rows);free((void*)native_stage.data);

    printf("Actual one source ordered placed metadata writer: %zu of 412 placed actors, %zu remaining; both Basic and cinematic metadata sections closed.\n",p.count,missing);
    printf("All %zu group source GUID refs read; %zu already have actual emitted indexes, %zu missing, native group/wave metadata sections closed: %zu source groups, %zu actual waves.\n",
        member_count,resolved,absent,c.group_count,cam.wave_count);
    for(size_t i=0;i<bw.count;++i)animDataFree(sets+i);
    for(size_t i=0;i<cw.count;++i)free((void*)cut_payload[i].data);
    free((void*)scene_raw.data);free((void*)engine_raw.data);free((void*)pf.data);free((void*)priorities.data);
}
