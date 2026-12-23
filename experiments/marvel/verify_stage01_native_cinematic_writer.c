/* Host-only real typed private Scene plus four original Cutscene payloads.
 * Writer appends actual source contiguous metadata; this does not execute. */
#include "marvel_stage01_native_cinematic_writer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char *path)
{
    FILE *f=fopen(path,"rb");assert(f&&fseek(f,0,SEEK_END)==0);
    long n=ftell(f);assert(n>0&&fseek(f,0,SEEK_SET)==0);
    uint8_t *b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);
    fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
static MarvelStage01TypedActor actors[600];
static MarvelCookedRoleField fields[100000];
static MarvelStage01TypedGroup groups[300];
static MarvelCookedGuid members[4000];
static MarvelNYCutCast casts[4][64];
static MarvelNYCutChapter chapters[4][32];
static MarvelNYCutAction actions[4][128];
static MarvelNYCutProgram programs[4];
static LvlCutscene cut[4];
static LvlCutscenePlayer controllers[4];
static LvlCutsceneCast native_casts[64];
static LvlCutsceneAction native_actions[256];
static MarvelStage01NativeCinematicSections sections[4];
static MarvelStage01CinematicCastReceipt cast_receipts[64];
static MarvelStage01CinematicActionReceipt action_receipts[256];
static LvlObject rows[128];
static MarvelStage01ActorJoin joins[128];
int main(int argc,char **argv)
{
    assert(argc==6);
    MarvelStage01TypedCatalog catalog={.objects=actors,.object_capacity=600,
        .fields=fields,.field_capacity=100000,.groups=groups,.group_capacity=300,
        .members=members,.member_capacity=4000};
    MarvelCookedSceneData scene;
    MarvelCookedBytes sr=file(argv[1]),raw[4];
    assert(marvel_stage01_typed_catalog_read(&catalog,sr,&scene));
    for(size_t i=0;i<4;++i) {
        raw[i]=file(argv[i+2]);
        const MarvelNYCutBuffers buffers={casts[i],chapters[i],actions[i],64,32,128};
        MarvelCookedActionIssue issue={0};
        assert(marvel_ny_cut_program_read(raw[i],&buffers,programs+i,&issue));
    }
    MarvelStage01PlacedWriter p={.catalog=&catalog,.conversion=1,.rows=rows,.joins=joins,.capacity=128};
    MarvelStage01CinematicWriter w={.catalog=&catalog,.conversion=1,.cuts=cut,.controllers=controllers,
        .casts=native_casts,.actions=native_actions,.sections=sections,.cast_receipts=cast_receipts,
        .action_receipts=action_receipts,.cut_capacity=4,.cast_capacity=64,.action_capacity=256};
    size_t nodes=0,curves=0,all_cinematics=0;
    const size_t expected_ordinal[]={74,379,388,399};
    const int expected_casts[]={21,17,3,13},expected_actions[]={29,69,13,61};
    for(size_t i=0;i<catalog.object_count;++i) {
        const MarvelStage01TypedActor *a=catalog.objects+i;
        if(a->is_texture)continue;
        if(a->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE) {
            assert(marvel_stage01_emit_native_cutscene_node(&p,i));++nodes;
        } else if(a->type==MARVEL_COOKED_STAGE_CURVE) {
            assert(marvel_stage01_emit_native_curve(&p,i));++curves;
        } else if(a->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER) {
            ++all_cinematics;size_t n=w.count;
            if(n>=4||i!=expected_ordinal[n])continue;
            const MarvelCookedRoleField *path=marvel_stage01_typed_scalar(&catalog,a,"CutscenePlayer","CutscenePath");
            assert(path&&path->kind==MARVEL_ROLE_STRING);
            MarvelStage01CinematicRoomSource source={.room=&catalog,.scene_payload=sr,
                .logical_key=path->value.text[0],.selected_payload=raw[n],.actor_ordinal=i,
                .actor_guid=a->common.id,.program=programs+n};
            assert(marvel_stage01_emit_native_cinematic(&w,&p,&source));
            assert(cut[n].castCount==expected_casts[n]&&cut[n].actionCount==expected_actions[n]);
        }
    }
    MarvelStage01NativeSections out={0};
    assert(!marvel_stage01_finish_native_cinematics(&w,&p,&out));
    assert(w.count==4&&curves==4&&w.cast_count==54&&w.action_count==172);
    assert(all_cinematics==30&&!out.cutscenes.complete&&!out.cutscene_actions.complete);
    for(size_t k=0;k<w.count;++k) {
        const LvlCutscene *c=cut+k;
        assert(marvel_stage01_native_cinematic_matches(sections+k,c,controllers+k,
            native_casts+c->firstCast,c->castCount,native_actions+c->firstAction,c->actionCount));
    }
    native_actions[0].kind=CS_EASING_TRANSLATION;
    assert(!marvel_stage01_native_cinematic_matches(sections,cut,controllers,
        native_casts,cut[0].castCount,native_actions,cut[0].actionCount));
    printf("Four of 30 original cinematic rows emitted: 54 native casts, 172 native metadata actions, %zu original CutsceneNode and %zu CurveObject carriers; stock action substitution refused; full native sections intentionally unsealed.\n",nodes,curves);
    for(size_t i=0;i<4;++i) free((void*)raw[i].data);
    free((void*)sr.data);
}
