#include "marvel_stage01_common_settings.h"
#include "marvel_stage01_engine_shared_settings.h"
#include <math.h>
#include <string.h>
typedef struct SettingDescriptor {
    const char *name;
    MarvelCookedGlobalKind kind;size_t width,offset,size;
} SettingDescriptor;
#define ENTRY(NATIVE,SOURCE,KIND,WIDTH) {#SOURCE,KIND,WIDTH,offsetof(LvlSettings,NATIVE),sizeof(((LvlSettings*)0)->NATIVE)}
static const SettingDescriptor descriptors[]={
    ENTRY(gravityAcceleration,GravityAcceleration,MARVEL_GLOBAL_F32,1),
    ENTRY(gravityMaxSpeed,GravityMaxSpeed,MARVEL_GLOBAL_F32,1),
    ENTRY(grabReactionShakeDuration,GrabReactionShakeDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(grabReactionShakeFrequency,GrabReactionShakeFrequency,MARVEL_GLOBAL_F32,1),
    ENTRY(grabReactionShakeAmplitude,GrabReactionShakeAmplitude,MARVEL_GLOBAL_F32,1),
    ENTRY(jumpGravityAcceleration,JumpGravityAcceleration,MARVEL_GLOBAL_F32,1),
    ENTRY(maxHopStepSize,MaxHopStepSize,MARVEL_GLOBAL_F32,1),
    ENTRY(enemyReachableHeight,EnemyReachableHeight,MARVEL_GLOBAL_F32,1),
    ENTRY(jumpPeakRequiredSpeed,JumpPeakRequiredSpeed,MARVEL_GLOBAL_F32,1),
    ENTRY(jumpImpulse,JumpImpulse,MARVEL_GLOBAL_F32,1),
    ENTRY(hitShakeDuration,HitShakeDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(hitShakeFrequency,HitShakeFrequency,MARVEL_GLOBAL_F32,1),
    ENTRY(hitShakeAmplitude,HitShakeAmplitude,MARVEL_GLOBAL_F32,1),
    ENTRY(blockShakeDuration,BlockShakeDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(blockShakeFrequency,BlockShakeFrequency,MARVEL_GLOBAL_F32,1),
    ENTRY(blockShakeAmplitude,BlockShakeAmplitude,MARVEL_GLOBAL_F32,1),
    ENTRY(thrownBounceShakeIntensity,ThrownBounceShakeIntensity,MARVEL_GLOBAL_VECTOR,2),
    ENTRY(thrownBounceShakeDuration,ThrownBounceShakeDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(grabFacingDistanceThreshold,GrabFacingDistanceThreshold,MARVEL_GLOBAL_F32,1),
    ENTRY(grabReactionMinimumLengthFactor,GrabReactionMinimumLengthFactor,MARVEL_GLOBAL_F32,1),
    ENTRY(fallInHoleDuration,FallInHoleDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(fallInHoleMessageDelay,FallInHoleMessageDelay,MARVEL_GLOBAL_F32,1),
    ENTRY(fallInHoleDamage,FallInHoleDamage,MARVEL_GLOBAL_I32,1),
    ENTRY(grabReactionLengthReductionPerInput,GrabReactionLengthReductionPerInput,MARVEL_GLOBAL_F32,1),
    ENTRY(grabReactionPushAwayShakeDuration,GrabReactionPushAwayShakeDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(grabReactionPushAwayShakeFrequency,GrabReactionPushAwayShakeFrequency,MARVEL_GLOBAL_F32,1),
    ENTRY(grabReactionPushAwayShakeAmplitude,GrabReactionPushAwayShakeAmplitude,MARVEL_GLOBAL_F32,1),
    ENTRY(enemyWeakGrabReactionDuration,EnemyWeakGrabReactionDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(enemyStrongGrabReactionDuration,EnemyStrongGrabReactionDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(combatRingTokens,CombatRingTokens,MARVEL_GLOBAL_DIFFICULTY_I32,3),
    ENTRY(combatRingTokenBaseCooldown,CombatRingTokenBaseCooldown,MARVEL_GLOBAL_DIFFICULTY_F32,3),
    ENTRY(combatRingTokenPlayerMaxHPCooldown,CombatRingTokenPlayerMaxHPCooldown,MARVEL_GLOBAL_F32,1),
    ENTRY(combatRingTokenPlayerHighHPCooldown,CombatRingTokenPlayerHighHPCooldown,MARVEL_GLOBAL_F32,1),
    ENTRY(combatRingTokenPlayerMedHPCooldown,CombatRingTokenPlayerMedHPCooldown,MARVEL_GLOBAL_F32,1),
    ENTRY(combatRingTokenPlayerLowHPCooldown,CombatRingTokenPlayerLowHPCooldown,MARVEL_GLOBAL_F32,1),
    ENTRY(combatRingBuzzArea,CombatRingBuzzArea,MARVEL_GLOBAL_RECT,4),
    ENTRY(combatRingBuzzMinDistFromOtherSlots,CombatRingBuzzMinDistFromOtherSlots,MARVEL_GLOBAL_F32,1),
    ENTRY(combatRingBuzzMinDistFromOwner,CombatRingBuzzMinDistFromOwner,MARVEL_GLOBAL_F32,1),
    ENTRY(combatRingWaitSlotOffset,CombatRingWaitSlotOffset,MARVEL_GLOBAL_VECTOR,2),
    ENTRY(startingMaxHP,StartingMaxHP,MARVEL_GLOBAL_I32,1),
    ENTRY(startingLifeCount,StartingLifeCount,MARVEL_GLOBAL_I32,1),
    ENTRY(playerGetUpInvulnerabilityDuration,PlayerGetUpInvulnerabilityDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(grabTriggerDelay,GrabTriggerDelay,MARVEL_GLOBAL_F32,1),
    ENTRY(weakGrabAbortPushbackImpulse,WeakGrabAbortPushbackImpulse,MARVEL_GLOBAL_IMPULSE,2),
    ENTRY(koDurationSingle,KODurationSingle,MARVEL_GLOBAL_F32,1),
    ENTRY(koDurationMulti,KODurationMulti,MARVEL_GLOBAL_F32,1),
    ENTRY(deathBlinkInterval,DeathBlinkInterval,MARVEL_GLOBAL_F32,1),
    ENTRY(deathBlinkDuration,DeathBlinkDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(enemyDeathFlashPreFlashColor,EnemyDeathFlashPreFlashColor,MARVEL_GLOBAL_RGBA,4),
    ENTRY(enemyDeathFlashFlashStartColor,EnemyDeathFlashFlashStartColor,MARVEL_GLOBAL_RGBA,4),
    ENTRY(enemyDeathFlashFlashEndColor,EnemyDeathFlashFlashEndColor,MARVEL_GLOBAL_RGBA,4),
    ENTRY(enemyDeathFlashStartDuration,EnemyDeathFlashStartDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(enemyDeathFlashStartStepCount,EnemyDeathFlashStartStepCount,MARVEL_GLOBAL_I32,1),
    ENTRY(enemyDeathFlashBlendDuration,EnemyDeathFlashBlendDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(enemyDeathFlashBlendStepCount,EnemyDeathFlashBlendStepCount,MARVEL_GLOBAL_I32,1),
    ENTRY(enemyDeathFlashHoldDuration,EnemyDeathFlashHoldDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(enemyDeathFlashEndDuration,EnemyDeathFlashEndDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(enemyDeathFlashEndStepCount,EnemyDeathFlashEndStepCount,MARVEL_GLOBAL_I32,1),
    ENTRY(enemyDeathDimStartColor,EnemyDeathDimStartColor,MARVEL_GLOBAL_RGBA,4),
    ENTRY(enemyDeathDimEndColor,EnemyDeathDimEndColor,MARVEL_GLOBAL_RGBA,4),
    ENTRY(enemyDeathDimFadeInDuration,EnemyDeathDimFadeInDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(comboExpirationTime,ComboExpirationTime,MARVEL_GLOBAL_F32,1),
    ENTRY(specialActivationScreenDimInOutDuration,SpecialActivationScreenDimInOutDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(specialActivationScreenDimOpacity,SpecialActivationScreenDimOpacity,MARVEL_GLOBAL_F32,1),
    ENTRY(playerPickupCollectionDepth,PlayerPickupCollectionDepth,MARVEL_GLOBAL_RANGE,2),
    ENTRY(arcadeStartingContinueCount,ArcadeStartingContinueCount,MARVEL_GLOBAL_DIFFICULTY_I32,3),
    ENTRY(specialAttackReminderInitialDelay,SpecialAttackReminderInitialDelay,MARVEL_GLOBAL_F32,1),
    ENTRY(specialAttackReminderRepeatDelay,SpecialAttackReminderRepeatDelay,MARVEL_GLOBAL_F32,1),
    ENTRY(specialAttackReminderDuration,SpecialAttackReminderDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(specialAttackReminderBlinkInterval,SpecialAttackReminderBlinkInterval,MARVEL_GLOBAL_F32,1),
    ENTRY(specialAttackReminderBlinkInDuration,SpecialAttackReminderBlinkInDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(specialAttackReminderBlinkOutDuration,SpecialAttackReminderBlinkOutDuration,MARVEL_GLOBAL_F32,1),
    ENTRY(specialAttackReminderHUDOffset,SpecialAttackReminderHUDOffset,MARVEL_GLOBAL_VECTOR,2),
    ENTRY(comboExpirationWarningTime,ComboExpirationWarningTime,MARVEL_GLOBAL_F32,1),
    ENTRY(comboExpirationWarningBlinkFrequency,ComboExpirationWarningBlinkFrequency,MARVEL_GLOBAL_F32,1),
    ENTRY(bossHUDEnabled,BossHUDEnabled,MARVEL_GLOBAL_BOOL,1),
};
#undef ENTRY
enum { COMMON_COUNT=sizeof descriptors/sizeof descriptors[0] };
typedef struct SettingsVisit {
    MarvelProductSharedSetting *records;
    size_t capacity,total,count;
    bool found[COMMON_COUNT];
} SettingsVisit;
static bool collect(void *opaque,const MarvelCookedGlobalField *f)
{
    SettingsVisit *v=opaque;
    size_t original=v->total++;
    if(f->list||!f->owner||strcmp(f->owner,"GameSettings")||!f->name)return true;
    for(size_t i=0;i<COMMON_COUNT;++i) {
        const SettingDescriptor *d=descriptors+i;
        if(strcmp(d->name,f->name))continue;
        if(v->found[i]||v->count>=v->capacity||f->kind!=d->kind||f->width!=d->width||
           f->wire_type.size||d->size>16||original>UINT32_MAX)return false;
        MarvelProductSharedSetting r={.native_offset=(uint32_t)d->offset,.byte_count=(uint32_t)d->size,
            .source_field=(uint32_t)original,.typed_kind=(uint32_t)d->kind};
        switch(f->kind) {
        case MARVEL_GLOBAL_BOOL: {
            int32_t value=f->u.flag?1:0;if(d->size!=sizeof value)return false;
            memcpy(r.value,&value,sizeof value);break;
        }
        case MARVEL_GLOBAL_I32:case MARVEL_GLOBAL_DIFFICULTY_I32:case MARVEL_GLOBAL_RECT:
            if(d->size!=d->width*sizeof(int32_t))return false;
            memcpy(r.value,f->u.ints,d->size);break;
        case MARVEL_GLOBAL_F32:case MARVEL_GLOBAL_DIFFICULTY_F32:case MARVEL_GLOBAL_VECTOR:
        case MARVEL_GLOBAL_IMPULSE:case MARVEL_GLOBAL_RANGE:
            if(d->size!=d->width*sizeof(float))return false;
            for(size_t k=0;k<d->width;++k)if(!isfinite(f->u.floats[k]))return false;
            memcpy(r.value,f->u.floats,d->size);break;
        case MARVEL_GLOBAL_RGBA:
            if(d->size!=4)return false;
            memcpy(r.value,f->u.rgba,4);break;
        default:return false;
        }
        v->records[v->count++]=r;v->found[i]=true;return true;
    }
    return true;
}
bool marvel_stage01_shared_settings_project(MarvelCookedBytes source,MarvelProductSharedSetting *records,
    size_t capacity,MarvelProductSettingsProjection *out)
{
    if(!source.data||!source.size||!records||capacity<COMMON_COUNT||!out)return false;
    SettingsVisit v={.records=records,.capacity=capacity};
    const MarvelCookedGameSettingsOps ops={.ctx=&v,.field=collect};
    MarvelCookedStage01Globals globals;
    if(marvel_cooked_game_settings_read(source,&ops,&globals,NULL)!=MARVEL_GAME_SETTINGS_OK||
       v.count!=COMMON_COUNT)return false;
    for(size_t i=0;i<COMMON_COUNT;++i)if(!v.found[i])return false;
    *out=(MarvelProductSettingsProjection){.original=source,.globals=globals,.records=records,
        .count=v.count,.capacity=capacity,.original_visitor_count=v.total};return true;
}
bool marvel_stage01_shared_settings_matches(MarvelCookedBytes source,const MarvelProductSharedSetting *records,size_t count)
{
    MarvelProductSharedSetting actual[COMMON_COUNT];MarvelProductSettingsProjection p;
    return records&&count==COMMON_COUNT&&marvel_stage01_shared_settings_project(source,actual,COMMON_COUNT,&p)&&
        !memcmp(records,actual,sizeof actual);
}
bool marvel_stage01_shared_settings_materialize(const MarvelProductSettingsProjection *p,
    const MarvelSharedSettingsOps *ops,LvlSettings *out)
{
    if(!p||!ops||!ops->ctx||!ops->owns_reached_consumers||!out||
       !marvel_stage01_shared_settings_matches(p->original,p->records,p->count)||
       !ops->owns_reached_consumers(ops->ctx,p))return false;
    /* Deliberate non-default poison in unbound legacy bytes; no native
     * consumer may read them. Actual provider covers exact reached
     * accesses and source-specific consumers before returning success. */
    LvlSettings s;memset(&s,0xFF,sizeof s);
    for(size_t i=0;i<p->count;++i)
        memcpy((uint8_t*)&s+p->records[i].native_offset,p->records[i].value,p->records[i].byte_count);
    if(!ops->owns_reached_consumers(ops->ctx,p))return false;
    *out=s;return true;
}

bool marvel_stage01_combined_settings_match(const MarvelProductLevelView *v,MarvelCookedBytes game,
    MarvelCookedBytes engine,MarvelProductCombinedSettings *out)
{
    if(!v||!v->trailer||!v->settings||!out||v->trailer->setting_count!=92||
       !marvel_product_level_match_source_stamp(v,MARVEL_PRODUCT_SOURCE_GAME_SETTINGS,game.data,game.size)||
       !marvel_product_level_match_source_stamp(v,MARVEL_PRODUCT_SOURCE_ENGINE_SETTINGS,engine.data,engine.size)||
       !marvel_stage01_shared_settings_matches(game,v->settings,76)||
       !marvel_stage01_engine_shared_settings_matches(engine,v->settings+76,16))return false;
    *out=(MarvelProductCombinedSettings){.game=game,.engine=engine,.records=v->settings,.count=92,.profile=v};
    return true;
}
bool marvel_stage01_combined_settings_materialize(const MarvelProductCombinedSettings *p,
    const MarvelCombinedSettingsOps *ops,LvlSettings *out)
{
    MarvelProductCombinedSettings actual;
    if(!p||!ops||!ops->ctx||!ops->owns_reached_consumers||!out||
       !marvel_stage01_combined_settings_match(p->profile,p->game,p->engine,&actual)||
       p->records!=actual.records||p->count!=actual.count||
       !ops->owns_reached_consumers(ops->ctx,&actual))return false;
    LvlSettings s;memset(&s,0xFF,sizeof s); /* deliberate unavailable legacy bytes, no defaults */
    for(size_t i=0;i<actual.count;++i)
        memcpy((uint8_t*)&s+actual.records[i].native_offset,actual.records[i].value,actual.records[i].byte_count);
    if(!ops->owns_reached_consumers(ops->ctx,&actual))return false;
    *out=s;return true;
}
