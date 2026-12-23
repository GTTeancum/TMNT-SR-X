#include "cooked_stage01_character_info.h"
#include <string.h>
typedef enum Wire {
    FLAG,STR,I32,U8,F1,F2,F3,ATTACK,ANIM,SOUND,DLC,PALETTE,DAMAGE,CHARACTER,
    SWAP,SPEED, L_ATTACK,L_CUSTOM,L_MOVE
} Wire;
typedef struct Field { const char *name; Wire type; } Field;
#define F(name,t) {#name,t}
#define END {NULL,FLAG}
static const Field character_info[]={
    F(ActivateTeamOnParry,FLAG),
    F(ActorTemplate,STR),
    F(AirAttack,ATTACK),
    F(AirAttackBounceAnimation,ANIM),
    F(AirAttackCanBounceOnHit,FLAG),
    F(AirAttackGroundImpactFXPath,STR),
    F(AirGrabAbortAnim,ANIM),
    F(AirGrabAnim,ANIM),
    F(AirGrabAnticAnim,ANIM),
    F(AirGrabGravityFactor,F1),
    F(AirGrabMinimumAnimationDuration,F1),
    F(AirGrabRecovery,F1),
    F(AirThrowAttack,ATTACK),
    F(AmmoDepletedSound,SOUND),
    F(AmmoRefillSound,SOUND),
    F(AnimationSetPath,STR),
    F(Attack,L_ATTACK),
    F(AttackFinisher,ATTACK),
    F(AttackRising,ATTACK),
    F(BlockEndAnim,ANIM),
    F(BlockLoopAnim,ANIM),
    F(BlockStartAnim,ANIM),
    F(CanAirGrab,FLAG),
    F(CanAirThrowWhileInAir,FLAG),
    F(CanDoubleJump,FLAG),
    F(CanGrab,FLAG),
    F(CanSpamPowerAttack,FLAG),
    F(CharacterCustomSwap,L_CUSTOM),
    F(ChargeAttackSoundLoop,SOUND),
    F(ChargedAttackSound,SOUND),
    F(ComboFinisherSound,SOUND),
    F(ComboStringReachedSound,SOUND),
    F(DefaultStatusEffectLinkOffset,F3),
    F(Defense,I32),
    F(Disabled,FLAG),
    F(DLCRequirement,DLC),
    F(DodgeAnim,ANIM),
    F(DodgeTackleAttack,ATTACK),
    F(DoubleJumpImpulse,F1),
    F(EnemyDefeatedSound,SOUND),
    F(EnergyBarDepletedSound,SOUND),
    F(EnergyBarFullSoundL1,SOUND),
    F(EnergyBarFullSoundL2,SOUND),
    F(EnergyBarFullSoundL3,SOUND),
    F(EnergyRecoverSound,SOUND),
    F(FallInHoleSound,SOUND),
    F(Flying,FLAG),
    F(FullAmmoCooldown,F1),
    F(FullName,STR),
    F(GrabAbortAnim,ANIM),
    F(GrabAnim,ANIM),
    F(GrabAnticAnim,ANIM),
    F(GrabEneryCost,I32),
    F(GrabRecovery,F1),
    F(HasAirAttackGroundImpact,FLAG),
    F(HasAirThrowGroundImpact,FLAG),
    F(HealSound,SOUND),
    F(HeavyAttackStartChargingHoldDuration,F1),
    F(HeavySwingAttack,ATTACK),
    F(HeavySwingAttackFullyCharged,ATTACK),
    F(HeavySwingAutoAttackWhenCharged,FLAG),
    F(HeavySwingFullyChargedAutoAttackReleaseDelay,F1),
    F(HeavySwingFullyChargedHoldDuration,F1),
    F(HeroSwapEnterSound,SOUND),
    F(HeroSwapExitSound,SOUND),
    F(HeroSwapPartnerKOSound,SOUND),
    F(IdleAnimation,ANIM),
    F(InAirSwapAction,SWAP),
    F(InfiniteEnergyEndSound,SOUND),
    F(InfiniteEnergyLoopSound,SOUND),
    F(InfiniteEnergyStartSound,SOUND),
    F(InternalName,STR),
    F(KnockdownSound,SOUND),
    F(KOInactiveSound,SOUND),
    F(KOSound,SOUND),
    F(LandAnimation,ANIM),
    F(LevelIntroSound,SOUND),
    F(ListPriority,U8),
    F(MaxAmmo,I32),
    F(MoveList,L_MOVE),
    F(OnGroundSwapAction,SWAP),
    F(ParryAnim,ANIM),
    F(ParryAttack,L_ATTACK),
    F(ParryDamageType,DAMAGE),
    F(ParrySound,SOUND),
    F(PlayerIDOffset,F2),
    F(PowerAttack,L_ATTACK),
    F(PowerAttackSound,SOUND),
    F(PowerThrowAttack,ATTACK),
    F(RankRewardPalette,PALETTE),
    F(ReviveInactiveSound,SOUND),
    F(ReviveSound,SOUND),
    F(RunAcceleration,F1),
    F(RunAnimation,ANIM),
    F(RunSpeed,F1),
    F(RunStartAnimation,ANIM),
    F(SelectCharacterSound,SOUND),
    F(ShortName,STR),
    F(SingleAmmoCooldown,F1),
    F(SpawnSound,SOUND),
    F(SpecialAttack,ATTACK),
    F(SpecialAttackMoveAcceleration,F1),
    F(SpecialAttackMoveSpeed,F1),
    F(SpecialAttackMoveSpeedOnlyOnInput,FLAG),
    F(SpecialAttackSound,SOUND),
    F(SprintPassiveAttack,ATTACK),
    F(SprintStopAnimation,ANIM),
    F(StaggerDuration,F1),
    F(Stats,I32),
    F(SwingingKickAttack,ATTACK),
    F(TackleAttack,ATTACK),
    F(TeamHelpAttackAction,SWAP),
    F(TeamHelpAttackInAirAction,SWAP),
    F(TeamHelpDefenseAction,SWAP),
    F(TeamHelpLauncherAction,SWAP),
    F(TeamHelpPowerAttackAction,SWAP),
    F(TeamHelpSpecialAttackAction,SWAP),
    F(TeamHelpTeamSpecialAction,SWAP),
    F(TeamLauncherAttack,ATTACK),
    F(TeamSpecialActivationVOSound,SOUND),
    F(ThrowAttack,ATTACK),
    F(UnlockCondition,STR),
    F(VictorySound,SOUND),
    F(WalkAcceleration,F1),
    F(WalkAnimation,ANIM),
    F(WalkEndAnimation,ANIM),
    F(WalkSpeed,F1),
    F(WalkStartAnimation,ANIM),
    F(WebPullGeneralHitTargetSound,SOUND),
    F(WebPullGrabEndSound,SOUND),
    F(WebPullGrabLoopSound,SOUND),
    F(WebPullGrabStartSound,SOUND),
    F(WebPullMissedSound,SOUND),
    F(WebPullShootSound,SOUND),
    F(WebPullTargetDeflectedSound,SOUND),
    F(WebPullTargetGrazedSound,SOUND),
    F(WebPullTugAnim,ANIM),
    F(WebSwingAnim,ANIM),
    F(WebSwingEndSound,SOUND),
    F(WebSwinging,FLAG),
    F(WebSwingKickEndSound,SOUND),
    F(WebSwingKickStartSound,SOUND),
    F(WebSwingKickSwingLoopSound,SOUND),
    F(WebSwingStartSound,SOUND),
    F(WebSwingSwingLoopSound,SOUND),
    END
};
static const Field attack[] = {F(AttackID,ATTACK),END};
static const Field custom[] = {F(Sound,SOUND),F(SwapTo,CHARACTER),END};
static const Field move[] = {F(Button,STR), F(ExtraInfo,STR), F(Name,STR),END};
static const Field swap[] = {
    F(ActionStartSpeed,SPEED),F(Delay,F1),F(EnergyCost,I32),F(GrabFollowUpAction,I32),
    F(GrabFollowUpDelay,F1),F(InFlight,FLAG),F(Offset,F3),F(RelativeTo,I32),
    F(RequiresTarget,FLAG),F(State,I32),END
};

