#include "marvel_stage01_visual_package_preflight.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>

typedef struct {
    MarvelLevel01VisualPackage *package;
    uint8_t visual_sha[32],art_sha[32];
    uint64_t generation;
} Authority;
static bool digest(const char *hex,uint8_t out[32])
{
    if(!hex||strlen(hex)!=64)return false;
    for(unsigned i=0;i<32;++i){
        unsigned v=0;
        for(unsigned j=0;j<2;++j){const char c=hex[2*i+j];if(c>='0'&&c<='9')v=v*16u+(unsigned)(c-'0');
            else if(c>='a'&&c<='f')v=v*16u+(unsigned)(c-'a'+10);else return false;}
        out[i]=(uint8_t)v;
    }
    return true;
}
static bool authority(void *opaque,uint64_t gen,const void *visual,size_t vn,const void *art,size_t an)
{
    const Authority *a=opaque;uint8_t vd[32],ad[32];
    const MarvelLevel01VisualPackage *p=a?a->package:NULL;
    if(!a||!p||gen!=a->generation||gen!=p->conversion||
        visual!=p->visual_manifest.data||vn!=p->visual_manifest.size||
        art!=p->art_manifest.data||an!=p->art_manifest.size)return false;
    marvel_source_sha256(visual,vn,vd);marvel_source_sha256(art,an,ad);
    return !memcmp(vd,a->visual_sha,32)&&!memcmp(ad,a->art_sha,32);
}
bool marvel_stage01_visual_package_preflight(MarvelStage01VisualPackagePreflight *proof,
    const MarvelStage01NativeStagePreflight *stage,const MarvelStage01TypedCatalog *catalog,
    MarvelCookedBytes priorities,const void *level,size_t bytes,uint64_t *serial,
    const char *visual_hex,const char *art_hex)
{
    if(!proof||proof->accepted||!stage||!stage->loaded||!stage->source||!catalog||
        !priorities.data||!priorities.size||!level||!bytes||!serial||*serial==UINT64_MAX)return false;
    proof->step=1;
    Authority a={0};
    if(!digest(visual_hex,a.visual_sha)||!digest(art_hex,a.art_sha))return false;
    size_t vn=0,an=0;
    void *visual=dataReadFile("manifest/Level01.visual.mvis",&vn);
    void *art=dataReadFile("manifest/Level01.art.mart",&an);
    bool ok=false;
    MarvelLevel01VisualPackage *p=calloc(1,sizeof *p);
    if(!visual||!vn||!art||!an||!p)goto retire;
    /* Storage sized for actual complete source counts; no silent partial
     * material/actor/append truncation. */
    p->materials=calloc(16,sizeof *p->materials);p->material_capacity=16;
    p->appends=calloc(417,sizeof *p->appends);p->append_capacity=417;
    p->storage.rows=calloc(412,sizeof *p->storage.rows);
    p->storage.joins=calloc(412,sizeof *p->storage.joins);p->storage.placed_capacity=412;
    p->storage.basic_records=calloc(60,sizeof *p->storage.basic_records);
    p->storage.basic_receipts=calloc(60,sizeof *p->storage.basic_receipts);p->storage.basic_capacity=60;
    if(!p->materials||!p->appends||!p->storage.rows||!p->storage.joins||
        !p->storage.basic_records||!p->storage.basic_receipts)goto retire;
    p->source=stage->source;p->catalog=catalog;p->scene=stage->source->original.scene_bytes;
    p->playfield=stage->source->original.playfield_bytes;p->priorities=priorities;
    p->stage=(MarvelCookedBytes){stage->stage.blob,stage->adopted_bytes};
    p->visual_manifest=(MarvelCookedBytes){visual,vn};p->art_manifest=(MarvelCookedBytes){art,an};
    p->conversion=++*serial;a.package=p;a.generation=p->conversion;
    p->authority_ctx=&a;p->owns_package=authority;
    proof->generation=p->conversion;
    proof->step=2;
    if(!authority(&a,p->conversion,visual,vn,art,an))goto retire;
    proof->step=3;
    if(!marvel_level01_visual_package_prepare(p,level,bytes))goto retire;
    proof->materials=(uint32_t)p->material_count;proof->appends=(uint32_t)p->append_count;
    proof->joins=(uint32_t)p->receipts.placed.count;proof->basics=(uint32_t)p->receipts.basics.count;
    proof->static_sheets=(uint32_t)p->paired.independent_sheet_count;
    proof->accepted=p->accepted&&proof->materials==16&&proof->appends==417&&proof->joins==412&&
        proof->basics==60&&proof->static_sheets==8;
    if(proof->accepted)proof->step=4;
#ifdef MARVEL_BASIC_SHELL_GATE_BUILD
    if(proof->accepted&&(!proof->basic_shell||!marvel_stage01_basic_shell_preflight(proof->basic_shell,p,
        proof->native_resources,level,bytes))){proof->accepted=false;goto retire;}
    if(proof->accepted)proof->step=5;
#endif
    ok=proof->accepted&&(!proof->visit_retained||proof->visit_retained(proof->retained_ctx,p,level,bytes));
retire:
    if(p){marvel_level01_visual_package_retire(p);free(p->materials);free(p->appends);
        free(p->storage.rows);free(p->storage.joins);free(p->storage.basic_records);
        free(p->storage.basic_receipts);free(p);}
    free(visual);free(art);
    return ok;
}
