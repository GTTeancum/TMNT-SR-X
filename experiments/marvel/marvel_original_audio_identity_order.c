#include "marvel_original_audio_identity_order.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
#define HEAD 212u
#define ROW 36u
static uint16_t rd16(const uint8_t*p){return p[0]|(uint16_t)p[1]<<8;}
static uint32_t rd32(const uint8_t*p){return p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool pref(MarvelCookedBytes a,const char*n){size_t l=strlen(n);return a.size>=l&&!memcmp(a.data,n,l);}
static bool read(MarvelCookedBytes b,size_t at,MarvelOriginalAudioIdentity*out,size_t*next)
{
    if(!out||at>b.size||b.size-at<ROW)return false;
    const uint8_t*p=b.data+at;size_t len=rd16(p+34);
    if(!len||len>b.size-at-ROW||p[32]>2||p[33]>3||(rd32(p+28)&0x1441u)!=0x1441u||rd32(p+24)>INT32_MAX||memchr(p+ROW,0,len))return false;
    bool guid=false;for(unsigned i=0;i<16;i++)guid|=p[i]!=0;if(!guid)return false;
    MarvelCookedBytes name={p+ROW,len};
    unsigned kind=(pref(name,"MUS")||pref(name,"Music"))|(pref(name,"VO")?2u:0u);
    if(p[33]!=kind)return false;
    *out=(MarvelOriginalAudioIdentity){.name=name,.source_event_index=rd32(p+16),.source_category_index=rd32(p+20),.opaque_handle=(int32_t)rd32(p+24),.raw_flags=rd32(p+28),.bank=p[32],.kind=p[33]};
    memcpy(out->guid,p,16);if(next)*next=at+ROW+len;return true;
}
bool marvel_original_audio_identity_order_admit(MarvelOriginalAudioIdentityOrder*o,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b,void*ctx,
    bool(*owns)(void*,const MarvelOriginalAudioCatalog*,MarvelCookedBytes))
{
    if(!o||o->accepted||!c||!c->accepted||c->event_count!=2780||!b.data||b.size<HEAD||b.size>UINT32_MAX||
       memcmp(b.data,"MAIO",4)||rd16(b.data+4)!=1||rd16(b.data+6)||rd32(b.data+8)!=MARVEL_ORIGINAL_PUBLIC_EVENTS||
       rd32(b.data+12)!=MARVEL_ORIGINAL_SFX_EVENTS||rd32(b.data+16)!=MARVEL_ORIGINAL_MUSIC_EVENTS||!owns||!owns(ctx,c,b))return false;
    uint8_t sha[32];marvel_product_sha256(c->manifest.data,c->manifest.size,sha);if(memcmp(sha,b.data+20,32))return false;
    memset(o,0,sizeof *o);o->catalog=c;o->manifest=b;bool seen[2780]={0};size_t at=HEAD,banks[3]={0},sfx=0,music=0,named=0,snapshot=0;
    MarvelOriginalAudioIdentity prev={0};
    for(size_t i=0;i<MARVEL_ORIGINAL_PUBLIC_EVENTS;i++){
        MarvelOriginalAudioIdentity r;size_t next;
        if(!read(b,at,&r,&next)||r.source_event_index!=i||(i&&(r.bank<prev.bank||(r.bank==prev.bank&&memcmp(r.guid,prev.guid,16)<=0))))goto fail;
        size_t index=r.kind&1?music:sfx;
        if(r.source_category_index!=index)goto fail;
        if(r.kind&1){if(music>=MARVEL_ORIGINAL_MUSIC_EVENTS)goto fail;o->music_rows[music++]=(uint32_t)i;}
        else{if(sfx>=MARVEL_ORIGINAL_SFX_EVENTS)goto fail;o->sfx_rows[sfx++]=(uint32_t)i;}
        if(r.opaque_handle){
            MarvelOriginalAudioEvent e;size_t h=(size_t)r.opaque_handle;
            if(h>c->event_count||seen[h-1]||!marvel_original_audio_event_by_handle(c,r.opaque_handle,&e)||
               e.bank!=r.bank||e.kind!=r.kind||memcmp(e.guid,r.guid,16)||!eq(e.name,r.name))goto fail;
            seen[h-1]=true;++named;
        }else{
            if(r.kind||!pref(r.name,"snapshot:/"))goto fail;
            ++snapshot;
        }
        ++banks[r.bank];o->offsets[i]=(uint32_t)at;at=next;prev=r;
    }
    if(at!=b.size||banks[0]!=8||banks[1]!=46||banks[2]!=2736||sfx!=MARVEL_ORIGINAL_SFX_EVENTS||music!=MARVEL_ORIGINAL_MUSIC_EVENTS||
       named!=c->event_count||snapshot!=10)goto fail;
    for(size_t i=0;i<c->event_count;i++)if(!seen[i])goto fail;
    o->event_count=MARVEL_ORIGINAL_PUBLIC_EVENTS;o->sfx_count=sfx;o->music_count=music;o->named_count=named;o->snapshot_count=snapshot;o->accepted=true;return true;
fail:memset(o,0,sizeof *o);return false;
}
bool marvel_original_audio_identity_event(const MarvelOriginalAudioIdentityOrder*o,size_t i,MarvelOriginalAudioIdentity*out)
{return o&&o->accepted&&o->catalog&&o->catalog->accepted&&i<o->event_count&&read(o->manifest,o->offsets[i],out,NULL)&&out->source_event_index==i;}
bool marvel_original_audio_identity_sfx(const MarvelOriginalAudioIdentityOrder*o,int32_t i,MarvelOriginalAudioIdentity*out)
{return o&&o->accepted&&i>=0&&(size_t)i<o->sfx_count&&marvel_original_audio_identity_event(o,o->sfx_rows[i],out)&&!(out->kind&1)&&out->source_category_index==(uint32_t)i;}
bool marvel_original_audio_identity_music(const MarvelOriginalAudioIdentityOrder*o,int32_t i,MarvelOriginalAudioIdentity*out)
{return o&&o->accepted&&i>=0&&(size_t)i<o->music_count&&marvel_original_audio_identity_event(o,o->music_rows[i],out)&&(out->kind&1)&&out->source_category_index==(uint32_t)i;}
bool marvel_original_audio_identity_find_sfx(const MarvelOriginalAudioIdentityOrder*o,MarvelCookedBytes n,int32_t*out)
{
    if(!o||!o->accepted||!n.data||!out)return false;*out=-1;
    /* Actual original GetSFXIDByName returns first source list match,
     * including duplicated snapshots. Native opaque handle not index. */
    for(size_t i=0;i<o->sfx_count;i++){MarvelOriginalAudioIdentity r;if(!marvel_original_audio_identity_sfx(o,(int32_t)i,&r))return false;
        if(eq(r.name,n)){*out=(int32_t)i;return true;}}
    return true;
}
bool marvel_original_audio_identity_scalar_looped(const MarvelOriginalAudioIdentityOrder*o,int32_t i,bool*out)
{
    MarvelOriginalAudioIdentity r;MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;
    if(!out||!marvel_original_audio_identity_sfx(o,i,&r)||!r.opaque_handle||
       !marvel_original_audio_event_by_handle(o->catalog,r.opaque_handle,&e)||!marvel_original_audio_read_plan(o->catalog,&e,&p))return false;
    *out=p.loop_kind!=0;return true;
}
bool marvel_original_audio_identity_description(const MarvelOriginalAudioIdentityOrder*o,size_t i,MarvelOriginalAudioDescriptionProperties*out)
{
    MarvelOriginalAudioIdentity r;
    if(!out||!marvel_original_audio_identity_event(o,i,&r)||(r.raw_flags&0x1440u)!=0x1440u)return false;
    /* Original native cache init at 0x1800d6635..d66d5:
     * bit6->valid 3D cache bit3, bit5->value cache bit2;
     * bit10->valid Stream cache bit5, bit9->value cache bit4;
     * bit12->valid Oneshot cache bit7, bit11->value bit6.
     * Public query returns cached result before graph fallback. */
    *out=(MarvelOriginalAudioDescriptionProperties){.oneshot=(r.raw_flags&0x800u)!=0,
        .is3d=(r.raw_flags&0x20u)!=0,.stream=(r.raw_flags&0x200u)!=0};return true;
}
bool marvel_original_audio_identity_source_looped(const MarvelOriginalAudioIdentityOrder*o,int32_t i,bool*out)
{
    MarvelOriginalAudioIdentity r;MarvelOriginalAudioDescriptionProperties props;
    if(!out||!marvel_original_audio_identity_sfx(o,i,&r)||!marvel_original_audio_identity_description(o,r.source_event_index,&props))return false;
    *out=!props.oneshot;return true;
}
