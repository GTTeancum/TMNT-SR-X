#include "marvel_native_anim_backing.h"
#include "anim.h"
#include <string.h>

static bool contained(const void *base,size_t extent,const void *ptr,size_t count,size_t stride)
{
    uintptr_t b=(uintptr_t)base,p=(uintptr_t)ptr;
    if (!base || !extent || !ptr || p<b || extent-1u>UINTPTR_MAX-b ||
        count>SIZE_MAX/stride) return false;
    const size_t off=(size_t)(p-b),n=count*stride;
    return off<=extent && n<=extent-off;
}

bool marvel_native_anim_backing_live(const AnimSet *set,size_t bytes,
    const char *key,const MarvelNativeAnimBackingExpected *expected,uint32_t *texture_bytes)
{
    /* Only use a genuinely acquired live AnimSet/texture owner. The
     * exact immutable native asset extent comes from its actual load. */
    if (!set || !expected || !key || !expected->canonical_key || !texture_bytes ||
        strcmp(key,expected->canonical_key)!=0 || !bytes || bytes!=expected->blob_bytes ||
        !set->blob || set->hdr!=(const TanmHeader *)set->blob || bytes<sizeof *set->hdr ||
        set->hdr->magic!=TANM_MAGIC ||
        (set->hdr->version!=TANM_VERSION && set->hdr->version!=TANM_MARVEL_VERSION) ||
        !expected->sheets || !expected->sheet_count || expected->sheet_count!=set->hdr->sheetCount ||
        !set->sheets ||
        !contained(set->blob,bytes,set->sheetNames,expected->sheet_count,sizeof *set->sheetNames) ||
        !contained(set->blob,bytes,set->strings,set->hdr->stringBytes,1u))
        return false;
    const C3D_Tex *textures=set->sheets;
    uint32_t sum=0;
    for (size_t i=0;i<expected->sheet_count;++i) {
        const MarvelNativeAnimSheetExpected *r=expected->sheets+i;
        const C3D_Tex *t=textures+i;
        const uint32_t offset=set->sheetNames[i];
        if (!r->canonical_key || offset>=set->hdr->stringBytes ||
            !memchr(set->strings+offset,0,set->hdr->stringBytes-offset) ||
            strcmp(set->strings+offset,r->canonical_key)!=0 ||
            (set->sheetState && set->sheetState[i]!=1) ||
            !t->data || !r->width || !r->height || !r->decoded_bytes ||
            t->width!=r->width || t->height!=r->height ||
            (uint32_t)t->fmt!=r->format || t->size!=r->decoded_bytes ||
            r->decoded_bytes>UINT32_MAX-sum)
            return false;
        sum+=r->decoded_bytes;
    }
    *texture_bytes=sum;
    return true;
}
