#include "marvel_original_audio_event_catalog.h"
#include "marvel_stage01_product_level_format.h"
#include <math.h>
#include <string.h>
#include <stdio.h>
#define HEAD 48u
#define EVENT 32u
#define PLAN 80u
#define VARIANT 104u
static uint16_t rd16(const uint8_t*p){return p[0]|((uint16_t)p[1]<<8);}
static uint32_t rd32(const uint8_t*p){return p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static float f32(const uint8_t*p){uint32_t v=rd32(p);float f;memcpy(&f,&v,4);return f;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static int compare(MarvelCookedBytes a,MarvelCookedBytes b)
{size_t n=a.size<b.size?a.size:b.size;int d=memcmp(a.data,b.data,n);return d?d:a.size>b.size?1:a.size<b.size?-1:0;}
static bool prefix(MarvelCookedBytes a,const char*s)
{size_t n=strlen(s);return a.size>=n&&!memcmp(a.data,s,n);}
static bool guid(const uint8_t*p){for(unsigned i=0;i<16;i++)if(p[i])return true;return false;}
static bool event_at(MarvelCookedBytes b,size_t at,int32_t handle,MarvelOriginalAudioEvent*out,size_t*next)
{
    if(!out||at>b.size||b.size-at<EVENT)return false;
    const uint8_t*p=b.data+at;size_t n=rd16(p+18);
    if(!n||n>b.size-at-EVENT||memchr(p+EVENT,0,n)||!guid(p)||p[16]>3||p[17]>2||rd16(p+30))return false;
    MarvelCookedBytes name={p+EVENT,n};
    unsigned type=(prefix(name,"Music")||prefix(name,"MUS"))|(prefix(name,"VO")?2u:0u);
    if(type!=p[16]||!isfinite(f32(p+20))||f32(p+20)<0||!isfinite(f32(p+24))||f32(p+24)<0)return false;
    *out=(MarvelOriginalAudioEvent){.name=name,.kind=p[16],.bank=p[17],.chance=f32(p+20),
        .cooldown=f32(p+24),.plan=rd16(p+28),.handle=handle};
    memcpy(out->guid,p,16);if(next)*next=at+EVENT+n;return true;
}
static bool plan_at(MarvelCookedBytes b,size_t at,MarvelOriginalAudioPlan*out,size_t*next)
{
    if(!out||at>b.size||b.size-at<PLAN)return false;
    const uint8_t*p=b.data+at;unsigned count=p[20],selection=p[21],loop=p[22],aut=p[23];
    if(!guid(p)||!count||count>MARVEL_ORIGINAL_AUDIO_MAX_VARIANTS||count>(b.size-at-PLAN)/VARIANT||
       (selection==0?count!=1:selection!=2||count<2)||loop>2||aut>7||
       !isfinite(f32(p+32))||!isfinite(f32(p+36))||!isfinite(f32(p+40))||!isfinite(f32(p+44))||
       ((aut&2)?(f32(p+36)<0||f32(p+36)>100||f32(p+40)<=0||f32(p+40)>100):(f32(p+36)!=0||f32(p+40)!=0))||
       ((aut&4)?(f32(p+44)<=0||f32(p+44)>100):f32(p+44)!=0)||
       (loop==2?(count!=1||rd32(p+28)>=rd32(p+24)):rd32(p+28)!=0))return false;
    *out=(MarvelOriginalAudioPlan){.source_flags=rd32(p+16),.variants=count,.selection=selection,.loop_kind=loop,
        .automation=aut,.timeline_end=rd32(p+24),.loop_first=rd32(p+28),.static_db=f32(p+32),
        .seek_base=f32(p+36),.seek_amount=f32(p+40),.pitch_amount=f32(p+44),.variant_offset=at+PLAN};
    memcpy(out->event_guid,p,16);memcpy(out->route_digest,p+48,32);
    if(next)*next=at+PLAN+count*VARIANT;return true;
}
static bool variant_at(const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,
    unsigned i,MarvelOriginalAudioVariant*out)
{
    if(!c||!e||!p||!out||i>=p->variants||memcmp(e->guid,p->event_guid,16)||e->bank>2||
       p->variant_offset>c->manifest.size||(i+1)*VARIANT>c->manifest.size-p->variant_offset)return false;
    const uint8_t*v=c->manifest.data+p->variant_offset+i*VARIANT;
    uint32_t sub=rd32(v+32),extent=rd32(v+36),frames=rd32(v+40),rate=rd32(v+44),channels=rd32(v+48),
        first=rd32(v+52),end=rd32(v+56);
    if(!guid(v)||!guid(v+16)||sub>99999||rate!=48000||(channels!=1&&channels!=2)||
       frames>(UINT32_MAX-44)/(2*channels)||extent!=44+frames*2*channels||first>=end||end>frames||
       (p->timeline_end&&end-first!=p->timeline_end&&
        !(p->loop_kind==2&&first==0&&end==frames&&end!=UINT32_MAX&&p->timeline_end==end+1))||
       (!p->timeline_end&&end!=frames)||
       (p->loop_kind==2&&p->loop_first>=end)||!isfinite(f32(v+60))||f32(v+60)<=0||f32(v+60)>100||
       !isfinite(f32(v+64))||!isfinite(f32(v+68)))return false;
    *out=(MarvelOriginalAudioVariant){.subsound=sub,.first=first,.end=end,.weight=f32(v+60),.pitch=f32(v+64),.volume_db=f32(v+68)};
    memcpy(out->waveform_guid,v,16);memcpy(out->instrument_guid,v+16,16);
    const char*bank=e->bank==0?"Master":e->bank==1?"MUS":"SFX";
    int n=snprintf(out->key,sizeof out->key,"audio/Original/FSB/%s/%05u.wav",bank,sub);
    if(n<=0||(size_t)n>=sizeof out->key)return false;
    out->pcm=(MarvelOriginalPcmProof){.key=out->key,.frames=frames,.sample_rate=rate,.channels=channels,
        .source_generation=c->generation,.extent=extent};memcpy(out->pcm.sha256,v+72,32);return true;
}
bool marvel_original_audio_event_by_handle(const MarvelOriginalAudioCatalog*c,int32_t h,MarvelOriginalAudioEvent*out)
{return c&&c->accepted&&h>0&&(size_t)h<=c->event_count&&event_at(c->manifest,c->event_offsets[h-1],h,out,NULL);}
bool marvel_original_audio_find_event(const MarvelOriginalAudioCatalog*c,MarvelCookedBytes name,bool music,int32_t*out)
{
    if(!c||!c->accepted||!name.data||!out)return false;*out=-1;size_t lo=0,hi=c->event_count;
    while(lo<hi){size_t i=lo+(hi-lo)/2;MarvelOriginalAudioEvent e;
        if(!event_at(c->manifest,c->event_offsets[i],(int32_t)i+1,&e,NULL))return false;
        int d=compare(name,e.name);if(!d){if(!!(e.kind&1)==music)*out=e.handle;return true;}
        if(d<0)hi=i;else lo=i+1;}return true;
}
bool marvel_original_audio_read_plan(const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioEvent*e,MarvelOriginalAudioPlan*out)
{
    MarvelOriginalAudioEvent a;
    return e&&marvel_original_audio_event_by_handle(c,e->handle,&a)&&eq(a.name,e->name)&&!memcmp(a.guid,e->guid,16)&&
       a.plan==e->plan&&a.plan&&a.plan<=c->plan_count&&plan_at(c->manifest,c->plan_offsets[a.plan-1],out,NULL)&&
       !memcmp(out->event_guid,a.guid,16);
}
bool marvel_original_audio_read_variant(const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioEvent*e,
    const MarvelOriginalAudioPlan*p,unsigned i,MarvelOriginalAudioVariant*out)
{
    MarvelOriginalAudioPlan a;return c&&e&&p&&marvel_original_audio_read_plan(c,e,&a)&&a.variant_offset==p->variant_offset&&
        variant_at(c,e,&a,i,out);
}
typedef struct{MarvelCookedBytes raw;size_t at;} Settings;
static bool take(Settings*r,size_t n,const uint8_t**out)
{if(r->at>r->raw.size||n>r->raw.size-r->at)return false;*out=r->raw.data+r->at;r->at+=n;return true;}
static bool text(Settings*r,MarvelCookedBytes*out)
{
    uint32_t n=0;for(unsigned i=0;i<5;i++){const uint8_t*p;if(!take(r,1,&p)||(i==4&&(*p&0xf0)))return false;
        n|=(uint32_t)(*p&127)<<(7*i);if(!(*p&128)){if(!take(r,n,&out->data)||memchr(out->data,0,n))return false;out->size=n;return true;}}
    return false;
}
static bool check_settings(const MarvelOriginalAudioCatalog*c)
{
    Settings r={c->source_sound_settings,0};MarvelCookedBytes tag;const uint8_t*p;
    if(!text(&r,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.SoundSettingsReadWriter")||
       !take(&r,4,&p)||rd32(p)!=0||!take(&r,4,&p))return false;
    uint32_t count=rd32(p),plan_seen=0;
    for(uint32_t k=0;k<count;k++){
        if(!take(&r,12,&p))return false;float chance=f32(p),cooldown=f32(p+4);
        if(!isfinite(chance)||chance<0||!isfinite(cooldown)||cooldown<0||rd32(p+8)!=0)return false;
        MarvelCookedBytes name;if(!text(&r,&name)||!name.size)return false;
        int32_t h;if(!marvel_original_audio_find_event(c,name,false,&h))return false;
        if(h>0){MarvelOriginalAudioEvent e;if(!marvel_original_audio_event_by_handle(c,h,&e)||
            e.chance!=chance||e.cooldown!=cooldown)return false;
            if(e.plan){uint32_t bit=1u<<(e.plan-1);if(plan_seen&bit)return false;plan_seen|=bit;}}
    }
    if(r.at!=r.raw.size)return false;
    for(size_t i=0;i<c->event_count;i++){MarvelOriginalAudioEvent e;
        if(!marvel_original_audio_event_by_handle(c,(int32_t)i+1,&e))return false;
        if(e.plan&&!(plan_seen&(1u<<(e.plan-1)))&&(e.chance!=1||e.cooldown!=0))return false;
    }return true;
}
bool marvel_original_audio_catalog_admit(MarvelOriginalAudioCatalog*c,MarvelCookedBytes bytes,MarvelCookedBytes settings,
    uint64_t generation,uint32_t*offsets,size_t capacity,
    bool(*verify)(void*,uint64_t,MarvelCookedBytes,MarvelCookedBytes),void*ctx)
{
    if(!c||c->accepted||!bytes.data||bytes.size<HEAD||bytes.size>UINT32_MAX||!settings.data||!settings.size||
       !generation||!offsets||!verify||!verify(ctx,generation,bytes,settings))return false;
    const uint8_t*b=bytes.data;uint32_t count=rd32(b+8),plans=rd32(b+12);uint8_t digest[32];
    marvel_product_sha256(settings.data,settings.size,digest);
    if(memcmp(b,"MAU1",4)||rd16(b+4)!=1||rd16(b+6)||!count||count>capacity||count>65535||
       !plans||plans>MARVEL_ORIGINAL_AUDIO_MAX_PLANS||memcmp(digest,b+16,32))return false;
    MarvelOriginalAudioCatalog next={.manifest=bytes,.source_sound_settings=settings,.generation=generation,
        .event_offsets=offsets,.event_capacity=capacity,.event_count=count,.plan_count=plans,.accepted=true};
    size_t at=HEAD;MarvelOriginalAudioEvent prev={0},owners[MARVEL_ORIGINAL_AUDIO_MAX_PLANS]={0};
    for(uint32_t i=0;i<count;i++){
        MarvelOriginalAudioEvent e;offsets[i]=(uint32_t)at;
        if(!event_at(bytes,at,(int32_t)i+1,&e,&at)||e.plan>plans||(i&&compare(prev.name,e.name)>=0))return false;
        if(e.plan){if(owners[e.plan-1].handle)return false;owners[e.plan-1]=e;}prev=e;
    }
    for(uint32_t i=0;i<plans;i++){
        MarvelOriginalAudioPlan p;next.plan_offsets[i]=(uint32_t)at;
        if(!owners[i].handle||!plan_at(bytes,at,&p,&at)||memcmp(p.event_guid,owners[i].guid,16)||
           (!!(owners[i].kind&1)!=(p.loop_kind==2)))return false;
        float weight=0;for(unsigned j=0;j<p.variants;j++){
            MarvelOriginalAudioVariant v;if(!variant_at(&next,owners+i,&p,j,&v))return false;weight+=v.weight;
            if(p.selection==2&&v.weight!=100.f/p.variants)return false;
        }if(fabsf(weight-100)>0.001f)return false;
    }
    if(at!=bytes.size||!check_settings(&next))return false;*c=next;return true;
}
