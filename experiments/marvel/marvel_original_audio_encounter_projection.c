#include "marvel_original_audio_encounter_projection.h"
#include <math.h>
#include <string.h>
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool event(const MarvelOriginalEncounterProjection*o,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p)
{
    MarvelOriginalAudioEvent found;MarvelOriginalAudioPlan actual;
    return o&&o->catalog&&o->catalog->accepted&&e&&p&&e->handle>0&&
      marvel_original_audio_event_by_handle(o->catalog,e->handle,&found)&&same(e->name,found.name)&&
      !memcmp(e->guid,found.guid,16)&&e->plan==found.plan&&!e->kind&&e->bank==2&&
      marvel_original_audio_read_plan(o->catalog,&found,&actual)&&
      !memcmp(p->route_digest,actual.route_digest,32)&&!memcmp(p->event_guid,actual.event_guid,16)&&
      p->variant_offset==actual.variant_offset&&p->source_flags==actual.source_flags&&
      p->variants==actual.variants&&p->selection==actual.selection&&p->loop_kind==actual.loop_kind&&
      p->automation==actual.automation&&p->timeline_end==actual.timeline_end&&p->loop_first==actual.loop_first&&
      p->static_db==actual.static_db&&p->seek_base==actual.seek_base&&p->seek_amount==actual.seek_amount&&p->pitch_amount==actual.pitch_amount;
}
static int kind(const MarvelOriginalAudioEvent*e)
{
    if(marvel_cooked_string_equals(e->name,"SFX/Enemies/Bugs/BugM_EatingGarbage"))return 1;
    if(marvel_cooked_string_equals(e->name,"SFX/Enemies/Bugs/BugM_EatingMeat_Lp"))return 2;
    if(marvel_cooked_string_equals(e->name,"SFX/Enemies/BugsFlying/BugF_Idle_Lp"))return 3;
    if(marvel_cooked_string_equals(e->name,"SFX/Enemies/BugsFlying/BugF_Attack01"))return 4;
    return 0;
}
bool marvel_original_encounter_projection_route(const MarvelOriginalEncounterProjection*o,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p)
{
    if(!event(o,e,p)||!o->owns_source_audio_rng||!o->source_audio_unit||
       !o->owns_source_audio_rng(o->ctx,o->catalog->generation)||p->timeline_end||p->loop_first)return false;
    switch(kind(e)){
    case 1:return p->selection==2&&p->variants==4&&!p->loop_kind&&!p->automation&&!p->seek_base&&!p->seek_amount&&!p->pitch_amount;
    case 2:return !p->selection&&p->variants==1&&p->loop_kind==1&&p->automation==2&&p->seek_base==50.f&&p->seek_amount==80.f&&!p->pitch_amount;
    case 3:return p->selection==2&&p->variants==4&&p->loop_kind==1&&p->automation==2&&p->seek_base==50.f&&p->seek_amount==80.f&&!p->pitch_amount;
    case 4:return p->selection==2&&p->variants==5&&!p->loop_kind&&p->automation==4&&!p->seek_base&&!p->seek_amount&&p->pitch_amount==4.1666669845581055f;
    default:return false;
    }
}
bool marvel_original_preview_projection_route(const MarvelOriginalEncounterProjection*o,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p)
{
    if(!event(o,e,p)||!o->owns_source_audio_rng||!o->source_audio_unit||
       !o->owns_source_audio_rng(o->ctx,o->catalog->generation)||
       !marvel_cooked_string_equals(e->name,"SFX/Players/Spiderman/SelectIdle")||
       p->source_flags!=0x1c41u||p->timeline_end||p->loop_first||p->selection!=2||p->variants!=4||
       p->loop_kind||p->automation!=4||p->seek_base||p->seek_amount||p->pitch_amount!=4.1666669845581055f)return false;
    const uint32_t subs[]={3061,4586,2675,4610};
    for(unsigned i=0;i<4;i++){
        MarvelOriginalAudioVariant v;
        if(!marvel_original_audio_read_variant(o->catalog,e,p,i,&v)||v.subsound!=subs[i]||v.weight!=25.f||
           v.pitch!=2.5f||v.volume_db!=0.f||v.first||v.end!=v.pcm.frames||v.pcm.sample_rate!=48000u||v.pcm.channels!=1)return false;
    }
    return true;
}
static bool variant(const MarvelOriginalEncounterProjection*o,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,const MarvelOriginalAudioVariant*v)
{
    if(!v||!v->pcm.key||v->pcm.source_generation!=o->catalog->generation||v->first>=v->end||v->end>v->pcm.frames)return false;
    unsigned found=0;
    for(unsigned i=0;i<p->variants;i++){
        MarvelOriginalAudioVariant a;
        if(!marvel_original_audio_read_variant(o->catalog,e,p,i,&a))return false;
        if(memcmp(a.instrument_guid,v->instrument_guid,16))continue;
        if(memcmp(a.waveform_guid,v->waveform_guid,16)||memcmp(a.pcm.sha256,v->pcm.sha256,32)||
           strcmp(a.pcm.key,v->pcm.key)||a.pcm.extent!=v->pcm.extent||a.pcm.frames!=v->pcm.frames||
           a.pcm.sample_rate!=v->pcm.sample_rate||a.pcm.channels!=v->pcm.channels||a.subsound!=v->subsound||
           a.first!=v->first||a.end!=v->end||a.pitch!=v->pitch||a.volume_db!=v->volume_db||a.weight!=v->weight)return false;
        ++found;
    }return found==1;
}
static bool modulation(void*ctx,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,
    const MarvelOriginalAudioVariant*v,uint32_t*first,float*pitch,bool preview)
{
    MarvelOriginalEncounterProjection*o=ctx;
    if(!first||!pitch||!(preview?marvel_original_preview_projection_route(o,e,p):marvel_original_encounter_projection_route(o,e,p))||!variant(o,e,p,v)||
       *first!=v->first||*pitch!=v->pitch)return false;
    if(!p->automation)return true;
    float u;if(!o->source_audio_unit(o->ctx,&u)||!isfinite(u)||u<0||u>1)return false;
    if(p->automation==2){
        /* Original property map linear normalized [0,1] -> seek 0..100,
         * source base 50% + random width80%, endpoints 10..90%. */
        const double seek=(double)p->seek_base+((double)u-.5)*(double)p->seek_amount;
        uint64_t offset=(uint64_t)((double)(v->end-v->first)*seek/100.);
        if(offset>=(uint64_t)(v->end-v->first))return false;
        *first=v->first+(uint32_t)offset;
    }else if(p->automation==4){
        /* Original property map [-1,+1] -> [-24,+24] semitones.
         * Authored random width 4.1666669846% = +/-1 semitone native
         * binary32; selected instrument's authored base pitch remains. */
        volatile float radius=p->pitch_amount*.01f*24.f;
        volatile float out=v->pitch+(2.f*u-1.f)*radius;
        if(radius!=1.f||!isfinite(out))return false;*pitch=out;
    }else return false;
    return true;
}

bool marvel_original_encounter_projection_modulation(void*ctx,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,
    const MarvelOriginalAudioVariant*v,uint32_t*first,float*pitch)
{return modulation(ctx,e,p,v,first,pitch,false);}
bool marvel_original_preview_projection_modulation(void*ctx,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,
    const MarvelOriginalAudioVariant*v,uint32_t*first,float*pitch)
{return modulation(ctx,e,p,v,first,pitch,true);}
