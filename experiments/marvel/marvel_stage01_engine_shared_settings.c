#include "marvel_stage01_engine_shared_settings.h"
#include "cooked_game_settings.h"
#include <math.h>
#include <string.h>
typedef struct {
    const char *source;
    MarvelCookedEngineSharedKind kind;
    size_t offset,width;
} Descriptor;
#define D(native,source,kind) {#source,MARVEL_ENGINE_SHARED_##kind,offsetof(LvlSettings,native),sizeof(((LvlSettings*)0)->native)}
static const Descriptor descriptors[]={
    D(autoScrollActiveCharacterSpeedFactor,AutoScrollActiveCharacterSpeedFactor,F32),
    D(autoScrollAirHazardSpeedFactor,AutoScrollAirHazardSpeedFactor,F32),
    D(autoScrollDeadCharacterSpeedFactor,AutoScrollDeadCharacterSpeedFactor,F32),
    D(autoScrollDespawnBorder,AutoScrollDespawnBorder,F32),
    D(autoScrollEdgeSpawnOffset,AutoScrollEdgeSpawnOffset,F32),
    D(autoScrollGroundHazardSpeedFactor,AutoScrollGroundHazardSpeedFactor,F32),
    D(autoScrollHazardWarningTimeThreshold,AutoScrollHazardWarningTimeThreshold,F32),
    D(autoScrollParticleSpeedFactor,AutoScrollParticleSpeedFactor,F32),
    D(autoScrollPickupScrollSpeedFactor,AutoScrollPickupScrollSpeedFactor,F32),
    D(buttonDisplayButtonOffset,ButtonDisplayButtonOffset,VEC2),
    D(buttonDisplayButtonVerticalCenter,ButtonDisplayButtonVerticalCenter,BOOL),
    D(buttonDisplayIconOffset,ButtonDisplayIconOffset,VEC2),
    D(buttonDisplayTextOffset,ButtonDisplayTextOffset,VEC2),
    D(damageTakerInvulnerabilityBlinkFrequency,DamageTakerInvulnerabilityBlinkFrequency,F32),
    D(startTriggeredFadeDuration,StartTriggeredFadeDuration,F32),
    D(stopTriggeredFadeDuration,StopTriggeredFadeDuration,F32)
};
#undef D
enum { SHARED_COUNT=sizeof descriptors/sizeof descriptors[0] };
typedef struct {
    bool seen[SHARED_COUNT];
    MarvelProductSharedSetting records[SHARED_COUNT];
    size_t count;
} Projection;
static bool project(void *opaque,const MarvelCookedEngineSharedField *f)
{
    Projection *p=opaque;
    if (!f || !f->name || !f->raw.data || !f->raw.size ||
        f->source_ordinal>=MARVEL_SETTING_ENGINE_FIELD) return false;
    for(size_t i=0;i<SHARED_COUNT;++i) {
        const Descriptor *d=descriptors+i;
        if(strcmp(f->name,d->source)) continue;
        if(p->seen[i] || f->kind!=d->kind || p->count>=SHARED_COUNT ||
            d->offset>UINT32_MAX || d->width>sizeof p->records[0].value) return false;
        MarvelProductSharedSetting r={.native_offset=(uint32_t)d->offset,
            .byte_count=(uint32_t)d->width,
            .source_field=MARVEL_SETTING_ENGINE_FIELD|(uint32_t)f->source_ordinal};
        if(f->kind==MARVEL_ENGINE_SHARED_BOOL) {
            if(d->width!=sizeof(int32_t)) return false;
            const int32_t value=f->value.flag?1:0;
            r.typed_kind=MARVEL_GLOBAL_BOOL;
            memcpy(r.value,&value,sizeof value);
        } else if(f->kind==MARVEL_ENGINE_SHARED_F32 || f->kind==MARVEL_ENGINE_SHARED_VEC2) {
            const size_t count=f->kind==MARVEL_ENGINE_SHARED_F32?1u:2u;
            if(d->width!=count*sizeof(float) || !isfinite(f->value.vector[0]) ||
                (count==2 && !isfinite(f->value.vector[1]))) return false;
            r.typed_kind=count==1?MARVEL_GLOBAL_F32:MARVEL_GLOBAL_VECTOR;
            memcpy(r.value,f->value.vector,d->width);
        } else return false;
        p->records[p->count++]=r;
        p->seen[i]=true;
        return true;
    }
    return true;
}
bool marvel_stage01_engine_shared_settings_project(MarvelCookedBytes source,
    MarvelProductSharedSetting *out,size_t capacity,size_t *count)
{
    Projection p={0};
    MarvelCookedBootEngineSettings typed;
    const MarvelCookedEngineSharedOps ops={&p,project};
    if(!out || !count || capacity<SHARED_COUNT ||
       !marvel_cooked_boot_engine_settings_visit(source,&ops,&typed) || p.count!=SHARED_COUNT)
        return false;
    memcpy(out,p.records,sizeof p.records);
    *count=p.count;
    return true;
}
bool marvel_stage01_engine_shared_settings_matches(MarvelCookedBytes source,
    const MarvelProductSharedSetting *records,size_t count)
{
    MarvelProductSharedSetting exact[SHARED_COUNT];
    size_t n=0;
    return records && count==SHARED_COUNT &&
        marvel_stage01_engine_shared_settings_project(source,exact,SHARED_COUNT,&n) &&
        n==count && !memcmp(records,exact,sizeof exact);
}
