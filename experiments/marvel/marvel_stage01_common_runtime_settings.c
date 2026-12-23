#include "marvel_stage01_common_runtime_settings.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
typedef struct Collect { MarvelCommonRuntimeSettings s; uint32_t seen; } Collect;
static const char *const pulse_fields[4][4]={
    {"SlowFxFlashColor","SlowFxFlashFadeInDuration","SlowFxFlashFadeOutDuration","SlowFxFlashDefaultOpacityStepCount"},
    {"RegenFxFlashColor","RegenSlashFadeInDuration","RegenSlashFadeOutDuration","RegenFxFlashDefaultOpacityStepCount"},
    {"StaggerFxFlashColor","StaggerFxFlashFadeInDuration","StaggerFxFlashFadeOutDuration","StaggerFxFlashDefaultOpacityStepCount"},
    {"PassiveAbilityDefaultFlashColor","PassiveAbilityFlashDefaultFadeInDuration","PassiveAbilityFlashDefaultFadeOutDuration","PassiveAbilityFlashDefaultOpacityStepCount"}
};
static bool game(void *ctx,const MarvelCookedGlobalField *f)
{
    Collect *c=ctx;if(f->list||strcmp(f->owner,"GameSettings"))return true;
    for(unsigned p=0;p<4;++p)for(unsigned k=0;k<4;++k)if(!strcmp(f->name,pulse_fields[p][k])) {
        unsigned bit=1u<<(p*4+k);
        if(c->seen&bit)return false;
        MarvelCommonPulseSpec *s=&c->s.pulse[p];
        if(k==0) {
            if(f->kind!=MARVEL_GLOBAL_RGBA)return false;
            memcpy(s->rgba,f->u.rgba,4);
        } else if(k==3) {
            if(f->kind!=MARVEL_GLOBAL_I32||f->width!=1)return false;
            s->steps=f->u.ints[0];
        } else {
            if(f->kind!=MARVEL_GLOBAL_F32||f->width!=1||!isfinite(f->u.floats[0]))return false;
            if(k==1)s->fade_in=f->u.floats[0];else s->fade_out=f->u.floats[0];
        }
        c->seen|=bit;return true;
    }
    if(!strcmp(f->name,"ShadowType")) {
        if((c->seen&(1u<<16))||f->kind!=MARVEL_GLOBAL_I32||f->width!=1)return false;
        c->s.shadow_type=f->u.ints[0];c->seen|=1u<<16;
    } else if(!strcmp(f->name,"MaxHopStepSize")) {
        if((c->seen&(1u<<17))||f->kind!=MARVEL_GLOBAL_F32||f->width!=1||!isfinite(f->u.floats[0]))return false;
        c->s.hop_max=f->u.floats[0];c->seen|=1u<<17;
    } else if(!strcmp(f->name,"HeroSwapAttackLinkTimeWindow")) {
        if((c->seen&(1u<<20))||f->kind!=MARVEL_GLOBAL_F32||f->width!=1||!isfinite(f->u.floats[0]))return false;
        c->s.swap_link_window=f->u.floats[0];c->seen|=1u<<20;
    }
    return true;
}
static bool engine(void *ctx,const MarvelCookedEngineSharedField *f)
{
    Collect *c=ctx;
    if(!strcmp(f->name,"DamageTakerInvulnerabilityBlinkFrequency")) {
        if(c->seen&(1u<<18)||f->kind!=MARVEL_ENGINE_SHARED_F32||!isfinite(f->value.vector[0])||f->value.vector[0]<=0)return false;
        c->s.blink_frequency=f->value.vector[0];c->seen|=1u<<18;
    } else if(!strcmp(f->name,"SceneSectorSize")){
        if(c->seen&(1u<<19)||f->kind!=MARVEL_ENGINE_SHARED_VEC2||!isfinite(f->value.vector[0])||
            !isfinite(f->value.vector[1])||f->value.vector[0]<=0||f->value.vector[1]<=0)return false;
        memcpy(c->s.sector,f->value.vector,sizeof c->s.sector);c->seen|=1u<<19;
    }
    return true;
}
bool marvel_common_runtime_settings_read(MarvelCookedBytes eng,MarvelCookedBytes g,uint64_t gen,MarvelCommonRuntimeSettings*out)
{
    if(!eng.data||!g.data||!gen||!out)return false;
    Collect c={.s={.engine=eng,.game=g,.source_generation=gen}};
    const MarvelCookedGameSettingsOps go={.ctx=&c,.field=game};
    const MarvelCookedEngineSharedOps eo={&c,engine};
    if(marvel_cooked_game_settings_read(g,&go,&c.s.common,NULL)!=MARVEL_GAME_SETTINGS_OK||
       !marvel_cooked_boot_engine_settings_visit(eng,&eo,&c.s.engine_typed)||c.seen!=0x1fffffu)return false;
    *out=c.s;return true;
}
static float clamp01(float v){return v<0?0:v>1?1:v;}
bool marvel_common_runtime_pulse_native(const MarvelCommonPulseSpec*s,const uint8_t custom[4],FlashAnim*out)
{
    if(!s||!custom||!out||out->colors||!isfinite(s->fade_in)||!isfinite(s->fade_out))return false;
    const uint8_t *rgba=(custom[0]||custom[1]||custom[2]||custom[3])?custom:s->rgba;
    float in=fmaxf(s->fade_in,0),off=fmaxf(s->fade_out,0);
    double count=ceil((double)((in+off)/.01f));
    if(count<0||count>100000)return false; /* bounded source representation */
    size_t n=(size_t)count;
    uint8_t(*colors)[4]=calloc(n?n:1,4);
    if(!colors)return false;
    const int steps=s->steps>0?s->steps:1;
    for(size_t i=0;i<n;++i) {
        float t=(float)i*.01f;
        float v=t<in?(in>0?clamp01(t/in):1.f):(off>0?clamp01(1.f-(t-in)/off):0.f);
        v=(float)round((double)(v*(float)steps))/(float)steps;
        float alpha=(float)rgba[3]/255.f*v*255.f;
        memcpy(colors[i],rgba,3);colors[i][3]=(uint8_t)fminf(fmaxf(alpha,0),255);
    }
    *out=(FlashAnim){.delay=.01f,.mode=FLASH_MODE_FLASH,.count=(int)n,.colors=colors};return true;
}
