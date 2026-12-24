#include "marvel_stage01_class_cinematic_assets.h"
#include <stdlib.h>
#include <string.h>
static bool fail(MarvelStage01ClassCinematicAssets*a){if(a)a->failed=true;return false;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.data&&a.data==b.data&&a.size==b.size;}
static bool source_file(MarvelStage01ClassCinematicAssets*a,const MarvelCookedFileOps*ops,MarvelCookedBytes key,size_t*out)
{
    if(!a||!ops||!key.data||!key.size||!out)return false;
    for(size_t i=0;i<a->file_count;++i)if(eq(a->files[i].key,key)){
        ++a->files[i].references;*out=i;return true;
    }
    if(a->file_count>=30)return false;
    const size_t capacity=16*1024; /* actual original largest decoded occurrence 10,780 bytes */
    uint8_t*b=malloc(capacity);if(!b)return false;
    char path[256];uint8_t window[4096];MarvelCookedBytes decoded={0};
    if(marvel_cooked_open_typed(key,ops,path,sizeof path,b,capacity,window,sizeof window,&decoded)!=MARVEL_COOKED_CONTENT_OK||
       decoded.data!=b||!decoded.size){free(b);return false;}
    uint8_t*exact=realloc(b,decoded.size);if(exact)decoded.data=exact;
    size_t i=a->file_count++;a->files[i]=(MarvelStage01ClassCinematicAssetFile){key,decoded,a->generation,1};
    *out=i;return true;
}
static bool live(const MarvelStage01ClassCinematicAssets*a)
{
    return a&&a->prepared&&!a->failed&&a->generation&&a->catalog&&a->metadata.header&&
       a->writer.catalog==a->catalog&&!a->writer.failed&&a->writer.count==30&&
       a->visits==30&&a->file_count==29&&a->projected.cutscenes.complete;
}
static void *alloc_rows(size_t count,size_t bytes)
{return count&&bytes&&count<=SIZE_MAX/bytes?calloc(count,bytes):NULL;}
bool marvel_stage01_class_cinematic_assets_prepare_metadata(MarvelStage01ClassCinematicAssets*a,
    const MarvelStage01TypedCatalog*catalog,const void*level,size_t extent,const MarvelCookedFileOps*ops,uint64_t*serial)
{
    if(!a||a->prepared||a->failed||a->generation||!catalog||catalog->staged||catalog->object_count!=417||
       !catalog->accepted_scene.data||!level||!extent||
       !marvel_product_level_profile_parse(level,extent,&a->metadata)||
       !marvel_product_level_match_source_stamp(&a->metadata,MARVEL_PRODUCT_SOURCE_SCENE,catalog->accepted_scene.data,catalog->accepted_scene.size)||
       !ops||!ops->open_relative||!ops->pull||!ops->close||!serial||*serial==UINT64_MAX)return fail(a);
    const LvlHeader*h=a->metadata.header;
    if(h->cutsceneCount!=30||h->cutscenePlayerCount!=30||h->cutsceneCastCount!=140||
       h->cutsceneActionCount!=420||h->cutsceneVOCount!=13)return fail(a);
    a->catalog=catalog;a->generation=++*serial;
    MarvelStage01CinematicWriter*w=&a->writer;
    w->catalog=catalog;w->conversion=a->generation;
    w->cut_capacity=30;w->cast_capacity=h->cutsceneCastCount;w->action_capacity=h->cutsceneActionCount;w->vo_capacity=13;
#define ALLOC(P,N) do{w->P=alloc_rows(N,sizeof *w->P);if(!w->P)return fail(a);}while(0)
    ALLOC(cuts,30);ALLOC(controllers,30);ALLOC(casts,w->cast_capacity);ALLOC(actions,w->action_capacity);
    ALLOC(vos,13);ALLOC(sections,30);ALLOC(cast_receipts,w->cast_capacity);ALLOC(action_receipts,w->action_capacity);
#undef ALLOC
    a->placed=(MarvelStage01PlacedWriter){.catalog=w->catalog,.conversion=w->conversion,.capacity=30,
      .rows=alloc_rows(30,sizeof *a->placed.rows),.joins=alloc_rows(30,sizeof *a->placed.joins)};
    if(!a->placed.rows||!a->placed.joins)return fail(a);
    const uint8_t*b=(const uint8_t*)h;
    const LvlCutscene*c=(const LvlCutscene*)(b+h->cutscenesOffset);
    const LvlCutscenePlayer*cp=(const LvlCutscenePlayer*)(b+h->cutscenePlayersOffset);
    const LvlCutsceneCast*cast=(const LvlCutsceneCast*)(b+h->cutsceneCastsOffset);
    const LvlCutsceneAction*action=(const LvlCutsceneAction*)(b+h->cutsceneActionsOffset);
    const LvlCutsceneVO*vo=(const LvlCutsceneVO*)(b+h->cutsceneVOsOffset);
    for(size_t i=0;i<w->catalog->object_count;++i){
        const MarvelStage01TypedActor*actor=w->catalog->objects+i;
        if(actor->is_texture||actor->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER)continue;
        size_t n=w->count;const MarvelCookedRoleField*key=marvel_stage01_typed_scalar(w->catalog,actor,"CutscenePlayer","CutscenePath");
        if(n>=30||cp[n].cutscene!=(int32_t)n||c[n].castCount<0||c[n].actionCount<0||
           c[n].firstCast<0||c[n].firstAction<0||
           (size_t)c[n].firstCast>w->cast_capacity||(size_t)c[n].castCount>w->cast_capacity-(size_t)c[n].firstCast||
           (size_t)c[n].firstAction>w->action_capacity||(size_t)c[n].actionCount>w->action_capacity-(size_t)c[n].firstAction||
           !key||key->kind!=MARVEL_ROLE_STRING||!key->value.text[0].size||
           !source_file(a,ops,key->value.text[0],a->source_file+n))return fail(a);
        const MarvelStage01ClassCinematicAssetFile*f=a->files+a->source_file[n];
        ++a->visits;
        /* One mutable source program per placed source property assignment.
         * Source chapter storage bounded by actual original 30-source census
         * exactly one chapter each; not a substituted/empty chapter sequence. */
        MarvelNYCutBuffers*buf=a->buffers+n;
        *buf=(MarvelNYCutBuffers){.casts=alloc_rows(c[n].castCount?c[n].castCount:1,sizeof *buf->casts),
          .chapters=alloc_rows(1,sizeof *buf->chapters),.actions=alloc_rows(c[n].actionCount?c[n].actionCount:1,sizeof *buf->actions),
          .casts_size=(size_t)c[n].castCount,.chapters_size=1,.actions_size=(size_t)c[n].actionCount};
        a->voices[n]=alloc_rows(13,sizeof *a->voices[n]);
        MarvelCookedActionIssue error={0};
        if(!buf->casts||!buf->chapters||!buf->actions||!a->voices[n]||
           !marvel_ny_cut_program_read_complete(f->decoded,buf,a->voices[n],13,a->programs+n,&error))return fail(a);
        MarvelStage01CinematicRoomSource s={.room=w->catalog,.scene_payload=w->catalog->accepted_scene,
          .logical_key=key->value.text[0],.selected_payload=f->decoded,.actor_ordinal=i,.actor_guid=actor->common.id,.program=a->programs+n};
        if(!marvel_stage01_emit_native_cinematic(w,&a->placed,&s))return fail(a);
        const MarvelStage01NativeCinematicSections*section=w->sections+n;
        if(section->first_vo>13||section->vo_count>13-section->first_vo||
           !marvel_stage01_native_cinematic_matches_complete(section,c+n,cp+n,cast+c[n].firstCast,c[n].castCount,
               action+c[n].firstAction,c[n].actionCount,vo+section->first_vo,section->vo_count))return fail(a);
    }
    if(a->visits!=30||w->count!=30||w->cast_count!=140||w->action_count!=h->cutsceneActionCount||w->vo_count!=13||
       !marvel_stage01_finish_native_cinematics(w,&a->placed,&a->projected))return fail(a);
    size_t total=0;
    for(size_t i=0;i<a->file_count;++i)total+=a->files[i].references;
    if(total!=30||a->file_count!=29)return fail(a);
    a->prepared=true;return live(a);
}
bool marvel_stage01_class_cinematic_assets_prepare(MarvelStage01ClassCinematicAssets*a,
    const MarvelStage01ClassAdmissionProof*p,const MarvelCookedFileOps*ops,uint64_t*serial)
{
    if(!a||!p||!p->prepared||p->failed||p->constructed||!p->profile.header||!p->plan.catalog||
       p->plan.join_count!=412||p->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF||!p->room.scene)return fail(a);
    /* Actual class proof retains parsed complete native artifact; derive
     * extent from its validated source trailer, including its offset. */
    const uint8_t*base=(const uint8_t*)p->profile.header;
    const size_t offset=(size_t)((const uint8_t*)p->profile.trailer-base);
    if(offset!=p->profile.header->stringsOffset||p->profile.trailer->extent>SIZE_MAX-offset)return fail(a);
    const size_t extent=offset+p->profile.trailer->extent;
    if(!marvel_stage01_class_cinematic_assets_prepare_metadata(a,p->plan.catalog,base,extent,ops,serial))return fail(a);
    a->proof=p;return true;
}
bool marvel_stage01_class_cinematic_assets_owns(const MarvelStage01ClassCinematicAssets*a,
    const MarvelStage01ClassCinematicBatch*b,const MarvelStage01ClassCinematicEntry*e)
{
    if(!live(a)||!a->proof||!a->proof->prepared||a->proof->failed||a->proof->room.phase!=MARVEL_STAGE01_ROOM_CLASS_PROOF||
       !a->proof->room.scene||!b||!e||b->writer!=&a->writer||b->programs!=a->programs||b->scope->proof!=a->proof||
       e->owner!=b||!e->native_row||e->native_row->data<0||(size_t)e->native_row->data>=30)return false;
    size_t n=e->native_row->data;
    const MarvelStage01NativeCinematicSections*s=a->writer.sections+n;
    const MarvelStage01ClassCinematicAssetFile*f=a->files+a->source_file[n];
    return e==b->entries+n&&e->source==s&&e->program==a->programs+n&&s->source.program==e->program&&
       f->generation==a->generation&&f->references&&eq(f->key,s->source.logical_key)&&same(f->decoded,s->source.selected_payload)&&
       same(f->decoded,e->program->accepted_payload);
}
bool marvel_stage01_class_cinematic_assets_release(MarvelStage01ClassCinematicAssets*a)
{
    if(!a||!a->generation)return false;
    /* Caller must retire all actual native bound CP storage and revoke the
     * source class proof before releasing borrowed original program bytes. */
    if(a->proof&&a->proof->prepared&&a->proof->constructed)return false;
    for(size_t i=0;i<a->file_count;++i)free((void*)a->files[i].decoded.data);
    for(size_t i=0;i<30;++i){free(a->buffers[i].casts);free(a->buffers[i].chapters);free(a->buffers[i].actions);free(a->voices[i]);}
    free(a->writer.cuts);free(a->writer.controllers);free(a->writer.casts);free(a->writer.actions);
    free(a->writer.vos);free(a->writer.sections);free(a->writer.cast_receipts);free(a->writer.action_receipts);
    free(a->placed.rows);free(a->placed.joins);*a=(MarvelStage01ClassCinematicAssets){0};return true;
}
