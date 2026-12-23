#include "marvel_original_audio_scalar_mix.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
#include <math.h>
#define HEAD 48u
#define BINDING 116u
#define ROUTE 56u
static uint16_t rd16(const uint8_t*p){return p[0]|((uint16_t)p[1]<<8);}
static uint32_t rd32(const uint8_t*p){return p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static float f32(const uint8_t*p){uint32_t v=rd32(p);float f;memcpy(&f,&v,4);return f;}
static bool binding(MarvelCookedBytes b,size_t at,unsigned index,size_t*next)
{
    if(at>b.size||b.size-at<BINDING)return false;
    const uint8_t*p=b.data+at;uint32_t n=rd32(p+112);
    if(p[0]!=index||p[1]||p[2]||p[3]||n<2||n>(b.size-at-BINDING)/8||
       f32(p+100)!=1.f||!isfinite(f32(p+104))||!isfinite(f32(p+108)))return false;
    float previous=0;
    for(uint32_t i=0;i<n;i++){
        float x=f32(p+BINDING+i*8),y=f32(p+BINDING+i*8+4);
        if(!isfinite(x)||!isfinite(y)||(i&&!(x>previous)))return false;previous=x;
    }
    if(f32(p+104)<f32(p+BINDING)||f32(p+104)>previous||f32(p+108)<f32(p+BINDING)||f32(p+108)>previous)return false;
    *next=at+BINDING+n*8;return true;
}
static bool mixed_db(const MarvelOriginalAudioScalarMix*m,unsigned index,float value,float*out)
{
    if(!isfinite(value)||value<0||value>1)return false;
    const uint8_t*p=m->manifest.data+m->binding_offset[index];uint32_t n=rd32(p+112);
    /* Source curve points verified linear: two endpoints, zero shape.
     * Original property mapping has actual ordered scalar breakpoints. */
    float x=f32(p+104)+(f32(p+108)-f32(p+104))*value;
    for(uint32_t i=1;i<n;i++){
        const uint8_t*a=p+BINDING+(i-1)*8,*b=a+8;
        float lo=f32(a),hi=f32(b);
        if(x>=lo&&x<=hi){float f=(x-lo)/(hi-lo);*out=f32(a+4)+(f32(b+4)-f32(a+4))*f;return isfinite(*out);}
    }return false;
}
bool marvel_original_audio_scalar_admit(MarvelOriginalAudioScalarMix*m,const MarvelOriginalAudioCatalog*c,
    MarvelCookedBytes b,bool(*verify)(void*,uint64_t,MarvelCookedBytes),void*ctx)
{
    if(!m||m->accepted||!c||!c->accepted||!b.data||b.size<HEAD||b.size>UINT32_MAX||
       !verify||!verify(ctx,c->generation,b))return false;
    uint8_t digest[32];marvel_product_sha256(c->manifest.data,c->manifest.size,digest);
    if(memcmp(b.data,"MVCA",4)||rd16(b.data+4)!=1||rd16(b.data+6)||rd32(b.data+8)!=4||
       rd32(b.data+12)!=c->plan_count||memcmp(b.data+16,digest,32))return false;
    MarvelOriginalAudioScalarMix t={.catalog=c,.manifest=b,.generation=c->generation};
    size_t at=HEAD;
    for(unsigned i=0;i<4;i++){t.binding_offset[i]=(uint32_t)at;if(!binding(b,at,i,&at))return false;}
    if(c->plan_count>(b.size-at)/ROUTE||at+c->plan_count*ROUTE!=b.size)return false;
    t.route_offset=(uint32_t)at;
    uint32_t covered=0;
    for(size_t i=0;i<c->plan_count;i++){
        const uint8_t*p=b.data+at+i*ROUTE;unsigned mask=rd32(p+48);
        if(mask!=3&&mask!=5&&mask!=9)return false;
        bool found=false;
        for(size_t j=0;j<c->event_count;j++){
            MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan plan;
            if(!marvel_original_audio_event_by_handle(c,(int32_t)j+1,&e))return false;
            if(memcmp(e.guid,p,16))continue;
            if(found||!e.plan||e.plan>32||!marvel_original_audio_read_plan(c,&e,&plan)||
               memcmp(plan.route_digest,p+16,32)||plan.static_db!=f32(p+52)||
               mask!=((e.kind&1)?3u:(e.kind&2)?9u:5u)||(covered&(1u<<(e.plan-1))))return false;
            covered|=1u<<(e.plan-1);found=true;
        }
        if(!found)return false;
    }
    t.accepted=true;*m=t;return true;
}
bool marvel_original_audio_scalar_project(const MarvelOriginalAudioScalarMix*m,const MarvelOriginalAudioEvent*e,
    const MarvelOriginalAudioPlan*p,const MarvelOriginalAudioVolumes*v,MarvelOriginalAudioScalarProjection*out)
{
    if(!m||!m->accepted||!m->catalog||!m->catalog->accepted||m->generation!=m->catalog->generation||!e||!p||!v||!out)return false;
    MarvelOriginalAudioPlan current;if(!marvel_original_audio_read_plan(m->catalog,e,&current)||
       current.variant_offset!=p->variant_offset||memcmp(current.route_digest,p->route_digest,32))return false;
    const uint8_t*row=NULL;
    for(size_t i=0;i<m->catalog->plan_count;i++){
        const uint8_t*r=m->manifest.data+m->route_offset+i*ROUTE;
        if(!memcmp(r,e->guid,16)){if(row)return false;row=r;}
    }
    if(!row||f32(row+52)!=current.static_db||memcmp(row+16,current.route_digest,32))return false;
    uint32_t mask=rd32(row+48);float values[]={v->master,v->music,v->sfx,v->vo},db=0;
    for(unsigned i=0;i<4;i++){
        float gain=0;
        if(!mixed_db(m,i,values[i],&gain))return false;
        if(mask&(1u<<i))db+=gain;
    }
    float scalar=v->game_active?powf(10.f,(db+current.static_db)/20.f):0.f;
    float vca=v->game_active?powf(10.f,db/20.f):0.f;
    if(!isfinite(scalar)||!isfinite(vca))return false;
    *out=(MarvelOriginalAudioScalarProjection){.static_db=current.static_db,.vca_db=db,.scalar_gain=scalar,.vca_gain=vca,
        .vca_mask=mask,.scalar_only=true};return true;
}
/* Exact scalar projection for independently source-qualified layer route.
 * Caller MUST authenticate source layer manifest mask and static dB; this
 * API does not itself authorize an event or claim original bus DSP. */
bool marvel_original_audio_scalar_route_gain(const MarvelOriginalAudioScalarMix*m,uint32_t mask,float static_db,
    const MarvelOriginalAudioVolumes*v,float*out)
{
    if(!m||!m->accepted||!m->catalog||!m->catalog->accepted||m->generation!=m->catalog->generation||
       (mask!=3&&mask!=5&&mask!=9)||!isfinite(static_db)||!v||!out)return false;
    float values[]={v->master,v->music,v->sfx,v->vo},db=0;
    for(unsigned i=0;i<4;i++){float x;if(!mixed_db(m,i,values[i],&x))return false;if(mask&(1u<<i))db+=x;}
    *out=v->game_active?powf(10.f,(db+static_db)/20.f):0.f;return isfinite(*out)&&*out>=0&&*out<=8;
}
