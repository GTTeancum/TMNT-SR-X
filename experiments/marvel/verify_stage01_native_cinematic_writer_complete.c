/* Host-only actual typed original Scene and all 30 retained source
 * Cutscene payloads selected by exact original source member. Native
 * metadata writer close is not runtime driver bind or room mount. */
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
static MarvelNYCutCast casts[30][256];
static MarvelNYCutChapter chapters[30][32];
static MarvelNYCutAction actions[30][1024];
static MarvelCookedVoice voices[30][128];
static MarvelNYCutProgram programs[30];
static LvlCutscene cut[30];
static LvlCutscenePlayer controllers[30];
static LvlCutsceneCast native_casts[1024];
static LvlCutsceneAction native_actions[4096];
static LvlCutsceneVO native_vos[128];
static MarvelStage01NativeCinematicSections sections[30];
static MarvelStage01CinematicCastReceipt cast_receipts[1024];
static MarvelStage01CinematicActionReceipt action_receipts[4096];
static LvlObject rows[128];
static MarvelStage01ActorJoin joins[128];
int main(int argc,char **argv)
{
    assert(argc==3);
    MarvelStage01TypedCatalog catalog={.objects=actors,.object_capacity=600,
        .fields=fields,.field_capacity=100000,.groups=groups,.group_capacity=300,
        .members=members,.member_capacity=4000};
    MarvelCookedSceneData scene;
    MarvelCookedBytes sr=file(argv[1]),raw[30];
    assert(marvel_stage01_typed_catalog_read(&catalog,sr,&scene));
    MarvelStage01PlacedWriter p={.catalog=&catalog,.conversion=1,.rows=rows,.joins=joins,.capacity=128};
    MarvelStage01CinematicWriter w={.catalog=&catalog,.conversion=1,.cuts=cut,.controllers=controllers,
        .casts=native_casts,.actions=native_actions,.vos=native_vos,.sections=sections,.cast_receipts=cast_receipts,
        .action_receipts=action_receipts,.cut_capacity=30,.cast_capacity=1024,.action_capacity=4096,.vo_capacity=128};
    size_t nodes=0,curves=0;
    for(size_t i=0;i<catalog.object_count;++i) {
        const MarvelStage01TypedActor *a=catalog.objects+i;
        if(a->is_texture)continue;
        if(a->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE) {
            assert(marvel_stage01_emit_native_cutscene_node(&p,i));++nodes;
        } else if(a->type==MARVEL_COOKED_STAGE_CURVE) {
            assert(marvel_stage01_emit_native_curve(&p,i));++curves;
        } else if(a->type==MARVEL_COOKED_STAGE_CUTSCENE_PLAYER) {
            size_t n=w.count;assert(n<30);
            char filename[1024];snprintf(filename,sizeof filename,"%s/cinematic_%zu",argv[2],i);
            raw[n]=file(filename); /* private source selected/retained by exact typed reader owner */
            const MarvelNYCutBuffers buffers={casts[n],chapters[n],actions[n],256,32,1024};
            MarvelCookedActionIssue issue={0};
            assert(marvel_ny_cut_program_read_complete(raw[n],&buffers,voices[n],128,programs+n,&issue));
            const MarvelCookedRoleField *path=marvel_stage01_typed_scalar(&catalog,a,"CutscenePlayer","CutscenePath");
            assert(path&&path->kind==MARVEL_ROLE_STRING&&path->value.text[0].size);
            MarvelStage01CinematicRoomSource source={.room=&catalog,.scene_payload=sr,
                .logical_key=path->value.text[0],.selected_payload=raw[n],.actor_ordinal=i,
                .actor_guid=a->common.id,.program=programs+n};
            assert(marvel_stage01_emit_native_cinematic(&w,&p,&source));
        }
    }
    MarvelStage01NativeSections out={0};
    assert(w.count==30&&curves==4&&nodes==46&&w.vo_count==13);
    assert(marvel_stage01_finish_native_cinematics(&w,&p,&out));
    assert(out.cutscenes.complete&&out.cutscene_actions.count==w.action_count&&
           out.cutscene_casts.count==w.cast_count&&out.cutscene_vos.complete&&out.cutscene_vos.count==13);
    assert(p.count==80);
    for(size_t k=0;k<w.count;++k) {
        const LvlCutscene *c=cut+k;
        assert(marvel_stage01_native_cinematic_matches_complete(sections+k,c,controllers+k,
            native_casts+c->firstCast,c->castCount,native_actions+c->firstAction,c->actionCount,
            native_vos+sections[k].first_vo,sections[k].vo_count));
    }
    MarvelStage01NativeSections mutated={0};
    native_vos[0].sound[0]^=1;
    assert(!marvel_stage01_finish_native_cinematics(&w,&p,&mutated)&&!mutated.cutscene_vos.complete);
    native_vos[0].sound[0]^=1;
    native_actions[0].kind=CS_EASING_TRANSLATION;
    assert(!marvel_stage01_finish_native_cinematics(&w,&p,&mutated)&&!mutated.cutscene_actions.complete);
    printf("All %zu original eager cinematic controller rows emitted: %zu native casts, %zu typed metadata actions, %zu exact voice rows; complete sections passed, VO/action mutation refused. %zu original CutsceneNodes, %zu CurveObjects.\n",w.count,w.cast_count,w.action_count,w.vo_count,nodes,curves);
    for(size_t i=0;i<w.count;++i)free((void*)raw[i].data);
    free((void*)sr.data);
}
