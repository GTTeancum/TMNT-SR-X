/* Host-only actual private Scene + authorized ordinary decoded Cutscene.
 * Inputs are private; native descriptors/receipt mutation is a test
 * fixture, never native Stage01 runtime or a source asset substitute. */
#include "marvel_stage01_native_cinematic_sections.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t scene_data[4*1024*1024],cutscene_data[128*1024];
static MarvelStage01TypedActor objects[600];
static MarvelCookedRoleField fields[100000];
static MarvelStage01TypedGroup groups[300];
static MarvelCookedGuid members[4000];
static MarvelStage01TypedCatalog room={.objects=objects,.object_capacity=600,
    .fields=fields,.field_capacity=100000,.groups=groups,.group_capacity=300,
    .members=members,.member_capacity=4000};
static MarvelNYCutCast casts[256];
static MarvelNYCutChapter chapters[32];
static MarvelNYCutAction actions[1024];
static MarvelCookedVoice voices[128];
static LvlCutsceneVO native_vos[128],copied_vos[128];
static LvlCutsceneCast native_casts[256],copied_casts[256];
static LvlCutsceneAction native_actions[1024],copied_actions[1024];
static MarvelStage01CinematicCastReceipt cast_receipts[256];
static MarvelStage01CinematicActionReceipt action_receipts[1024];

