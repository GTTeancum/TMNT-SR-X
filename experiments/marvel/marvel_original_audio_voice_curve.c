#include "marvel_original_audio_voice_curve.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
#include <math.h>
#define HEAD 44u
#define ROW 136u
static uint32_t rd32(const uint8_t*p){return p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;}
static float f32(const uint8_t*p){uint32_t q=rd32(p);float f;memcpy(&f,&q,4);return f;}
static bool nz(const uint8_t*p){for(unsigned i=0;i<16;i++)if(p[i])return true;return false;}
static bool current(const MarvelOriginalAudioCatalog*c,const MarvelOriginalAudioEvent*e,MarvelOriginalAudioPlan*p,MarvelOriginalAudioVariant*v)
{return e&&(e->kind&2)&&marvel_original_audio_read_plan(c,e,p)&&p->automation==1&&!p->selection&&!p->loop_kind&&p->variants==1&&p->timeline_end&&marvel_original_audio_read_variant(c,e,p,0,v)&&v->pitch==0;}
static bool record(const uint8_t*r,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,const MarvelOriginalAudioVariant*v,MarvelOriginalAudioCurve*out)
{
    if(memcmp(r,e->guid,16)||memcmp(r+16,p->route_digest,32)||memcmp(r+48,v->instrument_guid,16)||!nz(r+64)||!nz(r+80)||
       rd32(r+96)!=v->first||rd32(r+100)!=v->end||p->timeline_end!=v->end-v->first)return false;
    MarvelOriginalLayerCurvePoint points[2];for(unsigned i=0;i<2;i++){const uint8_t*q=r+104+i*16;points[i]=(MarvelOriginalLayerCurvePoint){.position=rd32(q),.value=f32(q+4),.shape=f32(q+8),.mode=rd32(q+12)};}
    return points[0].position&&points[1].position==p->timeline_end&&points[0].value==1&&points[1].value==0&&marvel_original_audio_curve_prepare(out,points);
}
bool marvel_original_voice_curves_admit(MarvelOriginalVoiceCurves*c,const MarvelOriginalAudioCatalog*a,MarvelCookedBytes b,
    bool(*verify)(void*,uint64_t,MarvelCookedBytes),void*ctx)
{
    if(!c||c->accepted||!a||!a->accepted||!b.data||b.size<HEAD||!verify||!verify(ctx,a->generation,b))return false;
    uint8_t digest[32];marvel_product_sha256(a->manifest.data,a->manifest.size,digest);size_t count=rd32(b.data+8);
    if(memcmp(b.data,"MCV1",4)||rd32(b.data+4)!=1||!count||count>32||b.size!=HEAD+count*ROW||memcmp(b.data+12,digest,32))return false;
    uint32_t seen=0;
    for(size_t i=0;i<count;i++){const uint8_t*r=b.data+HEAD+i*ROW;bool found=false;
      for(size_t j=0;j<a->event_count;j++){MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;MarvelOriginalAudioVariant v;MarvelOriginalAudioCurve curve={0};
        if(!marvel_original_audio_event_by_handle(a,(int32_t)j+1,&e))return false;if(memcmp(r,e.guid,16))continue;
        if(found||!e.plan||e.plan>32||(seen&(1u<<(e.plan-1)))||!current(a,&e,&p,&v)||!record(r,&e,&p,&v,&curve))return false;
        seen|=1u<<(e.plan-1);found=true;}if(!found)return false;}
    size_t actual=0;for(size_t j=0;j<a->event_count;j++){MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;MarvelOriginalAudioVariant v;
      if(!marvel_original_audio_event_by_handle(a,(int32_t)j+1,&e))return false;
      if(current(a,&e,&p,&v)){if(!(seen&(1u<<(e.plan-1))))return false;actual++;}}
    if(actual!=count)return false;*c=(MarvelOriginalVoiceCurves){a,b,count,true};return true;
}
bool marvel_original_voice_curve_bind(const MarvelOriginalVoiceCurves*c,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,const MarvelOriginalAudioVariant*v,MarvelOriginalAudioCurve*out)
{
    if(!c||!c->accepted||!p||!v||!out||out->accepted)return false;MarvelOriginalAudioPlan pp;MarvelOriginalAudioVariant vv;
    if(!current(c->catalog,e,&pp,&vv)||pp.variant_offset!=p->variant_offset||memcmp(pp.route_digest,p->route_digest,32)||
       memcmp(vv.instrument_guid,v->instrument_guid,16)||memcmp(vv.pcm.sha256,v->pcm.sha256,32)||vv.first!=v->first||vv.end!=v->end)return false;
    for(size_t i=0;i<c->count;i++){const uint8_t*r=c->manifest.data+HEAD+i*ROW;if(!memcmp(r,e->guid,16))return record(r,e,&pp,&vv,out);}return false;
}
bool marvel_original_voice_curve_transform(const MarvelOriginalVoiceCurves*c,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,
    const MarvelOriginalAudioVariant*v,uint32_t first,uint8_t*pcm,uint32_t frames,unsigned channels)
{
    MarvelOriginalAudioCurve curve={0};if(!pcm||!frames||!v||(channels!=1&&channels!=2)||channels!=v->pcm.channels||first<v->first||first>v->end||frames>v->end-first||!marvel_original_voice_curve_bind(c,e,p,v,&curve))return false;
    for(uint32_t i=0;i<frames;i++){float x;if(!marvel_original_audio_curve_eval(&curve,first-v->first+i,&x))return false;
      for(unsigned j=0;j<channels;j++){uint8_t*q=pcm+2*(i*channels+j);int16_t z=(int16_t)(q[0]|(uint16_t)q[1]<<8);int16_t y;if(!marvel_original_audio_curve_pcm16(x,z,&y))return false;q[0]=(uint8_t)y;q[1]=(uint8_t)((uint16_t)y>>8);}}
    return true;
}
