#include "marvel_original_audio_description_source.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
#include <math.h>
#define HEAD 52u
#define EVENT 16u
#define PARAM 64u
static uint16_t rd16(const uint8_t*p){return p[0]|(uint16_t)p[1]<<8;}
static uint32_t rd32(const uint8_t*p){return p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static uint32_t rot(uint32_t n,unsigned k){return(n<<k)|(n>>(32-k));}
static void hash_pair(const uint8_t*d,size_t n,uint32_t*pc,uint32_t*pb)
{
    uint32_t a=0xdeadbeefu+(uint32_t)n+*pc,b=a,c=a+*pb;
    for(size_t j=0;j<n;j++)if(j<4)a+=(uint32_t)d[j]<<(8*j);else b+=(uint32_t)d[j]<<(8*(j-4));
    c=(c^b)-rot(b,14);a=(a^c)-rot(c,11);b=(b^a)-rot(a,25);c=(c^b)-rot(b,16);a=(a^c)-rot(c,4);b=(b^a)-rot(a,14);c=(c^b)-rot(b,24);
    *pc=c;*pb=b;
}
static void source_parameter_id(const uint8_t*g,uint32_t*id)
{
    id[0]=id[1]=0;hash_pair(g,4,id,id+1);hash_pair(g+4,2,id,id+1);hash_pair(g+6,2,id,id+1);hash_pair(g+8,8,id,id+1);
}
static bool param(MarvelCookedBytes b,size_t at,MarvelOriginalAudioSourceParameter*out,size_t*next)
{
    if(!out||at>b.size||b.size-at<PARAM)return false;
    const uint8_t*p=b.data+at;size_t n=rd16(p+38);uint32_t flags=rd32(p+24),type=rd32(p+28),ef=rd32(p+32),id[2];
    if(!n||n>b.size-at-PARAM||!p[36]||p[36]>7||p[37]||flags&~0x39u||type||memchr(p+PARAM,0,n))return false;
    uint32_t expected=(!!(flags&0x11))|(!!type)*2u|(!!(flags&1))*4u|(!!(flags&8))*8u|(!!(flags&32))*16u;
    source_parameter_id(p,id);if(ef!=expected||rd32(p+16)!=id[0]||rd32(p+20)!=id[1])return false;
    MarvelOriginalAudioSourceParameter r={.name={p+PARAM,n},.id={id[0],id[1]},.source_flags=flags,.type=type,.description_flags=ef,.bank_mask=p[36]};
    memcpy(r.guid,p,16);
    for(unsigned j=0;j<6;j++){uint32_t v=rd32(p+40+j*4);memcpy(r.source_values+j,&v,4);if(!isfinite(r.source_values[j]))return false;}
    r.minimum=r.source_values[0];r.maximum=r.source_values[1];r.default_value=r.source_values[2];
    if(!(r.minimum<=r.default_value&&r.default_value<=r.maximum))return false;
    *out=r;if(next)*next=at+PARAM+n;return true;
}
bool marvel_original_audio_description_source_admit(MarvelOriginalAudioDescriptionSource*o,const MarvelOriginalAudioIdentityOrder*i,MarvelCookedBytes b,void*ctx,
    bool(*owns)(void*,const MarvelOriginalAudioIdentityOrder*,MarvelCookedBytes))
{
    if(!o||o->accepted||!i||!i->accepted||i->event_count!=MARVEL_ORIGINAL_PUBLIC_EVENTS||!b.data||
       b.size<HEAD+MARVEL_ORIGINAL_PUBLIC_EVENTS*EVENT||b.size>UINT32_MAX||memcmp(b.data,"MADP",4)||rd16(b.data+4)!=1||rd16(b.data+6)||
       rd32(b.data+8)!=MARVEL_ORIGINAL_PUBLIC_EVENTS||rd32(b.data+12)!=MARVEL_ORIGINAL_AUDIO_PARAMETERS||
       rd32(b.data+16)!=MARVEL_ORIGINAL_AUDIO_PARAMETER_OCCURRENCES||!owns||!owns(ctx,i,b))return false;
    uint8_t hash[32];marvel_product_sha256(i->manifest.data,i->manifest.size,hash);if(memcmp(hash,b.data+20,32))return false;
    memset(o,0,sizeof*o);o->identities=i;o->manifest=b;
    size_t at=HEAD+MARVEL_ORIGINAL_PUBLIC_EVENTS*EVENT;MarvelOriginalAudioSourceParameter prev={0};
    for(size_t j=0;j<MARVEL_ORIGINAL_AUDIO_PARAMETERS;j++){
        size_t next;MarvelOriginalAudioSourceParameter p;
        if(!param(b,at,&p,&next)||(j&&memcmp(prev.guid,p.guid,16)>=0))goto fail;
        for(size_t k=0;k<j;k++){
            MarvelOriginalAudioSourceParameter prior;
            if(!param(b,o->parameter_offsets[k],&prior,NULL)||eq(prior.name,p.name)||
               (prior.id[0]==p.id[0]&&prior.id[1]==p.id[1]))goto fail;
        }
        if((p.bank_mask&1)&&(p.source_flags&1))o->global_parameters++;
        o->parameter_offsets[j]=(uint32_t)at;at=next;prev=p;
    }
    if(at!=b.size||o->global_parameters!=8)goto fail;
    size_t used=0,occ=0;bool got[MARVEL_ORIGINAL_AUDIO_PARAMETERS]={0};
    for(size_t j=0;j<MARVEL_ORIGINAL_PUBLIC_EVENTS;j++){
        const uint8_t*p=b.data+HEAD+j*EVENT;uint32_t ticks=rd32(p+4),ms=rd32(p+8),slot=rd32(p+12);MarvelOriginalAudioIdentity e;
        if(rd32(p)!=j||ms!=ticks/48u||!marvel_original_audio_identity_event(i,j,&e))goto fail;
        if(slot!=UINT32_MAX){
            MarvelOriginalAudioSourceParameter q;
            if(slot>=MARVEL_ORIGINAL_AUDIO_PARAMETERS||!param(b,o->parameter_offsets[slot],&q,NULL)||!(q.bank_mask&(1u<<e.bank)))goto fail;
            occ++;if(!got[slot]){got[slot]=true;used++;}
        }
    }
    if(occ!=MARVEL_ORIGINAL_AUDIO_PARAMETER_OCCURRENCES||used!=6)goto fail;
    o->event_count=MARVEL_ORIGINAL_PUBLIC_EVENTS;o->parameter_count=MARVEL_ORIGINAL_AUDIO_PARAMETERS;o->parameter_occurrences=occ;o->accepted=true;return true;
fail:memset(o,0,sizeof*o);return false;
}
bool marvel_original_audio_description_source_event(const MarvelOriginalAudioDescriptionSource*o,size_t j,MarvelOriginalAudioSourceDescription*out)
{
    if(!o||!o->accepted||!o->identities||!o->identities->accepted||j>=o->event_count||!out)return false;
    const uint8_t*p=o->manifest.data+HEAD+j*EVENT;uint32_t slot=rd32(p+12);
    MarvelOriginalAudioSourceDescription d={.timeline_ticks=rd32(p+4),.length_ms=rd32(p+8),.parameter_slot=slot==UINT32_MAX?-1:(int32_t)slot};
    if(rd32(p)!=j||d.length_ms!=d.timeline_ticks/48u||(slot!=UINT32_MAX&&slot>=o->parameter_count)||
       !marvel_original_audio_identity_event(o->identities,j,&d.identity)||!marvel_original_audio_identity_description(o->identities,j,&d.properties))return false;
    *out=d;return true;
}
bool marvel_original_audio_description_source_sfx(const MarvelOriginalAudioDescriptionSource*o,int32_t j,MarvelOriginalAudioSourceDescription*out)
{
    MarvelOriginalAudioIdentity r;
    return o&&marvel_original_audio_identity_sfx(o->identities,j,&r)&&marvel_original_audio_description_source_event(o,r.source_event_index,out);
}
bool marvel_original_audio_description_source_music(const MarvelOriginalAudioDescriptionSource*o,int32_t j,MarvelOriginalAudioSourceDescription*out)
{
    MarvelOriginalAudioIdentity r;
    return o&&marvel_original_audio_identity_music(o->identities,j,&r)&&marvel_original_audio_description_source_event(o,r.source_event_index,out);
}
bool marvel_original_audio_description_source_parameter(const MarvelOriginalAudioDescriptionSource*o,size_t j,MarvelOriginalAudioSourceParameter*out)
{return o&&o->accepted&&j<o->parameter_count&&param(o->manifest,o->parameter_offsets[j],out,NULL);}
bool marvel_original_audio_description_source_event_parameter(const MarvelOriginalAudioDescriptionSource*o,const MarvelOriginalAudioSourceDescription*d,size_t j,MarvelOriginalAudioSourceParameter*out)
{
    MarvelOriginalAudioSourceDescription actual;
    return o&&d&&j==0&&marvel_original_audio_description_source_event(o,d->identity.source_event_index,&actual)&&
        actual.parameter_slot==d->parameter_slot&&d->parameter_slot>=0&&
        !memcmp(actual.identity.guid,d->identity.guid,16)&&marvel_original_audio_description_source_parameter(o,(size_t)d->parameter_slot,out);
}
bool marvel_original_audio_description_source_global(const MarvelOriginalAudioDescriptionSource*o,MarvelCookedBytes n,MarvelOriginalAudioSourceParameter*out)
{
    if(!o||!o->accepted||!n.data||!n.size||!out)return false;
    for(size_t i=0;i<o->parameter_count;i++){
        MarvelOriginalAudioSourceParameter p;if(!marvel_original_audio_description_source_parameter(o,i,&p))return false;
        if((p.bank_mask&1)&&(p.source_flags&1)&&eq(p.name,n)){*out=p;return true;}
    }return false;
}