static size_t read_file(const char *path,uint8_t *buf,size_t capacity)
{
    FILE *f=fopen(path,"rb");if (!f) return 0;
    size_t n=fread(buf,1,capacity,f);
    bool ok=feof(f)&&!ferror(f);
    fclose(f);
    return ok?n:0;
}
int main(int argc,char **argv)
{
    if (argc!=4) return 1;
    size_t scene_len=read_file(argv[1],scene_data,sizeof scene_data),
           cut_len=read_file(argv[2],cutscene_data,sizeof cutscene_data);
    MarvelCookedSceneData scene;
    MarvelCookedActionIssue issue={0};
    MarvelNYCutProgram p={0};
    const MarvelNYCutBuffers buffers={casts,chapters,actions,256,32,1024};
    if (!scene_len||!cut_len||!marvel_stage01_typed_catalog_read(&room,
        (MarvelCookedBytes){scene_data,scene_len},&scene)||
        !marvel_ny_cut_program_read_complete((MarvelCookedBytes){cutscene_data,cut_len},&buffers,voices,128,&p,&issue)) {
        fprintf(stderr,"typed source parse failed at %zu\n",issue.at);return 2;
    }
    char *end=NULL;const size_t found=strtoul(argv[3],&end,10);
    if (!end||*end||found>=room.object_count||objects[found].type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER) return 5;
    const MarvelCookedRoleField *path=marvel_stage01_typed_scalar(&room,objects+found,"CutscenePlayer","CutscenePath");
    const MarvelStage01CinematicRoomSource source={.room=&room,.scene_payload=room.accepted_scene,
        .logical_key=path->value.text[0],.selected_payload=p.accepted_payload,.actor_ordinal=found,
        .actor_guid=objects[found].common.id,.program=&p};
    MarvelStage01NativeCinematicSections projected={.casts=native_casts,.actions=native_actions,
        .vos=native_vos,.vo_capacity=128,.cast_receipts=cast_receipts,.action_receipts=action_receipts,.cast_capacity=256,.action_capacity=1024};
    if (!marvel_stage01_project_native_cinematic_complete(&source,7,50,200,70,&projected)) {
        fprintf(stderr,"projection refused actor row %zu, casts=%zu, actions=%zu\n",found,p.cast_count,p.action_count);
        return 6;
    }
    printf("actor row=%zu casts=%d actions=%d firstCast=%d firstAction=%d flags lock=%d block=%d hide=%d camera=%d fade=%d\n",
        found,projected.cutscene.castCount,projected.cutscene.actionCount,projected.cutscene.firstCast,
        projected.cutscene.firstAction,projected.flags.can_send_lock,projected.flags.block_wave_completion,
        projected.flags.hide_bodies,projected.flags.takeover_camera,projected.flags.fade_music_on_start);
    size_t paths=0,animations=0,absent=0;
    for(size_t i=0;i<p.cast_count;++i)if(p.casts[i].authored.kind==MARVEL_COOKED_CAST_GAME_OBJECT) {
        if(!cast_receipts[i].named_room_members) {
            if(found!=165||!marvel_cooked_string_equals(p.casts[i].authored.game_object_name,"BankHeistBeetleNode2")||
                p.casts[i].authored.animation_set.size||p.casts[i].authored.texture_path.size)return 11;
            ++absent;
        } else if(cast_receipts[i].named_room_members!=1)return 12;
    }
    if(absent!=(found==165?1u:0u))return 13;
    for (size_t i=0;i<p.action_count;++i) {
        const MarvelStage01CinematicActionReceipt *r=action_receipts+i;
        if (r->source!=&p.actions[i].authored||r->local_ordinal!=i||
            native_actions[i].cast!=r->effective_cast||native_actions[i].targetCast!=r->target_cast||
            native_actions[i].cast>=projected.cutscene.castCount||
            native_actions[i].targetCast>=projected.cutscene.castCount) return 7;
        if (native_actions[i].kind==CS_MARVEL_FOLLOW_PATH) {
            ++paths;
            if (paths==1) printf("FollowPath local action=%zu caster=%d target=%d duration=%g source ease=(%d,%d)\n",
                i,r->effective_cast,r->target_cast,native_actions[i].duration,
                native_actions[i].easeDirection,native_actions[i].easeType);
        }
        if (native_actions[i].kind==CS_MARVEL_PLAY_ANIMATION_TYPED) {
            ++animations;
            if (animations==1) printf("PlayAnimation local action=%zu id=%.*s fallback=%.*s base=%d effective=%d\n",
                i,(int)r->animation_id.size,r->animation_id.data?(const char*)r->animation_id.data:"",
                (int)r->animation_fallback.size,r->animation_fallback.data?(const char*)r->animation_fallback.data:"",
                r->base_cast,r->effective_cast);
        }
    }
    printf("Typed dedicated metadata paths=%zu animations=%zu\n",paths,animations);
    memcpy(copied_casts,native_casts,p.cast_count*sizeof *copied_casts);
    memcpy(copied_actions,native_actions,p.action_count*sizeof *copied_actions);
    memcpy(copied_vos,native_vos,p.voice_count*sizeof *copied_vos);
    if (!marvel_stage01_native_cinematic_matches_complete(&projected,&projected.cutscene,&projected.controller,
        copied_casts,p.cast_count,copied_actions,p.action_count,copied_vos,p.voice_count)) return 8;
    if (p.voice_count) {
        copied_vos[0].sound[0]^=1;
        if (marvel_stage01_native_cinematic_matches_complete(&projected,&projected.cutscene,&projected.controller,
            copied_casts,p.cast_count,copied_actions,p.action_count,copied_vos,p.voice_count)) return 10;
        copied_vos[0]=native_vos[0];
        printf("VO rows=%zu, global start=%zu, mutation rejects\n",p.voice_count,projected.first_vo);
    }
    /* Prove the native metadata verifier refuses a stock substitution. */
    size_t chosen=0;
    while (chosen<p.action_count&&copied_actions[chosen].kind!=CS_MARVEL_FOLLOW_PATH)++chosen;
    if (chosen==p.action_count) chosen=0;
    copied_actions[chosen].kind=CS_EASING_TRANSLATION;
    if (marvel_stage01_native_cinematic_matches_complete(&projected,&projected.cutscene,&projected.controller,
        copied_casts,p.cast_count,copied_actions,p.action_count,copied_vos,p.voice_count)) return 9;
    puts("Copied native rows accepted; stock action substitution rejected");
    return 0;
}
