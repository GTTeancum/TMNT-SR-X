#include "marvel_stage01_native_resource_preflight.h"
#include <string.h>

typedef struct { unsigned w,h,fmt; } Sheet;
typedef struct {
    const char *path;
    unsigned version, clips, frames, sheets, rows, messages;
    Sheet expected[3];
} SourceReceipt;
/* Independently verified canonical original conversion receipts. These
 * are acceptance guards, not alternate lookup paths or fallback assets. */
static const SourceReceipt receipts[MARVEL_NATIVE_RESOURCE_SET_COUNT]={
 {"anim/Animations/Players/Nova/Nova.anm",4,49,420,3,9,42,{{1024,1024,7},{1024,1024,7},{1024,256,7}}},
 {"anim/Animations/Players/Spiderman/Spiderman.anm",4,47,312,1,10,65,{{1024,1024,7}}},
 {"anim/Animations/Shadow/Shadow.anm",3,5,5,1,0,0,{{256,32,10}}},
 {"anim/Animations/HUD/Special/Special.anm",3,2,2,1,0,0,{{32,32,10}}},
 {"anim/Animations/HUD/Players/Players.anm",3,40,88,1,0,0,{{1024,32,7}}},
 {"anim/Animations/FX/Swap/Swap.anm",3,2,20,2,0,0,{{1024,64,10},{256,256,10}}},
 {"anim/Animations/Players/Spiderman/WebPull/WebPull.anm",3,3,10,1,0,0,{{64,64,10}}}
};

static bool qualify(const AnimSet *set,const SourceReceipt *r,MarvelNativeResourceObservation *out)
{
    if (!set || !r || !out || !set->blob || set->hdr!=(const TanmHeader *)set->blob ||
        !set->anims || !set->frames || !set->frameImages || !set->pieces || !set->strings ||
        !set->sheetNames || !set->sheets || !set->palettes || !set->sheetGroups ||
        set->hdr->version!=r->version || set->hdr->animCount!=r->clips ||
        set->hdr->frameCount!=r->frames || set->hdr->sheetCount!=r->sheets ||
        set->hdr->paletteRows!=r->rows || set->hdr->msgCount!=r->messages ||
        set->hdr->variantCount!=1 || set->hdr->paletteGroups!=1 || set->paletteRow!=0)
        return false;
    if (r->version==TANM_MARVEL_VERSION && (!set->marvelClipMeta || (r->messages&&!set->marvelMsgMeta)))
        return false;
    MarvelNativeResourceObservation v={.version=(uint16_t)r->version,
        .clips=(uint16_t)r->clips,.frames=(uint16_t)r->frames,.sheets=(uint16_t)r->sheets,
        .rows=(uint16_t)r->rows,.messages=r->messages};
    const C3D_Tex *sheets=set->sheets;
    for (unsigned i=0;i<r->sheets;++i) {
        const Sheet *e=r->expected+i;
        const C3D_Tex *tex=sheets+i;
        const char *source=animString(set,set->sheetNames[i]);
        size_t bytes=(size_t)e->w*e->h*(e->fmt==GPU_L8?1u:0u);
        if (e->fmt==GPU_L4) bytes=(size_t)e->w*e->h/2u;
        if (!tex->data || !bytes || tex->width!=e->w || tex->height!=e->h ||
            (unsigned)tex->fmt!=e->fmt || tex->size!=bytes || !source ||
            strncmp(source,"anim/Animations/",16)!=0 || set->sheetGroups[i]!=0 ||
            bytes>UINT32_MAX-v.texture_bytes) return false;
        v.texture_bytes+=(uint32_t)bytes;
    }
    /* Parse did bound the native tables. Independently check all live
     * clip/frame image piece references resolve into actual resident sheets. */
    for (unsigned i=0;i<r->clips;++i) {
        const TanmAnim *a=set->anims+i;
        if (a->firstFrame>r->frames || a->frameCount>r->frames-a->firstFrame ||
            !animString(set,a->name)[0]) return false;
    }
    for (uint32_t f=0;f<r->frames;++f) {
        const TanmFrameImage *image=set->frameImages+f;
        if (image->pieceFirst==TANM_NONE) {
            if (image->pieceCount) return false;
            continue;
        }
        if (image->pieceFirst>set->hdr->pieceCount ||
            image->pieceCount>set->hdr->pieceCount-image->pieceFirst) return false;
        for (unsigned j=0;j<image->pieceCount;++j) {
            const TanmPiece *p=set->pieces+image->pieceFirst+j;
            if (p->sheet>=r->sheets || !sheets[p->sheet].data ||
                (unsigned)p->x+p->w>sheets[p->sheet].width ||
                (unsigned)p->y+p->h>sheets[p->sheet].height) return false;
        }
    }
    v.live=true;
    *out=v;
    return true;
}

void marvel_stage01_native_resource_retire(MarvelStage01NativeResourceProof *p)
{
    if (!p) return;
    for (unsigned i=0;i<MARVEL_NATIVE_RESOURCE_SET_COUNT;++i) {
        if (p->sets[i].blob) animFree(p->sets+i);
        p->observed[i].live=false;
    }
    p->resident_sheets=0;
    p->texture_bytes=0;
    p->admitted=false;
}

bool marvel_stage01_native_resource_preflight(MarvelStage01NativeResourceProof *p)
{
    if (!p || p->loaded_sets || p->admitted) return false;
    p->failed_set=UINT32_MAX;
    for (unsigned i=0;i<MARVEL_NATIVE_RESOURCE_SET_COUNT;++i) {
        const SourceReceipt *r=receipts+i;
        /* Real native eager set + sheet loader. No fake data-only success,
         * clamped palette, actor/Animator tick, message dispatch or renderer. */
        if (!animLoad(p->sets+i,r->path,0)) {
            p->failed_set=i;
            marvel_stage01_native_resource_retire(p);
            return false;
        }
        dataDecodeFinish();
        if (!qualify(p->sets+i,r,p->observed+i)) {
            p->failed_set=i;
            marvel_stage01_native_resource_retire(p);
            return false;
        }
        ++p->loaded_sets;
        p->resident_sheets+=p->observed[i].sheets;
        p->texture_bytes+=p->observed[i].texture_bytes;
    }
    p->admitted=true;
    return true;
}
