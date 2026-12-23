/* Host private test of actual strict Scene source and independently verified
 * native canonical ANM assets and candidate bytes. No Scene mount. */
#include "marvel_stage01_native_basic_writer.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes read_blob(const char *path)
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
static LvlObject rows[128];
static MarvelStage01ActorJoin joins[128];
static LvlBasicAnim records[60];
static MarvelStage01BasicReceipt receipts[60];
static AnimSet sets[60];
static char keys[60][96];
int main(int argc,char **argv)
{
    assert(argc==6);
    MarvelStage01TypedCatalog c={.objects=actors,.object_capacity=600,.fields=fields,.field_capacity=100000,
        .groups=groups,.group_capacity=300,.members=members,.member_capacity=4000};
    MarvelCookedBytes source=read_blob(argv[1]),playfield=read_blob(argv[4]),priorities=read_blob(argv[5]);
    MarvelCookedSceneData scene;assert(marvel_stage01_typed_catalog_read(&c,source,&scene));
    MarvelStage01PlacedWriter p={.catalog=&c,.conversion=1,.rows=rows,.joins=joins,.capacity=128};
    MarvelStage01BasicWriter w={.catalog=&c,.conversion=1,.records=records,.receipts=receipts,.capacity=60};
    size_t all=0,fresh=0,flat=0;
    for(size_t i=0;i<c.object_count;++i) {
        const MarvelStage01TypedActor *a=actors+i;
        if(a->is_texture||(a->type!=MARVEL_COOKED_STAGE_BASIC_ANIMATED&&a->type!=MARVEL_COOKED_STAGE_BASIC_SHADOW))continue;
        size_t n=all++;
        const MarvelCookedRoleField *f=marvel_stage01_typed_scalar(&c,a,"BasicAnimatedGameObject","AnimationSet");
        assert(f&&f->kind==MARVEL_ROLE_STRING);
        MarvelCookedBytes b=f->value.text[0];assert(b.size+10<sizeof keys[n]);
        memcpy(keys[n],"anim/",5);
        for(size_t k=0;k<b.size;++k)keys[n][5+k]=b.data[k]=='\\'?'/':(char)b.data[k];
        memcpy(keys[n]+5+b.size,".anm",5);
        char path[1024];snprintf(path,sizeof path,"%s/%s",argv[2],keys[n]);
        MarvelCookedBytes anm=read_blob(path);
        assert(animDataParse(sets+n,(void *)anm.data,anm.size));
        MarvelStage01BasicMaterial material={.source_ordinal=i,.set=sets+n,.canonical_native_key=keys[n],
            .original_playfield=playfield,.original_priorities=priorities};
        LvlBasicAnim expected;MarvelStage01BasicReceipt proof;
        if(i==127) {
            MarvelStage01BasicMaterial missing=material;missing.original_playfield=(MarvelCookedBytes){0};
            assert(!marvel_stage01_project_native_basic(&c,i,&missing,&expected,&proof));
        }
        assert(marvel_stage01_project_native_basic(&c,i,&material,&expected,&proof));
        if(proof.orientation==1) {assert(i==127&&proof.clip==1&&proof.palette_row==-1);++flat;}
        snprintf(path,sizeof path,"%s/ordinal-%03zu.record",argv[3],i);
        MarvelCookedBytes candidate=read_blob(path);
        assert(candidate.size==sizeof expected);
        if(memcmp(candidate.data,&expected,sizeof expected)) {
            size_t off=0;while(off<sizeof expected&&candidate.data[off]==((uint8_t *)&expected)[off])++off;
            fprintf(stderr,"candidate mismatch source %zu byte %zu\n",i,off);return 2;
        }
        assert(marvel_stage01_emit_native_basic(&w,&p,i,&material)&&
               !memcmp(&records[w.count-1],candidate.data,sizeof expected));
        if(proof.fresh_required)++fresh;
        free((void *)candidate.data);
    }
    assert(all==60&&w.count==60&&p.count==60&&fresh==6&&flat==1);
    MarvelStage01NativeSections sections={0};
    assert(marvel_stage01_finish_native_basic(&w,&p,&sections)&&sections.basic_anims.complete);
    printf("Actual source Basic writer: %zu of %zu exact packed records appended, %zu fresh-only, Taxi row127 accepted only with actual original 3D background layer proof. Complete metadata section passed, runtime draw binding still required.\n",w.count,all,fresh);
    for(size_t i=0;i<all;++i)animDataFree(sets+i);
    free((void*)source.data);free((void*)playfield.data);free((void*)priorities.data);
}
