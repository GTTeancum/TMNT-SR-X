#include "marvel_original_audio_parameter_owner.h"
#include "marvel_stage01_product_level_format.h"
#include <math.h>
#include <string.h>
static uint32_t rd32(const uint8_t*p){return p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static float f32(const uint8_t*p){uint32_t n=rd32(p);float v;memcpy(&v,&n,4);return v;}
static bool nz(const uint8_t*p,size_t n){for(size_t i=0;i<n;i++)if(p[i])return true;return false;}
static bool live(const MarvelOriginalAudioParameterOwner*o)
{
    return o&&o->accepted&&!o->failed&&o->catalog&&o->catalog->accepted&&o->ops&&
      o->ops->owns_actual_parameter_registry(o->ops->ctx,o,o->catalog->generation);
}
static int index_for(const MarvelOriginalAudioParameterOwner*o,const char*name)
{
    if(!live(o)||!name)return -1;
    int found=-1;
    for(size_t i=0;i<2;i++)if(marvel_cooked_string_equals(o->values[i].name,name)){if(found>=0)return -1;found=(int)i;}
    return found;
}
bool marvel_original_audio_parameters_admit(MarvelOriginalAudioParameterOwner*o,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes raw,
    bool(*verify)(void*,uint64_t,MarvelCookedBytes),void*ctx,const MarvelOriginalAudioParameterOps*ops)
{
    if(!o||o->accepted||!c||!c->accepted||!raw.data||raw.size<44||!verify||!verify(ctx,c->generation,raw)||
       !ops||!ops->owns_actual_parameter_registry||!ops->reached_original_parameter_set||!ops->read_actual_source_voice_count)return false;
    uint8_t digest[32];marvel_product_sha256(c->manifest.data,c->manifest.size,digest);
    const uint8_t*s=raw.data;if(memcmp(s,"MPAR",4)||rd32(s+4)!=1||rd32(s+8)!=2||memcmp(s+12,digest,32))return false;
    MarvelOriginalAudioParameterOwner t={.catalog=c,.manifest=raw,.ops=ops};size_t at=44;
    const char*expected[]={"Pause","BossEnraged"};
    for(size_t i=0;i<2;i++){
        if(raw.size-at<84)return false;const uint8_t*p=raw.data+at;uint32_t n=rd32(p+80);
        if(n>raw.size-at-84||n!=strlen(expected[i])||memcmp(p+84,expected[i],n)||!nz(p,16)||!nz(p+16,32))return false;
        MarvelOriginalAudioParameter*r=t.values+i;
        memcpy(r->guid,p,16);memcpy(r->source_sha256,p+16,32);r->flags=rd32(p+48);r->type=rd32(p+52);r->bank_mask=rd32(p+56);
        r->minimum=f32(p+60);r->maximum=f32(p+64);r->initial=f32(p+68);r->velocity=f32(p+72);r->seek=f32(p+76);
        r->name=(MarvelCookedBytes){p+84,n};r->target=r->current=r->initial;
        if(r->flags!=(i?9u:1u)||r->type||r->bank_mask!=(i?3u:5u)||r->minimum!=0||r->maximum!=1||r->initial||
           r->velocity||r->seek!=(i?0.f:3.f)||(i&&!memcmp(r->guid,t.values[0].guid,16)))return false;
        at+=84+n;
    }
    if(at!=raw.size)return false;t.accepted=true;*o=t;
    if(!live(o)){memset(o,0,sizeof *o);return false;}return true;
}
bool marvel_original_audio_parameter_read(const MarvelOriginalAudioParameterOwner*o,const char*n,MarvelOriginalAudioParameter*out)
{int i=index_for(o,n);if(i<0||!out)return false;*out=o->values[i];return true;}
bool marvel_original_audio_parameter_set(MarvelOriginalAudioParameterOwner*o,const void*actual_source_owner,const char*n,float value)
{
    int i=index_for(o,n);size_t active=0;
    if(i<0||!actual_source_owner||!isfinite(value)||o->serial==UINT64_MAX)return false;
    MarvelOriginalAudioParameter*r=o->values+i;
    if(value<r->minimum||value>r->maximum||r->writes==UINT64_MAX||
       (i==1&&value!=0.f&&value!=1.f)||!o->ops->reached_original_parameter_set(o->ops->ctx,actual_source_owner,r,value)||
       !o->ops->read_actual_source_voice_count(o->ops->ctx,&active))return false;
    /* Actual BossEnraged source seek zero: exact immediate value. Pause
     * source seek speed3 is retained, but changing it requires a real
     * parameter timeline owner; never invent the current value. */
    if(r->seek!=0.f&&r->current!=value)return false; /* no unproved Pause slew */
    if(active&&(!o->ops->apply_active_parameter||!o->ops->apply_active_parameter(o->ops->ctx,r,value)))return false;
    r->target=r->current=value;++r->writes;++o->serial;return true;
}
