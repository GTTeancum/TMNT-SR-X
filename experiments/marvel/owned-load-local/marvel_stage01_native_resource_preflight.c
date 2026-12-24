#include "marvel_stage01_native_resource_preflight.h"
#include <string.h>

typedef struct { unsigned w,h,fmt; } Sheet;
typedef struct {
    const char *path;
    unsigned version, clips, frames, sheets, rows, messages, groups;
    Sheet expected[5];
} SourceReceipt;
/* Independently verified canonical original conversion receipts. These
 * are acceptance guards, not alternate lookup paths or fallback assets. */
static const SourceReceipt receipts[MARVEL_NATIVE_RESOURCE_SET_COUNT]={
 {"anim/Animations/Players/Nova/Nova.anm",4,49,420,3,9,42,1,{{1024,1024,7},{1024,1024,7},{1024,256,7}}},
 {"anim/Animations/Players/Spiderman/Spiderman.anm",4,47,312,1,10,65,1,{{1024,1024,7}}},
 {"anim/Animations/Shadow/Shadow.anm",3,5,5,1,0,0,1,{{256,32,10}}},
 {"anim/Animations/HUD/Special/Special.anm",3,2,2,1,0,0,1,{{32,32,10}}},
 {"anim/Animations/HUD/Players/Players.anm",3,40,88,1,0,0,1,{{1024,32,7}}},
 {"anim/Animations/FX/Swap/Swap.anm",3,2,20,2,0,0,1,{{1024,64,10},{256,256,10}}},
 {"anim/Animations/Players/Spiderman/WebPull/WebPull.anm",3,3,10,1,0,0,1,{{64,64,10}}},
#ifdef MARVEL_ROOM_RESOURCE_GATE_BUILD
 {"anim/Animations/BG/Stage01/Stage01.anm",3,6,125,1,0,0,1,{{1024,1024,7}}},
 {"anim/Animations/Enemies/Bug/Bug.anm",4,68,785,5,0,50,3,{{1024,1024,7},{1024,1024,7},{256,512,7},{1024,512,7},{1024,32,7}}},
 {"anim/Animations/Bosses/Beetle/Beetle.anm",4,30,268,2,0,19,1,{{1024,1024,7},{1024,1024,7}}},
 {"anim/Animations/Cutscene/Stage01Taxi/Stage01Taxi.anm",3,2,2,1,0,0,1,{{512,128,7}}},
 {"anim/Animations/Cutscene/Stage01BankWindows/Stage01BankWindows.anm",3,3,141,2,0,0,1,{{1024,512,7},{1024,128,7}}},
 {"anim/Animations/Enemies/BugFlying/BugFlyingRank01.anm",4,33,404,4,0,37,2,{{1024,1024,7},{1024,512,7},{256,32,7},{256,256,10}}},
 {"anim/Animations/Cutscene/Stage01Swarm/Stage01Swarm.anm",3,2,32,3,0,0,1,{{1024,1024,10},{1024,1024,10},{1024,128,10}}},
 {"anim/Animations/Spawn/Egg/Egg.anm",4,4,54,2,0,5,1,{{1024,64,10},{1024,128,10}}},
 {"anim/Animations/Cutscene/Stage01BankDoor/Stage01BankDoor.anm",3,2,100,1,0,0,1,{{128,128,10}}},
 {"anim/Animations/Cutscene/ParasiteSlug/ParasiteSlug.anm",3,14,128,1,0,0,1,{{1024,64,10}}},
 {"anim/Animations/Particles/Stage1Newspaper/Stage1Newspaper.anm",4,3,34,1,0,1,1,{{256,64,10}}},
 {"anim/Animations/BG/Stage01/NPCMan/NPCMan.anm",3,2,12,1,4,0,1,{{512,64,7}}},
 {"anim/Animations/BG/Stage01/NPCWoman/NPCWoman.anm",3,2,12,1,4,0,1,{{512,64,7}}},
 {"anim/Animations/BG/Stage01/NPCKid/NPCKid.anm",3,2,12,1,3,0,1,{{512,64,7}}},
 {"anim/Animations/BG/Stage01/NPCOldMan/NPCOldMan.anm",3,2,12,1,3,0,1,{{512,128,7}}},
 {"anim/Animations/BG/Stage01/NPCGranny/NPCGranny.anm",3,2,12,1,3,0,1,{{512,64,7}}},
 {"anim/Animations/Enemies/Bug/BugRank01.anm",4,68,785,5,0,50,3,{{1024,1024,7},{1024,1024,7},{1024,64,7},{256,512,7},{1024,512,7}}},
 {"anim/Animations/Enemies/BugRanged/BugRangedRank01.anm",4,47,510,4,0,53,3,{{1024,1024,7},{1024,128,7},{512,512,7},{512,512,7}}},
 {"anim/Animations/Enemies/BugShield/BugShieldRank01.anm",4,19,148,2,0,13,1,{{1024,1024,7},{1024,128,7}}},
 {"anim/Animations/Enemies/SwarmerBiter/SwarmerBiter.anm",4,8,65,1,0,5,1,{{1024,128,7}}},
 {"anim/Animations/Enemies/BugCarrier/BugCarrier.anm",4,7,36,1,0,3,1,{{1024,128,7}}},
#endif
};

