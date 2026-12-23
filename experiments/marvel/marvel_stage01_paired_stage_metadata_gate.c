#include "marvel_stage01_paired_stage_metadata_gate.h"
#include <string.h>
static const char *str(const uint8_t *base,size_t n,uint32_t off)
{ return off<n&&memchr(base+off,0,n-off)?(const char*)base+off:NULL; }
bool marvel_stage01_verify_paired_stage_metadata(const MarvelStage01PairedStageInput *stage,
    const MarvelStage01PlacedWriter *w,const MarvelStage01BasicWriter *bw,
    const MarvelStage01StageAppend *appends,size_t n)
{
    MarvelTstgAdoptedTerrain terrain;
    if(!stage||!w||!bw||!appends||w->failed||bw->failed||w->catalog!=bw->catalog||!w->catalog||
       stage->conversion!=w->conversion||bw->conversion!=w->conversion||!stage->original||
       !stage->actual_stage_key||strcmp(stage->actual_stage_key,"stage/Level/Scene2d/Level01/Level01.stg")||
       stage->original->scene_bytes.data!=w->catalog->accepted_scene.data||
       stage->original->scene_bytes.size!=w->catalog->accepted_scene.size||
       n!=w->catalog->object_count||n>SCENE_MAX_OBJECTS||
       !marvel_stage01_tstg_preflight_matched_terrain(stage->original,stage->decoded_stage,stage->stage_extent,&terrain))return false;
    TstgHeader h;memcpy(&h,stage->decoded_stage,sizeof h);
    if(h.sheetCount!=stage->independent_sheet_count||h.priorityCount!=26||
       (size_t)h.spriteCount+h.animCount+h.objectCount!=n||h.animCount!=bw->count||
       h.animCount+h.objectCount!=w->count)return false;
    const uint8_t *b=stage->decoded_stage,*strings=b+stage->stage_extent-h.stringBytes;
    size_t at=sizeof h+tstgSheetTables(&h)+h.priorityCount*sizeof(TstgPriority);
    const size_t sets=at;at+=h.animSetCount*sizeof(uint32_t)+h.imageCount*sizeof(TstgImage)+h.pieceCount*sizeof(TanmPiece);
    const size_t sprites=at;at+=h.spriteCount*sizeof(TstgSprite);
    const size_t anims=at;at+=h.animCount*sizeof(TstgAnim);
    const size_t objects=at;at+=h.objectCount*sizeof(TstgObject);
    MarvelTstgTerrainSpan span;
    if(!marvel_tstg_locate_terrain(b,stage->stage_extent,&span)||span.offset!=at)return false;
    bool seen[SCENE_MAX_OBJECTS]={0};
    size_t sc=0,ac=0,oc=0;
    for(size_t i=0;i<n;++i) {
        const MarvelStage01StageAppend *r=appends+i;
        if(r->source_ordinal>=n||seen[r->source_ordinal])return false;
        const MarvelStage01TypedActor *a=w->catalog->objects+r->source_ordinal;
        if(memcmp(a->common.id.identity,r->guid.identity,sizeof r->guid.identity))return false;
        seen[r->source_ordinal]=true;
        if(r->role==MARVEL_STAGE_SPRITE) {
            if(!a->is_texture||r->index!=sc++||r->index>=h.spriteCount||
               r->byte_offset!=sprites+r->index*sizeof(TstgSprite))return false;
            TstgSprite t;memcpy(&t,b+r->byte_offset,sizeof t);
            if(t.x!=a->common.x||t.y!=a->common.y||t.z!=a->common.z||t.image>=h.imageCount)return false;
            continue;
        }
        const MarvelStage01ActorJoin *j=NULL;const LvlObject *row=NULL;
        for(size_t k=0;k<w->count;++k)if(w->joins[k].source_ordinal==r->source_ordinal){j=w->joins+k;row=w->rows+k;break;}
        if(!j||!row||memcmp(j->source_guid.identity,r->guid.identity,sizeof r->guid.identity))return false;
        if(r->role==MARVEL_STAGE_ANIM) {
            if(r->index!=ac++||r->index>=h.animCount||r->byte_offset!=anims+r->index*sizeof(TstgAnim)||
               row->kind!=LVL_OBJ_BASICANIM||row->data<0||(size_t)row->data>=bw->count)return false;
            TstgAnim t;memcpy(&t,b+r->byte_offset,sizeof t);
            const LvlBasicAnim *p=bw->records+row->data;const MarvelStage01BasicReceipt *receipt=bw->receipts+row->data;
            if(t.set>=h.animSetCount||receipt->source_ordinal!=r->source_ordinal)return false;
            uint32_t key;memcpy(&key,b+sets+t.set*sizeof key,sizeof key);
            const char *set=str(strings,h.stringBytes,key),*clip=str(strings,h.stringBytes,t.anim);
            if(!set||!clip||strcmp(set,p->animSet)||strcmp(clip,p->currentAnimation)||
               t.x!=a->common.x||t.y!=a->common.y||t.z!=a->common.z||t.initialFrame!=p->initialFrame||
               t.variant!=receipt->variant||t.palette!=(receipt->palette_row<0?0:receipt->palette_row)||
               memcmp(t.color,p->animationColor,4))return false;
        } else if(r->role==MARVEL_STAGE_LOOKUP) {
            if(r->index!=oc++||r->index>=h.objectCount||r->byte_offset!=objects+r->index*sizeof(TstgObject)||
               row->kind==LVL_OBJ_BASICANIM)return false;
            TstgObject t;memcpy(&t,b+r->byte_offset,sizeof t);
            const char *name=str(strings,h.stringBytes,t.name),*type=str(strings,h.stringBytes,t.type);
            if(!name||!type||strcmp(name,row->name)||strcmp(type,row->type)||
               t.x!=a->common.x||t.y!=a->common.y||t.z!=a->common.z)return false;
        } else return false;
    }
    return sc==h.spriteCount&&ac==h.animCount&&oc==h.objectCount;
}
