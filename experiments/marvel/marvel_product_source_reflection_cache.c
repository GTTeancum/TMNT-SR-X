#include "marvel_product_source_reflection_cache.h"
#include "marvel_source_sha256.h"
#include <string.h>
static const uint8_t original_engine[32]={0xab,0x7f,0x5e,0x3a,0x2b,0x25,0x26,0xa9,0x50,0x8e,0x9c,0x5f,0x31,0xe0,0xc0,0xc4,0x88,0xe3,0xfa,0x9d,0x1e,0xa4,0x2f,0x91,0xf5,0x22,0x9a,0x39,0x1d,0x9b,0x18,0x05};
static const uint8_t original_game[32]={0x40,0x42,0xe1,0x38,0xd6,0xf0,0x3a,0x9f,0x3a,0xb2,0x70,0x78,0xd6,0x30,0xe7,0x13,0x6e,0x79,0xa8,0x1f,0x09,0x6f,0x05,0x5a,0xa4,0x9d,0x9c,0x0d,0xf3,0x0b,0x1f,0x58};
static uint16_t read_le16(const uint8_t*p){return (uint16_t)(p[0]|((uint16_t)p[1]<<8));}
static uint32_t read_le32(const uint8_t*p){return (uint32_t)p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static bool fail(MarvelProductSourceReflectionCache*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProductSourceReflectionCache*r){return r&&r->prepared&&!r->failed&&r->generation&&
    r->source_dictionary_id&&r->count==168&&r->visited<=r->count&&!r->dictionary_count&&r->owns_source_manifest&&
    r->owns_source_manifest(r->ctx,r->manifest,r->generation);}
bool marvel_product_source_reflection_prepare(MarvelProductSourceReflectionCache*r,MarvelCookedBytes b,
 const uint8_t sha[32],uint64_t gen,uint64_t dict,void*ctx,bool(*owns)(void*,MarvelCookedBytes,uint64_t))
{
 if(!r||r->prepared||r->failed||!b.data||b.size<84||!sha||!gen||!dict||!owns||!owns(ctx,b,gen))return false;
 uint8_t h[32];marvel_source_sha256(b.data,b.size,h);
 if(memcmp(h,sha,32)||memcmp(b.data,"MPRF",4)||read_le16(b.data+4)!=1||read_le16(b.data+6)!=84||
    read_le32(b.data+8)!=168||read_le32(b.data+12)!=52||read_le32(b.data+16)!=116||
    memcmp(b.data+20,original_engine,32)||memcmp(b.data+52,original_game,32))return fail(r);
 size_t at=84;uint32_t last=0;
 for(size_t i=0;i<168;++i){
    if(b.size-at<8)return fail(r);
    unsigned a=b.data[at],reserved=b.data[at+1],n=read_le16(b.data+at+2);uint32_t id=read_le32(b.data+at+4);at+=8;
    if(i==52)last=0;
    if(a!=(i>=52?1u:0u)||reserved||!n||n>1023||n>b.size-at||id<=last||
        id>(a?664u:3369u)||memchr(b.data+at,0,n))return fail(r);
    r->rows[i]=(MarvelSourceReflectionRow){.type_name={b.data+at,n},.source_type_def=id,.assembly=(uint8_t)a};
    at+=n;last=id;
 }
 if(at!=b.size)return fail(r);
 r->manifest=b;r->count=168;r->generation=gen;r->source_dictionary_id=dict;r->ctx=ctx;r->owns_source_manifest=owns;
 memcpy(r->manifest_sha,h,32);r->prepared=true;return true;
}
static uint64_t row_receipt(const MarvelSourceReflectionRow*r){return ((uint64_t)r->assembly<<32)|r->source_type_def;}
bool marvel_product_source_reflection_visit(MarvelProductSourceReflectionCache*r,size_t i,uint64_t*out)
{
 if(!live(r)||r->complete||!out||i!=r->visited||i>=r->count)return fail(r);
 /* ParisObject.InitReflectionCache original release get_RawDataMode
  * literally false, first branch returns before any property/cache write. */
 *out=row_receipt(r->rows+i);++r->visited;return true;
}
bool marvel_product_source_reflection_finish(MarvelProductSourceReflectionCache*r,uint64_t*out)
{
 if(!live(r)||r->complete||!out||r->visited!=r->count)return fail(r);
 r->complete=true;*out=r->source_dictionary_id;return true;
}
bool marvel_product_source_reflection_owns(const MarvelProductSourceReflectionCache*r,size_t i,bool done,uint64_t receipt)
{
 if(!live(r)||!receipt)return false;
 return done?r->complete&&r->visited==r->count&&i==r->count&&receipt==r->source_dictionary_id:
    i<r->visited&&i<r->count&&receipt==row_receipt(r->rows+i);
}
