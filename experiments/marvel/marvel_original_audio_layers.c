#include "marvel_original_audio_layers.h"
#include "marvel_stage01_product_level_format.h"
#include <string.h>
#include <math.h>
#define LH 44u
#define EH 112u
#define ROW 144u
static uint32_t rd32(const uint8_t*p){return p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static float f32(const uint8_t*p){uint32_t q=rd32(p);float f;memcpy(&f,&q,4);return f;}
static bool nz(const uint8_t*p,size_t n){for(size_t i=0;i<n;i++)if(p[i])return true;return false;}
static bool event(const MarvelOriginalAudioCatalog*c,const uint8_t*g,MarvelOriginalAudioEvent*out)
{
    bool found=false;for(size_t i=0;i<c->event_count;i++){MarvelOriginalAudioEvent e;
      if(!marvel_original_audio_event_by_handle(c,(int32_t)i+1,&e))return false;
      if(!memcmp(g,e.guid,16)){if(found||e.plan||e.kind||e.bank!=2||e.chance!=1||e.cooldown||e.name.size<7||memcmp(e.name.data,"SFX/UI/",7))return false;*out=e;found=true;}}
    return found;
}
static bool plan(const MarvelOriginalLayerCatalog*c,size_t at,MarvelOriginalLayerPlan*p,size_t*next)
{
    if(!c||!p||at>c->manifest.size||c->manifest.size-at<EH)return false;
    const uint8_t*b=c->manifest.data+at;MarvelOriginalLayerPlan t={0};
    t.flags=rd32(b+16);t.direct=b[20];t.alternatives=b[21];t.timeline_end=rd32(b+24);t.rows=at+EH;
    if(b[22]!=2||b[23]||t.direct<2||t.direct>3||(t.alternatives&&t.alternatives!=4)||
       t.direct+t.alternatives>(c->manifest.size-at-EH)/ROW||!event(c->catalog,b,&t.event))return false;
    memcpy(t.playlist,b+28,16);memcpy(t.curve,b+44,16);memcpy(t.mapping,b+60,16);
    if(t.alternatives){
      if(rd32(b+76)!=2||!t.timeline_end||!nz(t.playlist,16)||!nz(t.curve,16)||!nz(t.mapping,16))return false;
      for(unsigned i=0;i<2;i++){const uint8_t*q=b+80+16*i;t.points[i]=(MarvelOriginalLayerCurvePoint){rd32(q),rd32(q+12),f32(q+4),f32(q+8)};}
      if(!t.points[0].position||t.points[0].position>=t.points[1].position||t.points[1].position!=t.timeline_end||
         t.points[0].value!=1||t.points[1].value||!isfinite(t.points[0].shape)||!isfinite(t.points[1].shape)||t.points[0].mode||t.points[1].mode)return false;
    }else if(t.timeline_end||nz(b+28,EH-28))return false;
    *p=t;if(next)*next=t.rows+(t.direct+t.alternatives)*ROW;return true;
}
static bool row(const MarvelOriginalLayerCatalog*c,const MarvelOriginalLayerPlan*p,size_t i,MarvelOriginalLayerRow*out)
{
    if(!c||!p||!out||i>=p->direct+p->alternatives||p->rows>c->manifest.size||ROW*(i+1)>c->manifest.size-p->rows)return false;
    const uint8_t*q=c->manifest.data+p->rows+i*ROW;uint32_t sub=rd32(q+32),extent=rd32(q+36),frames=rd32(q+40),rate=rd32(q+44),channels=rd32(q+48),first=rd32(q+52),end=rd32(q+56);
    float weight=f32(q+60),pitch=f32(q+64),volume=f32(q+68),route=f32(q+136);uint32_t mask=rd32(q+140);
    if(!nz(q,16)||!nz(q+16,16)||!nz(q+104,32)||sub>99999||rate!=48000||(channels!=1&&channels!=2)||frames>(UINT32_MAX-44)/(2*channels)||extent!=44+frames*channels*2||first||!end||end>frames||
       (i<p->direct?(end!=frames||weight!=100):(end!=(frames<p->timeline_end?frames:p->timeline_end)||weight!=25))||
       !isfinite(pitch)||!isfinite(volume)||!isfinite(route)||mask!=5)return false;
    *out=(MarvelOriginalLayerRow){.subsound=sub,.first=first,.end=end,.mask=mask,.weight=weight,.pitch=pitch,.volume_db=volume,.route_db=route};
    memcpy(out->waveform,q,16);memcpy(out->instrument,q+16,16);memcpy(out->route_digest,q+104,32);
    int n=snprintf(out->key,sizeof out->key,"audio/Original/FSB/SFX/%05u.wav",sub);if(n<0||(size_t)n>=sizeof out->key)return false;
    out->pcm=(MarvelOriginalPcmProof){.key=out->key,.frames=frames,.sample_rate=rate,.channels=channels,.source_generation=c->catalog->generation,.extent=extent};memcpy(out->pcm.sha256,q+72,32);return true;
}
bool marvel_original_layer_catalog_admit(MarvelOriginalLayerCatalog*c,const MarvelOriginalAudioCatalog*a,MarvelCookedBytes raw,
    bool(*verify)(void*,uint64_t,MarvelCookedBytes),void*ctx)
{
    if(!c||c->accepted||!a||!a->accepted||!raw.data||raw.size<LH||!verify||!verify(ctx,a->generation,raw))return false;
    uint8_t hash[32];marvel_product_sha256(a->manifest.data,a->manifest.size,hash);
    const uint8_t*q=raw.data;size_t count=rd32(q+8);
    if(memcmp(q,"MLY1",4)||rd32(q+4)!=1||!count||count>MARVEL_LAYER_MAX_EVENTS||memcmp(q+12,hash,32))return false;
    MarvelOriginalLayerCatalog t={.catalog=a,.manifest=raw,.count=count};size_t at=LH;uint8_t seen[MARVEL_LAYER_MAX_EVENTS][16]={{0}};
    for(size_t i=0;i<count;i++){MarvelOriginalLayerPlan p;t.offsets[i]=at;
      if(!plan(&t,at,&p,&at))return false;for(size_t j=0;j<i;j++)if(!memcmp(seen[j],p.event.guid,16))return false;memcpy(seen[i],p.event.guid,16);
      uint8_t instr[MARVEL_LAYER_MAX_ROWS][16]={{0}};for(size_t j=0;j<p.direct+p.alternatives;j++){MarvelOriginalLayerRow r;if(!row(&t,&p,j,&r))return false;
        for(size_t k=0;k<j;k++)if(!memcmp(instr[k],r.instrument,16))return false;memcpy(instr[j],r.instrument,16);}}
    if(at!=raw.size)return false;t.accepted=true;*c=t;return true;
}
bool marvel_original_layer_plan_at(const MarvelOriginalLayerCatalog*c,size_t i,MarvelOriginalLayerPlan*out)
{return c&&c->accepted&&i<c->count&&out&&plan(c,c->offsets[i],out,NULL);}
bool marvel_original_layer_find(const MarvelOriginalLayerCatalog*c,MarvelCookedBytes name,MarvelOriginalLayerPlan*out)
{
    if(!c||!c->accepted||!name.data||!out)return false;
    for(size_t i=0;i<c->count;i++){MarvelOriginalLayerPlan p;if(!plan(c,c->offsets[i],&p,NULL))return false;
      if(p.event.name.size==name.size&&!memcmp(p.event.name.data,name.data,name.size)){*out=p;return true;}}return false;
}
bool marvel_original_layer_read_row(const MarvelOriginalLayerCatalog*c,const MarvelOriginalLayerPlan*p,size_t i,MarvelOriginalLayerRow*out)
{
    MarvelOriginalLayerPlan t;return p&&marvel_original_layer_find(c,p->event.name,&t)&&t.rows==p->rows&&!memcmp(t.event.guid,p->event.guid,16)&&row(c,&t,i,out);
}
static bool owns(void*u,uint64_t gen,int ch)
{
    MarvelOriginalLayerVoice*v=u;MarvelOriginalLayeredScope*s=v?v->scope:NULL;
    return s&&s->catalog&&s->catalog->accepted&&v->claimed&&ch==v->channel&&gen==s->catalog->catalog->generation&&s->ops->owns_voice(s->ops->ctx,gen,ch);
}
static bool file(void*u,const MarvelOriginalPcmProof*p,FILE*f)
{MarvelOriginalLayerVoice*v=u;return v&&p==&v->row.pcm&&f&&owns(u,p->source_generation,v->channel);}
static const MarvelOriginalPcmResident* borrow_sample(void*u,const MarvelOriginalPcmProof*p)
{
    MarvelOriginalLayerVoice*v=u;MarvelOriginalLayeredScope*s=v?v->scope:NULL;
    return s&&p==&v->row.pcm&&owns(u,p->source_generation,v->channel)&&s->ops->borrow_source_sample?
      s->ops->borrow_source_sample(s->ops->ctx,&s->plan,&v->row):NULL;
}
static bool own_sample(void*u,const MarvelOriginalPcmResident*r,const MarvelOriginalPcmProof*p)
{
    MarvelOriginalLayerVoice*v=u;MarvelOriginalLayeredScope*s=v?v->scope:NULL;
    return s&&p==&v->row.pcm&&owns(u,p->source_generation,v->channel)&&s->ops->owns_source_sample&&
      s->ops->owns_source_sample(s->ops->ctx,&s->plan,&v->row,r);
}
static bool transform(void*u,const MarvelOriginalPcmProof*p,uint32_t first,uint8_t*pcm,uint32_t n,unsigned channels)
{
    MarvelOriginalLayerVoice*v=u;MarvelOriginalLayeredScope*s=v?v->scope:NULL;
    if(!v||!s||!v->curved||p!=&v->row.pcm||!owns(u,p->source_generation,v->channel)||!s->source_curve.accepted||
       (s->ops->owns_actual_curve&&!s->ops->owns_actual_curve(s->ops->ctx,&s->plan))||channels!=p->channels)return false;
    for(uint32_t i=0;i<n;i++){float x;if(!marvel_original_audio_curve_eval(&s->source_curve,first+i,&x))return false;
      if(s->ops->eval_actual_curve){float independent;if(!s->ops->eval_actual_curve(s->ops->ctx,&s->plan,first+i,&independent)||memcmp(&x,&independent,sizeof x))return false;}
      for(unsigned j=0;j<channels;j++){uint8_t*q=pcm+2*(i*channels+j);int16_t z=(int16_t)(q[0]|((uint16_t)q[1]<<8));int16_t y;if(!marvel_original_audio_curve_pcm16(x,z,&y))return false;q[0]=(uint8_t)y;q[1]=(uint8_t)((uint16_t)y>>8);}}
    return true;
}
static bool gain(MarvelOriginalLayeredScope*s,MarvelOriginalLayerVoice*v,float*g)
{MarvelOriginalAudioVolumes volume;return s->ops->read_actual_source_volumes(s->ops->ctx,&volume)&&marvel_original_audio_scalar_route_gain(s->scalar,v->row.mask,v->row.route_db+v->row.volume_db,&volume,g);}
bool marvel_original_layered_close(MarvelOriginalLayeredScope*s)
{
    if(!s)return false;for(size_t i=0;i<s->count;i++){MarvelOriginalLayerVoice*v=s->voices+i;if(v->claimed){if(!owns(v,v->row.pcm.source_generation,v->channel))return false;
      marvel_original_pcm_close(&v->stream);if(marvel_original_pcm_source_live(&v->stream))return false;s->ops->release_voice(s->ops->ctx,v->row.pcm.source_generation,v->channel);v->claimed=false;}}
    memset(s,0,sizeof *s);return true;
}
static void layer_stage(const MarvelOriginalLayerOps*o,uint32_t v){if(o&&o->diagnostic_stage)*o->diagnostic_stage=v;}
static bool start(MarvelOriginalLayeredScope*s,const MarvelOriginalLayerCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalLayerOps*ops,MarvelCookedBytes name,bool diagnostic)
{
    layer_stage(ops,1);
    if(!s||s->active||s->count||!c||!c->accepted||!m||!m->accepted||m->catalog!=c->catalog||!ops||(diagnostic?(!ops->owns_scoped_diagnostic||ops->observed_actual_source_play):(ops->owns_scoped_diagnostic||!ops->observed_actual_source_play))||!ops->read_actual_source_volumes||!ops->claim_voice||!ops->owns_voice||!ops->release_voice||(!!ops->borrow_source_sample!=!!ops->owns_source_sample))return false;
    MarvelOriginalLayerPlan p;if(!marvel_original_layer_find(c,name,&p)||!(diagnostic?ops->owns_scoped_diagnostic(ops->ctx,&p):ops->observed_actual_source_play(ops->ctx,&p.event)))return false;
    layer_stage(ops,2);unsigned chosen=0;MarvelOriginalAudioCurve source_curve={0};
    if(p.alternatives&&(!marvel_original_audio_curve_prepare(&source_curve,p.points)||
       (ops->owns_actual_curve&&!ops->owns_actual_curve(ops->ctx,&p))||!ops->choose_actual_smart_random||
       !ops->choose_actual_smart_random(ops->ctx,&p,&chosen)||chosen>=p.alternatives))return false;
    layer_stage(ops,3);memset(s,0,sizeof *s);s->catalog=c;s->scalar=m;s->ops=ops;s->plan=p;s->diagnostic_only=diagnostic;s->source_curve=source_curve;s->count=p.direct+(p.alternatives?1:0);int channels[MARVEL_LAYER_MAX_VOICES];
    for(size_t i=0;i<s->count;i++){MarvelOriginalLayerVoice*v=s->voices+i;v->scope=s;v->curved=i>=p.direct;
      if(ops->diagnostic_row)*ops->diagnostic_row=(uint32_t)i;if(ops->diagnostic_channel)*ops->diagnostic_channel=UINT32_MAX;
      if(ops->diagnostic_pcm_stage)*ops->diagnostic_pcm_stage=0;layer_stage(ops,4);
      if(!marvel_original_layer_read_row(c,&p,v->curved?p.direct+chosen:i,&v->row))goto fail;
      layer_stage(ops,5);if(!ops->claim_voice(ops->ctx,c->catalog->generation,&v->channel))goto fail;v->claimed=true;channels[i]=v->channel;if(ops->diagnostic_channel)*ops->diagnostic_channel=(uint32_t)v->channel;
      if(!owns(v,v->row.pcm.source_generation,v->channel)||v->channel<2||v->channel>=24)goto fail;
      for(size_t j=0;j<i;j++)if(channels[j]==v->channel)goto fail;
      v->ops=(MarvelOriginalPcmOps){.ctx=v,.verify_actual_file=file,.owns_channel=owns,.transform_pcm=v->curved?transform:NULL,.diagnostic_stage=ops->diagnostic_pcm_stage,.borrow_resident=ops->borrow_source_sample?borrow_sample:NULL,.owns_resident=ops->owns_source_sample?own_sample:NULL};float g;layer_stage(ops,6);
      if((v->curved&&v->row.pitch!=0)||!gain(s,v,&g)||!marvel_original_pcm_open_paused(&v->stream,&v->row.pcm,&v->ops,v->channel,v->row.first,v->row.end,48000.f*powf(2.f,v->row.pitch/12.f),g,g))goto fail;layer_stage(ops,7);}
    layer_stage(ops,8);if(!tmnxAudioStartPCMGroup(channels,s->count,&s->start_output_frame))goto fail;s->active=true;layer_stage(ops,9);return true;
fail:s->failed=true;(void)marvel_original_layered_close(s);return false;
}
bool marvel_original_layered_start(MarvelOriginalLayeredScope*s,const MarvelOriginalLayerCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalLayerOps*ops,MarvelCookedBytes name){return start(s,c,m,ops,name,false);}
bool marvel_original_layered_start_diagnostic(MarvelOriginalLayeredScope*s,const MarvelOriginalLayerCatalog*c,const MarvelOriginalAudioScalarMix*m,
    const MarvelOriginalLayerOps*ops,MarvelCookedBytes name){return start(s,c,m,ops,name,true);}
bool marvel_original_layered_tick(MarvelOriginalLayeredScope*s,MarvelOriginalLayeredRecord*r)
{
    if(!s||!s->active||s->failed||!r||(s->diagnostic_only&&!s->ops->owns_scoped_diagnostic(s->ops->ctx,&s->plan)))return false;memset(r,0,sizeof *r);r->voices=s->count;r->scalar_only=true;r->diagnostic_only=s->diagnostic_only;memcpy(r->event_guid,s->plan.event.guid,16);
    for(size_t i=0;i<s->count;i++){MarvelOriginalLayerVoice*v=s->voices+i;float g;bool playing;
      if(!owns(v,v->row.pcm.source_generation,v->channel)||!gain(s,v,&g)||!marvel_original_pcm_update(&v->stream)||!marvel_original_pcm_is_playing(&v->stream,&playing))return s->failed=true,false;
      float mix[12]={g,g};ndspChnSetMix(v->channel,mix);uint64_t wraps;uint32_t cursor;
      if(!marvel_original_pcm_progress(&v->stream,r->source_complete+i,&wraps,&cursor)||wraps)return s->failed=true,false;
      if(!playing){if(r->source_complete[i]!=v->row.end-v->row.first)return s->failed=true,false;v->finished=true;r->finished++;}}
    TmnxAudioStats stats;tmnxAudioSnapshot(&stats);if(stats.frames<s->start_output_frame)return false;r->actual_output_frames=stats.frames-s->start_output_frame;
    r->playing=r->finished<s->count||r->actual_output_frames<s->plan.timeline_end;return true;
}
