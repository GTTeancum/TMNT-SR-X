#include "marvel_stage01_native_stage_preflight.h"
#include "marvel_stage01_tstg_matched_preflight.h"
#include <string.h>

static const char stage_key[]="stage/Level/Scene2d/Level01/Level01.stg";
static bool admit(void *opaque,const char *path,const uint8_t *bytes,size_t size)
{
    MarvelStage01NativeStagePreflight *p=opaque;
    MarvelTstgAdoptedTerrain receipt;
    if (!p || !p->source || p->preparse_accepted || strcmp(path,stage_key)!=0 ||
        !marvel_stage01_tstg_preflight_matched_terrain(&p->source->original,bytes,size,&receipt))
        return false;
    p->admitted_bytes=size;
    p->preparse_accepted=true;
    return true;
}
bool marvel_stage01_native_stage_preflight(MarvelStage01NativeStagePreflight *p,
    const MarvelStage01SourceAdmission *source)
{
    if (!p || p->source || p->loaded || !source || !source->admitted) return false;
    p->source=source;
    if (!stageLoadAdmittedWithExtent(&p->stage,stage_key,admit,p,&p->adopted_bytes))
        return false;
    dataDecodeFinish();
    const Stage *st=&p->stage;
    if (!p->preparse_accepted || !p->adopted_bytes || p->adopted_bytes!=p->admitted_bytes ||
        !st->blob || !st->hdr || !st->sheets || !st->animSetNames || !st->objects || !st->path)
        goto fail;
    p->anim_sets=st->hdr->animSetCount;p->anims=st->hdr->animCount;
    p->sprites=st->hdr->spriteCount;p->objects=st->hdr->objectCount;
    p->priorities=st->hdr->priorityCount;p->path_count=st->hdr->pathCount;
    for (unsigned i=0;i<st->hdr->sheetCount;++i) {
        const C3D_Tex *t=st->sheets+i;
        if (!t->data || !t->width || !t->height || !t->size ||
            t->size>UINT32_MAX-p->static_texture_bytes ||
            strncmp(stageString(st,st->sheetNames[i]),"stage/Level/Scene2d/Level01/",sizeof("stage/Level/Scene2d/Level01/")-1u)!=0)
            goto fail;
        ++p->static_sheets;p->static_texture_bytes+=t->size;
    }
    p->loaded=true;
    return true;
fail:
    stageFree(&p->stage);
    return false;
}
