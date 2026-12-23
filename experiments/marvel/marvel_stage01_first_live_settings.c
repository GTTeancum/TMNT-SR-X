#include "marvel_stage01_first_live_settings.h"
#include <math.h>
#include <string.h>
static const char *const keys[MARVEL_STAGE01_FIRST_LIVE_SETTINGS]={
    "HeroSwapAttackLinkTimeWindow","HeroSwapCancelIntoPowerAttackTimeWindow",
    "JumpMoveAcceleration","PlayerMoveSpeedFactorWhenReversing",
    "SprintDeceleration","SprintMinimumDuration","SprintMaxVerticalSpeed",
    "InputBackBufferDuration","SpecialReleaseBufferDuration","AttackRisingInputBufferDuration","InputMenuPauseBackBufferDuration",
    "SprintAnalogFlickTime","SprintAnalogDoubleTapTime","SprintDigitalDoubleTapTime"
};
typedef struct Sink { MarvelStage01FirstLiveSettings staged; unsigned mask; } Sink;
static bool collect(void *ctx,const MarvelCookedGlobalField *f)
{
    Sink *s=ctx;
    if (f->list || strcmp(f->owner,"GameSettings")) return true;
    for (size_t i=0;i<MARVEL_STAGE01_FIRST_LIVE_SETTINGS;++i)
        if (!strcmp(f->name,keys[i])) {
            unsigned bit=1u<<i;
            if ((s->mask&bit)||f->kind!=MARVEL_GLOBAL_F32||f->width!=1||!isfinite(f->u.floats[0])) return false;
            s->mask|=bit;s->staged.values[i]=f->u.floats[0];
        }
    return true;
}
bool marvel_stage01_first_live_settings_decode(MarvelCookedBytes bytes,uint64_t owner,
    MarvelStage01FirstLiveSettings *out)
{
    if (!bytes.data || !owner || !out) return false;
    Sink s={.staged={.source=bytes,.owner=owner}};
    MarvelCookedStage01Globals globals;MarvelCookedGameSettingsOps ops={.ctx=&s,.field=collect};
    if (marvel_cooked_game_settings_read(bytes,&ops,&globals,NULL)!=MARVEL_GAME_SETTINGS_OK ||
        s.mask!=((1u<<MARVEL_STAGE01_FIRST_LIVE_SETTINGS)-1u)) return false;
    *out=s.staged;return true;
}
bool marvel_stage01_first_live_settings_read(const MarvelStage01FirstLiveSettings *s,const char *field,float *out)
{
    if (!s || !s->source.data || !s->source.size || !s->owner || !field || !out) return false;
    for (size_t i=0;i<MARVEL_STAGE01_FIRST_LIVE_SETTINGS;++i)
        if (!strcmp(field,keys[i])) {
            if (!isfinite(s->values[i])) return false;
            *out=s->values[i];return true;
        }
    return false;
}
