#include "marvel_level01_visual_package.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>

static uint32_t le(const uint8_t*p)
{return p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.data&&b.data&&a.data==b.data&&a.size==b.size&&a.size;}
static bool stamp(const uint8_t*p,MarvelCookedBytes b)
{
    uint8_t d[32];
    if(!b.data||!b.size||b.size!=le(p))return false;
    marvel_product_sha256(b.data,b.size,d);
    return !memcmp(d,p+4,32);
}
static bool manifest_authority(void*ctx,uint64_t gen,const void*raw,size_t n)
{
    MarvelLevel01VisualPackage*p=ctx;
    return p&&gen==p->conversion&&raw==p->art_manifest.data&&n==p->art_manifest.size&&
        p->owns_package(p->authority_ctx,gen,p->visual_manifest.data,p->visual_manifest.size,raw,n);
}
static bool sheet(void*ctx,const MarvelNativeArtifactManifest*m,const char*key)
{
    MarvelLevel01VisualPackage*p=ctx;
    if(!p||m!=&p->artifacts)return false;
    size_t n=0;void*raw=dataReadFile(key,&n);
    bool ok=raw&&marvel_native_artifact_verify(m,key,1,raw,n);
    free(raw);return ok;
}
static bool source_key(const MarvelProductReadReceiptInput*in,size_t ordinal,char key[96])
{
    if(!in||!in->catalog||ordinal>=in->catalog->object_count)return false;
    const MarvelStage01TypedActor*a=in->catalog->objects+ordinal;
    if(a->type!=MARVEL_COOKED_STAGE_BASIC_ANIMATED&&a->type!=MARVEL_COOKED_STAGE_BASIC_SHADOW)return false;
    const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(in->catalog,a,"BasicAnimatedGameObject","AnimationSet");
    if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;
    MarvelCookedBytes s=f->value.text[0];
    if(s.size<11||s.size>86||!s.data||memcmp(s.data,"Animations\\",11)||memchr(s.data,0,s.size))return false;
    memcpy(key,"anim/",5);
    for(size_t i=0;i<s.size;i++)key[5+i]=s.data[i]=='\\'?'/':(char)s.data[i];
    memcpy(key+5+s.size,".anm",5);
    return true;
}
static bool input_matches(MarvelLevel01VisualPackage*p,const MarvelProductReadReceiptInput*in)
{
    return p&&in&&p->artifacts.accepted&&p->catalog==in->catalog&&
        p->conversion==in->actual_conversion_owner&&same(p->scene,in->scene)&&
        same(p->playfield,in->playfield)&&same(p->priorities,in->priorities)&&same(p->stage,in->native_stage);
}
static bool read_material(void*ctx,const MarvelProductReadReceiptInput*in,size_t ordinal,
    const LvlBasicAnim*row,MarvelStage01BasicMaterial*out)
{
    MarvelLevel01VisualPackage*p=ctx;char key[96]={0};
    if(!input_matches(p,in)||!out||!row||!source_key(in,ordinal,key)||
       !memchr(row->animSet,0,sizeof row->animSet)||strcmp(row->animSet,key)||
       !marvel_native_artifact_has(&p->artifacts,key,0))return false;
    MarvelLevel01RetainedMaterial*m=NULL;
    for(size_t i=0;i<p->material_count;i++)if(!strcmp(p->materials[i].key,key)){m=p->materials+i;break;}
    if(!m){
        if(p->material_count>=p->material_capacity)return false;
        m=p->materials+p->material_count;memset(m,0,sizeof *m);
        void*raw=dataReadFile(key,&m->bytes);
        if(!raw||!marvel_native_artifact_verify(&p->artifacts,key,0,raw,m->bytes)){free(raw);return false;}
        if(!animDataParse(&m->metadata,raw,m->bytes))return false;
        if(!marvel_native_artifact_verify_anim(&p->artifacts,key,raw,m->bytes,&m->metadata,sheet,p)){
            animDataFree(&m->metadata);return false;
        }
        memcpy(m->key,key,strlen(key)+1);p->material_count++;
    }
    *out=(MarvelStage01BasicMaterial){.source_ordinal=ordinal,.set=&m->metadata,.canonical_native_key=m->key,
        .original_playfield=p->playfield,.original_priorities=p->priorities};
    return true;
}
static bool owns_material(void*ctx,const MarvelProductReadReceiptInput*in,size_t ordinal,const MarvelStage01BasicMaterial*m)
{
    MarvelLevel01VisualPackage*p=ctx;char key[96]={0};
    if(!input_matches(p,in)||!m||m->source_ordinal!=ordinal||
       !source_key(in,ordinal,key)||!same(m->original_playfield,p->playfield)||
       !same(m->original_priorities,p->priorities))return false;
    for(size_t i=0;i<p->material_count;i++){
        const MarvelLevel01RetainedMaterial*r=p->materials+i;
        if(m->set==&r->metadata&&m->canonical_native_key==r->key&&!strcmp(key,r->key)&&r->metadata.blob)
            return marvel_native_artifact_verify(&p->artifacts,key,0,r->metadata.blob,r->bytes);
    }
    return false;
}
bool marvel_level01_visual_package_prepare(MarvelLevel01VisualPackage*p,const void*level,size_t n)
{
    if(!p||p->accepted||p->material_count||p->append_count||p->artifacts.accepted||
       !p->source||!p->source->admitted||!p->catalog||p->catalog->staged||
       !p->conversion||!p->owns_package||!p->materials||!p->material_capacity||!p->appends||
       !same(p->scene,p->source->original.scene_bytes)||!same(p->scene,p->catalog->accepted_scene)||
       !same(p->playfield,p->source->original.playfield_bytes)||
       !p->visual_manifest.data||p->visual_manifest.size<192||!p->stage.data||p->stage.size<sizeof(TstgHeader))
        return false;
    const uint8_t*b=p->visual_manifest.data;
    uint32_t count=le(b+8);
    if(memcmp(b,"MVIS",4)||le(b+4)!=1||!count||count!=p->catalog->object_count||
       count>p->append_capacity||count>(SIZE_MAX-192)/32||p->visual_manifest.size!=192+(size_t)count*32||
       !stamp(b+12,p->stage)||!stamp(b+48,p->scene)||!stamp(b+84,p->playfield)||
       !stamp(b+120,p->priorities)||!stamp(b+156,p->art_manifest)||
       !marvel_native_artifact_admit(&p->artifacts,p->art_manifest.data,p->art_manifest.size,p->conversion,
          manifest_authority,p))return false;
    for(uint32_t i=0;i<count;i++){
        const uint8_t*a=b+192+(size_t)i*32;uint32_t role=le(a),ord=le(a+8);
        if(role>MARVEL_STAGE_LOOKUP||ord>=count||
           memcmp(p->catalog->objects[ord].common.id.identity,a+16,16))goto fail;
        MarvelStage01StageAppend*r=p->appends+i;
        *r=(MarvelStage01StageAppend){.role=(MarvelStage01StageRole)role,.index=le(a+4),.source_ordinal=ord,.byte_offset=le(a+12)};
        memcpy(r->guid.identity,a+16,16);
    }
    p->append_count=count;
    MarvelProductReadReceiptInput in={.decoded=level,.extent=n,.catalog=p->catalog,.scene=p->scene,
        .playfield=p->playfield,.priorities=p->priorities,.native_stage=p->stage,.actual_conversion_owner=p->conversion};
    MarvelProductReadReceiptOps ops={.ctx=p,.read_basic_material=read_material,.owns_basic_material=owns_material};
    if(!marvel_stage01_read_product_metadata_receipts(&in,&p->storage,&ops,&p->receipts))goto fail;
    TstgHeader hdr;memcpy(&hdr,p->stage.data,sizeof hdr);
    /* Independent canonical static sheet file proof, not hdr.sheetCount
     * alone. The actual Stage loader separately verifies texture residency. */
    if(hdr.sheetCount==0||hdr.stringBytes>p->stage.size||
       sizeof hdr+(size_t)hdr.sheetCount*4>p->stage.size-hdr.stringBytes)goto fail;
    size_t verified_sheets=0;
    const uint8_t*strings=p->stage.data+p->stage.size-hdr.stringBytes;
    for(unsigned i=0;i<hdr.sheetCount;i++){
        uint32_t off=le(p->stage.data+sizeof hdr+i*4);
        if(off>=hdr.stringBytes||!memchr(strings+off,0,hdr.stringBytes-off))goto fail;
        const char*key=(const char*)strings+off;
        for(unsigned j=0;j<i;j++){
            uint32_t previous=le(p->stage.data+sizeof hdr+j*4);
            if(!strcmp(key,(const char*)strings+previous))goto fail;
        }
        if(!sheet(p,&p->artifacts,key))goto fail;
        verified_sheets++;
    }
    p->paired=(MarvelStage01PairedStageInput){.conversion=p->conversion,.original=&p->source->original,
        .actual_stage_key="stage/Level/Scene2d/Level01/Level01.stg",.decoded_stage=p->stage.data,
        .actual_scene_key="Level/Scene2d/Level01/Level01",.approved_level_key="level/Level01_story.lvl",
        .stage_extent=p->stage.size,.independent_sheet_count=verified_sheets};
    if(!marvel_stage01_verify_paired_stage_metadata(&p->paired,&p->receipts.placed,&p->receipts.basics,p->appends,p->append_count))goto fail;
    p->accepted=true;return true;
fail:
    marvel_level01_visual_package_retire(p);return false;
}
bool marvel_level01_visual_package_bridge(MarvelLevel01VisualPackage*p,MarvelLevel01LiveDrawBridge*b)
{
    if(!p||!p->accepted||!b||b->prepared)return false;
    b->source=p->source;b->paired_stage=&p->paired;b->placed=&p->receipts.placed;b->basics=&p->receipts.basics;
    b->stage_appends=p->appends;b->stage_append_count=p->append_count;b->artifacts=&p->artifacts;
    return true;
}
void marvel_level01_visual_package_retire(MarvelLevel01VisualPackage*p)
{
    if(!p)return;
    for(size_t i=0;i<p->material_count;i++)if(p->materials[i].metadata.blob)animDataFree(&p->materials[i].metadata);
    p->material_count=0;p->append_count=0;p->accepted=false;
    memset(&p->artifacts,0,sizeof p->artifacts);memset(&p->receipts,0,sizeof p->receipts);memset(&p->paired,0,sizeof p->paired);
}