typedef struct Sink {
    MarvelCookedRoleFieldFn fn;
    void *ctx;
    const char *parent;
    size_t index;
} Sink;
static bool tag(MarvelCookedReader *r,const char *name,MarvelCookedBytes *out)
{
    MarvelCookedBytes t;
    if (!marvel_cooked_string(r,&t) || !marvel_cooked_string_equals(t,name)) return false;
    if (out) *out=t;
    return true;
}
static bool fields(MarvelCookedReader *,const Sink *,const char *,const Field *);

static bool field(MarvelCookedReader *r,const Sink *s,const char *owner,const Field *d)
{
    MarvelCookedRoleField f={.owner=owner,.name=d->name,.width=1};
    const char *wrapper=NULL;
    if (s->parent) {
        f.depth=1; f.list[0]=s->parent; f.index[0]=s->index;
    }
    switch (d->type) {
    case L_ATTACK: case L_CUSTOM: case L_MOVE: {
        const char *item=d->type==L_ATTACK?"CharacterAttackInfo":
            d->type==L_CUSTOM?"CustomHeroSwapSound":"MoveListInfo";
        const char *type=d->type==L_ATTACK?"ParisSerializer.CharacterAttackInfoReadWriter":
            d->type==L_CUSTOM?"ParisSerializer.CustomHeroSwapSoundReadWriter":"ParisSerializer.MoveListInfoReadWriter";
        const Field *schema=d->type==L_ATTACK?attack:d->type==L_CUSTOM?custom:move;
        int32_t n;
        if (s->parent || !marvel_cooked_i32(r,&n) || n<0 ||
            (size_t)n>(r->bytes.size-r->at)/2) return false;
        f.kind=MARVEL_ROLE_LIST_COUNT; f.value.count=(size_t)n;
        if (!s->fn(s->ctx,&f)) return false;
        Sink child={s->fn,s->ctx,d->name,0};
        for (size_t i=0;i<(size_t)n;++i) {
            child.index=i;
            if (!tag(r,type,NULL) || !fields(r,&child,item,schema)) return false;
        }
        return true;
    }
    case SWAP: {
        if (s->parent || !tag(r,"ParisSerializer.SwapActionSettingsReadWriter",&f.wire_type)) return false;
        f.kind=MARVEL_ROLE_NESTED_OBJECT;
        if (!s->fn(s->ctx,&f)) return false;
        const Sink nested={s->fn,s->ctx,d->name,0};
        return fields(r,&nested,"SwapActionSettings",swap);
    }
    case FLAG:
        f.kind=MARVEL_ROLE_BOOL;
        if (!marvel_cooked_flag(r,&f.value.flag)) return false;
        break;
    case I32:
        f.kind=MARVEL_ROLE_I32;
        if (!marvel_cooked_i32(r,&f.value.intv[0])) return false;
        break;
    case U8: {
        MarvelCookedBytes byte;
        f.kind=MARVEL_ROLE_I32;
        if (!marvel_cooked_read_bytes(r,1,&byte)) return false;
        f.value.intv[0]=byte.data[0];
        break;
    }
    case SPEED:
        wrapper="Paris.Engine.Data.SpeedOnAxisReadWriter";
        /* Source SpeedOnAxisReadWriter.Read, three f32 in source order. */
        f.width=3; f.kind=MARVEL_ROLE_F32;
        if (!tag(r,wrapper,&f.wire_type)) return false;
        for (size_t i=0;i<f.width;++i) if (!marvel_cooked_f32(r,&f.value.floatv[i])) return false;
        break;
    case F1:case F2:case F3:
        f.kind=MARVEL_ROLE_F32; f.width=1+(size_t)(d->type-F1);
        for (size_t i=0;i<f.width;++i) if (!marvel_cooked_f32(r,&f.value.floatv[i])) return false;
        break;
    case ATTACK:
        f.kind=MARVEL_ROLE_GUID; f.width=2;
        if (!tag(r,"ParisSerializer.AttackIDReadWriter",&f.wire_type) ||
            !marvel_cooked_guid(r,&f.value.guid[0]) || !marvel_cooked_guid(r,&f.value.guid[1])) return false;
        break;
    case DAMAGE:
        f.width=2;wrapper="ParisSerializer.DamageTypeIDReadWriter";goto text;
    case ANIM:wrapper="ParisSerializer.AnimationIDReadWriter";goto text;
    case SOUND:wrapper="ParisSerializer.SoundIDReadWriter";goto text;
    case DLC:wrapper="ParisSerializer.DLCIdReadWriter";goto text;
    case PALETTE:wrapper="ParisSerializer.CharacterPaletteIDReadWriter";goto text;
    case CHARACTER:wrapper="ParisSerializer.CharacterIDReadWriter";goto text;
    case STR:
    text:
        f.kind=MARVEL_ROLE_STRING;
        if (wrapper && !tag(r,wrapper,&f.wire_type)) return false;
        for (size_t i=0;i<f.width;++i) if (!marvel_cooked_string(r,&f.value.text[i])) return false;
        break;
    default:return false;
    }
    return s->fn(s->ctx,&f);
}
static bool fields(MarvelCookedReader *r,const Sink *s,const char *owner,const Field *schema)
{
    for (const Field *d=schema;d->name;++d)
        if (!field(r,s,owner,d)) return false;
    return true;
}
bool marvel_cooked_character_info_read(MarvelCookedBytes bytes,MarvelCookedRoleFieldFn fn,void *ctx)
{
    if (!bytes.data || !fn) return false;
    MarvelCookedReader r={.bytes=bytes};
    const Sink s={fn,ctx,NULL,0};
    return tag(&r,"ParisSerializer.CharacterInfoReadWriter",NULL) &&
        fields(&r,&s,"CharacterInfo",character_info) && r.at==bytes.size;
}