static bool qualify(const AnimSet *set,const SourceReceipt *r,MarvelNativeResourceObservation *out)
{
    if (!set || !r || !out || !set->blob || set->hdr!=(const TanmHeader *)set->blob ||
        !set->anims || !set->frames || !set->frameImages || !set->pieces || !set->strings ||
        !set->sheetNames || !set->sheets || !set->palettes || !set->sheetGroups ||
        set->hdr->version!=r->version || set->hdr->animCount!=r->clips ||
        set->hdr->frameCount!=r->frames || set->hdr->sheetCount!=r->sheets ||
        set->hdr->paletteRows!=r->rows || set->hdr->msgCount!=r->messages ||
        set->hdr->variantCount!=1 || set->hdr->paletteGroups!=r->groups || set->paletteRow!=0)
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
            strncmp(source,"anim/Animations/",16)!=0 || (set->sheetGroups[i]!=TANM_DIRECT && set->sheetGroups[i]>=r->groups) ||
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

void marvel_stage01_native_resource_retire(MarvelStage01NativeResourcePreflightProof *p)
{
    if (!p) return;
    for (unsigned i=0;i<MARVEL_NATIVE_RESOURCE_SET_COUNT;++i) {
        if (p->sets[i].blob) animFree(p->sets+i);
        p->observed[i].live=false;
        p->actual_blob_extent[i]=0;
    }
    p->resident_sheets=0;
    p->texture_bytes=0;
    p->admitted=false;p->all_resident=false;
}

bool marvel_stage01_native_resource_preflight(MarvelStage01NativeResourcePreflightProof *p)
{
    if (!p || p->loaded_sets || p->admitted) return false;
    p->failed_set=UINT32_MAX;
    for (unsigned i=0;i<MARVEL_NATIVE_RESOURCE_SET_COUNT;++i) {
        const SourceReceipt *r=receipts+i;
        /* Real native eager set + sheet loader. No fake data-only success,
         * clamped palette, actor/Animator tick, message dispatch or renderer. */
        if (!animLoadWithExtent(p->sets+i,r->path,0,p->actual_blob_extent+i)) {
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
    p->admitted=true;p->all_resident=true;
    return true;
}

const AnimSet *marvel_stage01_native_resource_resolve(const MarvelStage01NativeResourcePreflightProof *p,
    const char *key,const void *blob,size_t extent)
{
    if(!p||!p->admitted||!key||!blob||!extent)return NULL;
    for(unsigned i=0;i<p->loaded_sets;++i)if(!strcmp(receipts[i].path,key)){
        if(!p->observed[i].live||!p->sets[i].blob||p->actual_blob_extent[i]!=extent||
            memcmp(p->sets[i].blob,blob,extent))return NULL;
        return p->sets+i;
    }
    return NULL;
}

bool marvel_stage01_native_resource_retain_exact_keys(MarvelStage01NativeResourcePreflightProof*p,const char*const*keys,size_t n)
{
    if(!p||!p->admitted||!p->all_resident||p->partial_retired||!keys||!n||n>=p->loaded_sets)return false;
    bool keep[MARVEL_NATIVE_RESOURCE_SET_COUNT]={0};
    for(size_t j=0;j<n;j++){
        if(!keys[j])return false;
        unsigned i=0;for(;i<p->loaded_sets;i++)if(!strcmp(receipts[i].path,keys[j]))break;
        if(i==p->loaded_sets||keep[i]||!p->observed[i].live||!p->sets[i].blob||!p->actual_blob_extent[i])return false;
        keep[i]=true;
    }
    unsigned sheets=0;uint32_t texture=0;
    for(unsigned i=0;i<p->loaded_sets;i++){
        if(keep[i]){sheets+=p->observed[i].sheets;texture+=p->observed[i].texture_bytes;continue;}
        if(!p->observed[i].live||!p->sets[i].blob)return false;
    }
    for(unsigned i=0;i<p->loaded_sets;i++)if(!keep[i]){
        animFree(p->sets+i);p->observed[i].live=false;p->actual_blob_extent[i]=0;++p->partial_retired;
    }
    p->resident_sheets=sheets;p->texture_bytes=texture;p->all_resident=false;
    return p->partial_retired==p->loaded_sets-n;
}
