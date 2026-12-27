#include "cooked_stage01_roles.h"

#include <string.h>

typedef enum Wire {
    FLAG,I1,I4,F1,F2,F3,RGBA,STR,GUID, ANIM,SOUND,GROUP,D_ATTACK,ATTACK,
    ENEMY_ATTACK,ATTACK_GROUP,ATTACK_STATE,KO_ID,SPAWN_SEQUENCE,
    ANIM_TEXTURE,D_ENEMY_ATTACK,CUBE_ID,D_PROJECTILE_ATTACK,
    PAIR_LIST, ATTACK_SETTINGS_LIST, ATTACK_REF_LIST, SEQUENCE_LIST,
    END_BLOCK_LIST,WAVE_LIST,WAYPOINT_LIST,MP_INT_LIST,MP_FLOAT_LIST,
    CURVE_KEYS_LIST,FLOAT_LIST,HANDLE_LIST,PARTICLE_DEFS_LIST,BOSS_SUMMON_LIST,ATTACK_SETTINGS_OBJECT,PARIS_CURVE_OBJECT,ROOM_EXIT_STEP_LIST,ROCKET_GRENADE_LIST
} Wire;

typedef struct Field { const char *name; Wire wire; } Field;
typedef struct Sink {
    MarvelCookedRoleFieldFn fun;
    void *ctx;
    const char *list[2];
    size_t index[2], depth;
} Sink;

#define FLD(name,wire) {#name, wire}
#define END {NULL, FLAG}

static const Field animated[] = {
    FLD(AnimationColor,RGBA), FLD(AnimationSet,STR), FLD(AnimatorOrientation,I1),
    FLD(AudibilityZone,I4), FLD(EnableAnimationMessagesOnStart,FLAG),
    FLD(FaceRightOnStart,FLAG), FLD(ReenableAnimationMessagesOnPlayAnimation,FLAG), END
};
static const Field actor[] = {
    FLD(CollisionBox,I4), FLD(CollisionCameraBoundsOffsetHorizontal,I1),
    FLD(CollisionCameraBoundsOffsetVertical,I1), END
};
static const Field character[] = {
    FLD(ApplyPushbackOnKO,FLAG), FLD(BlobAnimation,ANIM), FLD(BlockSound,SOUND),
    FLD(BounceSound,SOUND), FLD(CanBeGrabbed,FLAG), FLD(CanCollideWithCamera,FLAG),
    FLD(CanKnockdown,FLAG), FLD(DeathFXInheritFlip,FLAG), FLD(DeathFXPath,STR),
    FLD(DeathSound,SOUND), FLD(DownAnim,ANIM), FLD(EnableHealthRegen,FLAG),
    FLD(EquipmentAnimationPairs,PAIR_LIST), FLD(EquipmentAnimationSet,STR),
    FLD(FlashOnHurt,FLAG), FLD(GetUpAnim,ANIM), FLD(GrabVictimOffset,F2),
    FLD(GroundHorizontalBounce,F2), FLD(GroundVerticalBounce,F2),
    FLD(HasPermanentArmor,FLAG), FLD(HasShadow,FLAG), FLD(HealthRegenAmount,I1),
    FLD(HealthRegenFXPath,STR), FLD(HealthRegenFXPositionOffset,F3),
    FLD(HealthRegenInterval,F1), FLD(HealthRegenRadius,F1), FLD(HitArmoredSound,SOUND),
    FLD(HitstunAnim,ANIM), FLD(HitstunFlyingAnim,ANIM), FLD(HurtDurationFactor,F1),
    FLD(HurtSound,SOUND), FLD(IdleAnim,ANIM), FLD(JumpAnticAnim,ANIM),
    FLD(JumpApexAnim,ANIM), FLD(JumpDownAnim,ANIM),
    FLD(JumpDownPlayWhenFallingIdle,FLAG), FLD(JumpDownPlayWhenFallingRunning,FLAG),
    FLD(JumpDownPlayWhenFallingWalking,FLAG), FLD(JumpUpAnim,ANIM),
    FLD(KnockdownAscendingAnim,ANIM), FLD(KnockdownBounceAnim,ANIM),
    FLD(KnockdownDescendingAnim,ANIM), FLD(KnockdownGrantInvulnerability,FLAG),
    FLD(KnockdownImpulseScale,F1), FLD(KnockdownPostRecoveryIgnoreDuration,F1),
    FLD(KnockdownSound,SOUND), FLD(KnockdownThreshold,I1), FLD(KOAnim,ANIM),
    FLD(LandAnim,ANIM), FLD(MaxHP,I1), FLD(ParrySound,SOUND),
    FLD(PreDeathDuration,F1), FLD(PreDeathFXInheritFlip,FLAG), FLD(PreDeathFXPath,STR),
    FLD(PushbackSpeedFactor,F1), FLD(RegenFlashFxCustomColor,RGBA),
    FLD(ReinforcementBrokenSound,SOUND), FLD(RunAcceleration,F1), FLD(RunAnim,ANIM),
    FLD(RunSpeed,F1), FLD(ShaderPaletteIndex,I1), FLD(ShadowType,I1),
    FLD(ShakeOnHurt,FLAG), FLD(ShakeOnParry,FLAG), FLD(SlowFlashFxCustomColor,RGBA),
    FLD(StaggerAnim,ANIM), FLD(StaggerFlashFxCustomColor,RGBA), FLD(StaggerVFXPath,STR),
    FLD(ThrownBounceHorizontalBounce,F2), FLD(ThrownBounceVerticalBounce,F2),
    FLD(TossedScalePivotOffset,F2), FLD(TurnAnim,ANIM), FLD(VulnerabilityBoxDepth,F2),
    FLD(WalkAcceleration,F1), FLD(WalkSpeed,F1), END
};
/* Owned PlayerReadWriter #677, immediately after Character's inline payload. */
static const Field player[] = {
    FLD(CanInterruptSpecialAttackAfterHit,FLAG), FLD(PassiveAbilityAttackSound,SOUND),
    FLD(PassiveAbilityCustomFlashColor,RGBA), FLD(PassiveAbilityCustomFlashFadeInDuration,F1),
    FLD(PassiveAbilityCustomFlashFadeOutDuration,F1), FLD(PassiveAbilityCustomFlashOpacityStepCount,I1),
    FLD(PassiveAbilityExpiredSound,SOUND), FLD(PassiveAbilityStartSound,SOUND),
    FLD(UsePassiveOnFirstMeleeAttack,FLAG), END
};
/* NovaReadWriter #89, WebUsingPlayerReadWriter #683 and
 * SpidermanReadWriter #695 call the shared Player reader inline. The
 * concrete tails below preserve the original typed Read/setter order.
 * Nova's list contains CharacterAttackInfo with nested AttackID.
 * WebSwingKickAmountLimit is BinaryReader.ReadSingle here (do not
 * substitute the differently typed root GameSettings property). */
static const Field nova[] = {
    FLD(NovaForceAttacks,ATTACK_REF_LIST), FLD(NovaForceDuration,F1), END
};
static const Field web_using_player[] = {
    FLD(WebPullCanActivate,FLAG),
    FLD(WebPullCapturedAttack,ATTACK),
    FLD(WebPullGrazedAttack,ATTACK),
    FLD(WebPullRopeAnchor,STR),
    FLD(WebPullRopeAnimationSetPath,STR),
    FLD(WebPullRopeTipGrazedAnimation,ANIM),
    FLD(WebPullRopeTipIdleAnimation,ANIM),
    FLD(WebSwingAnchorOffset,F3),
    FLD(WebSwingAnchorOffsetVisual,F3),
    FLD(WebSwingAngleAccelDegrees,F1),
    FLD(WebSwingAngleMaxSpeedDegrees,F1),
    FLD(WebSwingAngleStartSpeedDegrees,F1),
    FLD(WebSwingAutoInputEnabled,FLAG),
    FLD(WebSwingAutoInputMinimumFallTime,F1),
    FLD(WebSwingCanLeanWithController,FLAG),
    FLD(WebSwingDeceleration,F1),
    FLD(WebSwingDistanceAccel,F1),
    FLD(WebSwingDistanceMaxSpeed,F1),
    FLD(WebSwingDistanceStartSpeed,F1),
    FLD(WebSwingDoubleTapFallTimeLimit,F1),
    FLD(WebSwingEndDistanceFromAnchor,F1),
    FLD(WebSwingHitWallAutoInputCoooldown,F1),
    FLD(WebSwingHitWallSpeedX,F1),
    FLD(WebSwingInputBackInputBackBufferDuration,F1),
    FLD(WebSwingInterruptStateCooldown,F1),
    FLD(WebSwingKeepSpeedZWhenMovingTowardStart,FLAG),
    FLD(WebSwingKickAmountLimit,F1),
    FLD(WebSwingKickAnchorOffsetVisual,F3),
    FLD(WebSwingKickAngleAccelDegrees,F1),
    FLD(WebSwingKickAngleMaxSpeedDegrees,F1),
    FLD(WebSwingKickAngleStartSpeedDegrees,F1),
    FLD(WebSwingKickEndDistanceFromAnchor,F1),
    FLD(WebSwingKickFlyingStartHeightFromGround,I1),
    FLD(WebSwingKickFlyingThresholdFalling,I1),
    FLD(WebSwingKickFlyingThresholdRising,I1),
    FLD(WebSwingKickGroundStartHeightFromGround,I1),
    FLD(WebSwingKickReleaseSpeedZ,F1),
    FLD(WebSwingKickRepeatCooldown,F1),
    FLD(WebSwingLeanSpeedMultiplier,F1),
    FLD(WebSwingMaxHeightFromGroundToStart,F1),
    FLD(WebSwingMaximumFallSpeedZToStart,F1),
    FLD(WebSwingMinimumDistanceFromTopToStart,F1),
    FLD(WebSwingPostStateCooldown,F1),
    FLD(WebSwingPreSwingAdjustTime,F1),
    FLD(WebSwingPreventAutoInputAfterSwingEnded,FLAG),
    FLD(WebSwingReleaseSpeedZ,F1),
    FLD(WebSwingRenderDebug,FLAG),
    FLD(WebSwingReverseHeight,F1),
    FLD(WebSwingSpeedFactor,F1),
    FLD(WebSwingSpeedRatioMax,F1),
    FLD(WebSwingSpeedRatioMin,F1),
    FLD(WebSwingStartHeightFromGround,F1),
    FLD(WebSwingTimeWindowToSwingAgain,F1),
    FLD(WebSwingTurnAroundThresholdAngleDegrees,F1),
    FLD(WebSwingTurnAroundThresholdX,F1),
    END
};
static const Field spiderman[] = {
    FLD(AchievementComboRequirement,I1),
    FLD(ConvertDodgedProjectilesToPassive,FLAG),
    FLD(WebPullDeliveredAttack,ATTACK), END
};
/* Verified plain AttackID tags for this supported cooked subtype shape.
 * Other dynamic tag variants are not silently skipped or coerced. */
static const Field cosmic_ghost_rider[] = {
    FLD(PassiveExtraAmmo,I1), FLD(SpecialOutscreenPosOffset,I1),
    FLD(TackleFireTrailCount,I1), FLD(TackleFireTrailDelay,F1),
    FLD(TackleFireTrailEnergyCost,I1), FLD(TeamSwapPowerAttackHoldDuration,F1),
    FLD(WebPullBackSpeed,I1), FLD(WebPullCanActivate,FLAG),
    FLD(WebPullCapturedAttack,ATTACK), FLD(WebPullDeliveredAttack,ATTACK),
    FLD(WebPullGrazedAttack,ATTACK), FLD(WebPullMaxLength,I1),
    FLD(WebPullRopeAnchor,STR), FLD(WebPullRopeAnimationSetPath,STR),
    FLD(WebPullRopeTipGrazedAnimation,ANIM), FLD(WebPullRopeTipIdleAnimation,ANIM), END
};
static const Field npc[] = {
    FLD(FallInHoleSound,SOUND), FLD(IsTriggeredObjectAddedToWave,FLAG),
    FLD(PickupToDropHandle,GUID), FLD(SnapRewardOffset,F3), FLD(SnapRewardToLocation,FLAG),
    FLD(TriggerEventSupport,I1), FLD(TriggerHandle,GUID), END
};
static const Field enemy[] = {
    FLD(ActionInterruptCooldown,F3), FLD(AlwaysFaceTargetDist,F1), FLD(AttackCooldown,F3),
    FLD(AttackCooldownInitial,F3), FLD(AttackQuickRangedCheckInterval,F3),
    FLD(AttackReachExtensionX,F1), FLD(AttackSelectionDelay,F2), FLD(BlockAnim,ANIM),
    FLD(BlockAnimFlying,ANIM), FLD(BlockDuration,F1), FLD(BlockIncoming,F1),
    FLD(BlockIncomingEvenIfUnblockable,FLAG), FLD(BlockNextProjectile,F1),
    FLD(BlockPreventive,F1), FLD(BlockPreventiveMaxDistance,I1), FLD(BlockPreventiveTimer,F1),
    FLD(BodyAttack,D_ATTACK), FLD(BounceBackOnSprintCollisionWithCamera,FLAG),
    FLD(BurnDetonationAttackID,D_ATTACK), FLD(BurnDetonationDamageRadius,F1),
    FLD(BurnDetonationTime,F1), FLD(BurnRecoveryTime,F1), FLD(CanKnockdownBounce,FLAG),
    FLD(CanKnockdownOnKO,FLAG), FLD(CanSwitchFlyingToTarget,FLAG), FLD(ChargeMaxAngle,F1),
    FLD(ChargeMinimumDistance,F1), FLD(ChargeStopDelay,F1), FLD(CloseFrontReadyDist,F1),
    FLD(DamageElementalResistance,I1), FLD(DamageElementalWeakness,I1),
    FLD(DeathExplosionAnimation,ANIM), FLD(DeathExplosionArmedByMelee,FLAG),
    FLD(DeathExplosionArmedByProximitySelfDestruct,FLAG), FLD(DeathExplosionAttack,D_ATTACK),
    FLD(DeathExplosionAttackUseBodyAttackBox,FLAG), FLD(DeathExplosionAttackUseInstantRadiusCheck,FLAG),
    FLD(DeathExplosionDamageRadius,F1), FLD(DefaultMinimumCombatReach,F1),
    FLD(DefaultStatusEffectLinkOffset,F3), FLD(DistanceCheckTime,F2), FLD(DiveAttackVerticalMaxSpeed,F1),
    FLD(FasterEnemiesArcadeModifierSpeedFactor,F1), FLD(FlyingRecoverDelay,F2),
    FLD(FlyLimitedByCamBlockSettings,FLAG), FLD(GetUpDelay,F1), FLD(GrabAllowsButtonReaction,FLAG),
    FLD(GrabMultiHitAttack,D_ATTACK), FLD(GrabReactionPushAwayAnim,ANIM), FLD(GrudgeAttackCooldown,F1),
    FLD(GrudgeHitCountNormal,MP_INT_LIST), FLD(GrudgeRememberDurationNormal,MP_FLOAT_LIST),
    FLD(HeldAnim,ANIM), FLD(IdleAnimFlying,ANIM), FLD(IsFlyingType,FLAG),
    FLD(KOFallImpulseZ,F1), FLD(KOKnockdownDefault,KO_ID), FLD(MaxBlockCounterDelay,F1),
    FLD(MeleeAttacks,ATTACK_SETTINGS_LIST), FLD(ProximitySelfDestructDetectionDelay,F1),
    FLD(ProximitySelfDestructDetectionRadius,F1), FLD(ProximitySelfDestructEnabled,FLAG),
    FLD(RangeAttackMinimumDistance,I1), FLD(RangedAttacks,ATTACK_SETTINGS_LIST),
    FLD(ReactionCooldown,F1), FLD(ReinforcedArmorStartActive,FLAG), FLD(ReinforcedArmorStartMaxHP,I1),
    FLD(ReinforcedArmorStartRepairDamageThreshold,I1), FLD(ReinforcedArmorStartRepairTimeLimit,F1),
    FLD(RoamingDuringAttackTime,F2), FLD(RoamingIdleTime,F2), FLD(RoamingMinimumWalkTime,F2),
    FLD(RunAnimFlying,ANIM), FLD(ScoreReward,I1), FLD(ScoreRewardType,I1), FLD(ShieldBlock,I1),
    FLD(SpawnerHandle,GUID), FLD(SpawnSequenceAttackID,ENEMY_ATTACK),
    FLD(SpawnSequenceAttackIgnoreMoveToStart,FLAG), FLD(SpawnSequenceAttackUseEnemyAttackDirection,FLAG),
    FLD(SpawnSequenceCustomAnimation,ANIM), FLD(SpawnSequences,SEQUENCE_LIST),
    FLD(SprintCameraCollisionHorizontalBounce,F2), FLD(SprintCameraCollisionVerticalBounce,F2),
    FLD(StaggerDuration,F1), FLD(StaggerVFXOffset,F3), FLD(StartFlying,FLAG),
    FLD(StrafeAttackMoveSpeed,F1), FLD(StrafeAttackProjectileSpawnByAnimationMessage,FLAG),
    FLD(StrafeAttackProjectileSpawnDelay,F1), FLD(StrafeAttackRememberDuration,F1),
    FLD(StrafeMaxDuration,F1), FLD(SwitchFlyingToTargetDelay,F2),
    FLD(SwitchFlyingToTargetDelayInitial,F2), FLD(ThrowAttack,D_ATTACK), FLD(ThrownAnim,ANIM),
    FLD(ThrownDisplacement,F3), FLD(TryMeleeWhenAtRangeChance,F1), FLD(UseProjectileDirectionSettings,FLAG),
    FLD(WaitToTurnDuration,F1), FLD(WarningOffset,F2), FLD(WeightAttack,I1), FLD(WeightGrab,I1), END
};
static const Field attack_set[] = {
    FLD(AttackGroup,ATTACK_GROUP), FLD(AttackList,ATTACK_REF_LIST), FLD(Chance,I1),
    FLD(ChanceBlockCounterReaction,I1), FLD(ChanceGrudgeReaction,I1), FLD(ChancePostGrudgeReaction,I1),
    FLD(ChanceProximityReaction,I1), FLD(Cooldown,F1), FLD(DirectionDown,FLAG),
    FLD(DirectionStraight,FLAG), FLD(DirectionUp,FLAG), FLD(EnemyAttackState,ATTACK_STATE),
    FLD(ExtraChancePrioritized,I1), FLD(HasLimitedReachProjectile,FLAG), FLD(HPRequirements,F2),
    FLD(ID,GUID), FLD(MinDistance,F1), FLD(PostRecoveryMovementDelay,F1), FLD(PrioritizeDelay,F1),
    FLD(RequireCombatSlot,FLAG), FLD(RequireFlight,FLAG), FLD(RequireGround,FLAG),
    FLD(RequireMoveToRangeDistance,FLAG), FLD(RequiresMoveToSpecificSpot,FLAG), END
};
static const Field attack_info[] = {FLD(AttackID,ATTACK), END};
static const Field sequence_info[] = {FLD(Sequence,SPAWN_SEQUENCE), END};
static const Field pair[] = {FLD(StringA,STR), FLD(StringB,STR), END};
static const Field mpi[] = {FLD(Values,I1), END};
static const Field mpf[] = {FLD(Values,F1), END};
static const Field cutscene[] = {
    FLD(BlockWaveCompletion,FLAG), FLD(CanSendCutsceneLock,FLAG), FLD(CutscenePath,STR),
    FLD(FadeOutMusicOnStart,FLAG), FLD(HideTheBodies,FLAG), FLD(HostSendCutsceneEnd,FLAG),
    FLD(IsBossIntroCutscene,FLAG), FLD(IsPausingPlayerKO,FLAG), FLD(RenderedAsOverlay,FLAG),
    FLD(TakeoverCamera,FLAG), END
};
static const Field camblock[] = {
    FLD(CameoToFreeHandle,GUID), FLD(DelayStart,F1), FLD(EndOfBlockActivation,END_BLOCK_LIST),
    FLD(HasSurvivalBoss,FLAG), FLD(InstanceZone,I4), FLD(IsManagedManually,FLAG),
    FLD(MaxFlightDelay,F1), FLD(MaxInFlight,I1), FLD(MinFlightDelay,F1),
    FLD(NeverUnlockCamera,FLAG), FLD(TriggerPoint,I1), FLD(WanderScreenOffsetPositionBottom,F1),
    FLD(WanderScreenOffsetPositionMiddle,F1), FLD(WanderScreenOffsetPositionTop,F1),
    FLD(Waves,WAVE_LIST), END
};
static const Field end_block[] = {FLD(Group,GROUP), FLD(StartActive,FLAG), END};
static const Field wave[] = {
    FLD(AvailableDifficulty,I1), FLD(DelayToNextWave,F1), FLD(EnemyThresholdToNextWave,I1),
    FLD(Group,GROUP), FLD(StartActive,FLAG), END
};
static const Field camera[] = {
    FLD(PermitCameraBoundCollisions,FLAG), FLD(ScreenYNavigatableEstateFromBottom,F1), END
};
static const Field waypoint_container[] = {FLD(AllowGoIndicator,FLAG), FLD(Waypoints,WAYPOINT_LIST), END};
static const Field waypoint[] = {FLD(Position,F2), FLD(Tolerance,F1), END};

static const Field basic_animated[] = {
    FLD(Animation,ANIM), FLD(AnimationColor,RGBA), FLD(AnimationSet,STR),
    FLD(AnimationTexture,ANIM_TEXTURE), FLD(AnimatorOrientation,I1), FLD(HorizontalFlip,FLAG),
    FLD(InitialFrame,I1), FLD(ParallaxSpeed,F2), FLD(Rotation,F1), FLD(ShaderPaletteIndex,I1),
    FLD(StartVisible,FLAG), FLD(Translucent,FLAG), FLD(TriggeredColor,RGBA),
    FLD(UseRandomFrame,FLAG), FLD(VerticalFlip,FLAG), END
};
static const Field basic_shadow[] = {
    FLD(BlobAnimation,ANIM), FLD(ShadowDetectionZone,I4), FLD(ShadowEnabled,FLAG),
    FLD(ShadowFloorHeightOverride,F1), END
};
static const Field curve_object[] = {
    FLD(Curve,PARIS_CURVE_OBJECT), FLD(EndOffset,F1), FLD(PathInZ,FLAG), END
};
static const Field paris_curve[] = {
    FLD(Keys,CURVE_KEYS_LIST), FLD(MaxY,F1), FLD(MinY,F1), FLD(PostLoop,I1), FLD(PreLoop,I1), END
};
static const Field curve_key[] = {
    FLD(Continuity,I1), FLD(Position,F1), FLD(TangentIn,F1), FLD(TangentOut,F1), FLD(Value,F1), END
};
static const Field breakable[] = {
    FLD(AttackEvent,I1), FLD(AttackEvent2,I1), FLD(AttackOnDeath,ATTACK),
    FLD(AttackOnDeath2,ATTACK), FLD(AttackOnDeathShoot,FLAG), FLD(AttackRadius,F1),
    FLD(AttackRadiusOffset,F3), FLD(AttackRadiusPlayer,F1), FLD(AttackTargets,I1),
    FLD(BlinkDuringDeath,FLAG), FLD(BlockWaveCompletion,FLAG), FLD(BumpAnimation,ANIM),
    FLD(BumpBlinkAwayDelay,F2), FLD(BumpBounceAngleRandomness,F2), FLD(BumpBounceCount,F2),
    FLD(BumpBounceDecelXY,F1), FLD(BumpBounceHorizontalReboundMultiplier,F3),
    FLD(BumpBounceVerticalReboundExtraFactor,F1), FLD(BumpBounceVerticalReboundMinSpeedX,F1),
    FLD(BumpBounceVerticalReboundMultiplierXY,F1), FLD(BumpBounceVerticalReboundZ,F2),
    FLD(BumpDisappearDuration,F1), FLD(BumpEnabled,FLAG), FLD(BumpLaunchImpulseXY,F1),
    FLD(BumpLaunchImpulseZ,F1), FLD(BumpZone,I4), FLD(CanOnlyBreakOnGround,FLAG),
    FLD(ColorFlashFrequency,F1), FLD(ColorFlashOnDeath,RGBA), FLD(CooldownAnimation,ANIM),
    FLD(CooldownAnimationDuration,F1), FLD(DeathAnimation,ANIM), FLD(DeathAnimationDuration,F1),
    FLD(DeathHorizontalImpulse,F2), FLD(DeathVerticalSpeed,F1), FLD(DespawnEvent,I1),
    FLD(DieOnLanding,FLAG), FLD(DisableRepulseOnX,FLAG), FLD(DisableRepulseOnY,FLAG),
    FLD(FaceHitOnDeath,FLAG), FLD(FallAnim,ANIM), FLD(HurtTintedColor,RGBA),
    FLD(IgnoreEnemyProjectile,FLAG), FLD(IsPlayfield,FLAG), FLD(LandingAnim,ANIM),
    FLD(LandingSound,SOUND), FLD(ManualAnimationOffset,F3), FLD(PickupPath,STR),
    FLD(PickupSpawnEvent,I1), FLD(PostDeathAnimation,ANIM), FLD(PostDeathAnimationDuration,F1),
    FLD(PostDeathFXInheritFlip,FLAG), FLD(PostDeathFXPath,STR), FLD(PostDeathResetToIdle,FLAG),
    FLD(PostDeathSound,SOUND), FLD(PreDeathAnimation,ANIM), FLD(PreDeathAnimationDuration,F1),
    FLD(PreDeathSound,SOUND), FLD(RemoveShadowEvent,I1), FLD(SpawnAnim,ANIM),
    FLD(SpawnerHandle,GUID), FLD(TriggerAction,I1), FLD(TriggerAnim,ANIM), FLD(UseGravity,FLAG), END
};
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* ParisSerializers BreakableSpawnerReadWriter #11: base #149 first,
 * then exactly seven authored derived properties in Read order. */
static const Field breakable_spawner[] = {
    FLD(DelayBetweenSpawns,F2), FLD(InitialSpawnDelay,F1), FLD(MaxActiveSpawns,I1),
    FLD(NeedsToBeFullyVisibleOnScreen,FLAG), FLD(SpawnAllOnce,FLAG),
    FLD(SpawnedAnim,ANIM), FLD(SpawnGroup,GROUP), END
};
#endif
static const Field rusher[] = {
    FLD(AllowKnockdownHitReaction,FLAG), FLD(AttackDelay,F1), FLD(AttackOnceAndDisappear,FLAG),
    FLD(AttackStartOffset,F1), FLD(AttackWhileMoving,FLAG), FLD(BoundsY,F2), FLD(CanGetUp,FLAG),
    FLD(CanRusherAttack,FLAG), FLD(CloseRangeAttack,D_ENEMY_ATTACK),
    FLD(CloseRangeAttackCooldown,F3), FLD(CloseRangeAttackDetectionDepth,F2),
    FLD(CloseRangeAttackDetectionWidth,F1), FLD(CooldownSpeedFactorIncrease,F1),
    FLD(CooldownSpeedFactorRange,F2), FLD(CounterAttack,D_ENEMY_ATTACK),
    FLD(CounterAttackCooldown,F3), FLD(CreatorDamageAttack,D_ATTACK),
    FLD(DamageCreatorOnKO,FLAG), FLD(DustFXOffset,F3), FLD(ExplodeAttack,D_ATTACK),
    FLD(ExplodeSound,SOUND), FLD(ExtraAttackSpeedIncrease,F1), FLD(ExtraAttackSpeedMax,F1),
    FLD(ExtraAttackSpeedStart,F1), FLD(HasSlidingKO,FLAG), FLD(HiddenWarningDelay,F1),
    FLD(ImmuneToHitReaction,FLAG), FLD(LoopSound,SOUND), FLD(RiderDropMaxCount,I1),
    FLD(RiderDropsWhileMoving,FLAG), FLD(RiderPath,STR), FLD(RiderSpawnHorizontalSpeed,F1),
    FLD(RiderSpawnOffset,F3), FLD(RiderSpawnVerticalSpeed,F1), FLD(RushAimAtPlayer,FLAG),
    FLD(RushAttack,D_ENEMY_ATTACK), FLD(RushIgnoreToken,FLAG), FLD(RushLanesY,FLOAT_LIST),
    FLD(ShowWarningAnimation,FLAG), FLD(SlidingDeceleration,F1), FLD(SlidingExplosionRadius,F1), END
};
static const Field shield[] = {
    FLD(CreatorDamageAttack,D_ATTACK), FLD(DamageCreatorOnKO,FLAG),
    FLD(StopChargingOnCollideWithPlayfield,FLAG), END
};
static const Field pickup[] = {
    FLD(ApplyToAll,FLAG), FLD(ApplyToInactivePlayer,FLAG), FLD(BlobAnimation,ANIM),
    FLD(CanFlashDuringCollect,FLAG), FLD(CanFlashDuringIdle,FLAG), FLD(CollectAnim,ANIM),
    FLD(FlashPalette,I1), FLD(HasShadow,FLAG), FLD(IdleAnim,ANIM), FLD(KillOnPickup,FLAG),
    FLD(PickupDepth,F2), FLD(PickupSound,SOUND), FLD(PickupVO,I1), FLD(PickupZone,I4),
    FLD(ShadowType,I1), FLD(SnapOffset,F3), FLD(SnapToPosition,FLAG), FLD(SpawnImpulseZ,F1),
    FLD(UseGravity,FLAG), END
};
static const Field health[] = {
    FLD(HealAmount,I1), FLD(HealAmountIfDead,I1), FLD(PlayHealVO,FLAG), END
};
static const Field energy[] = {
    FLD(EnergyAmount,I1), FLD(InfiniteEnergyDuration,F1), END
};
static const Field cube_pickup[] = {
    FLD(CubeID,CUBE_ID), END
};
static const Field cube_breakable[] = {
    FLD(AmbientSoundLoop,SOUND), END
};
static const Field trigger[] = {
    FLD(Targets,HANDLE_LIST), FLD(TriggerOnce,FLAG), FLD(Zone,I4), END
};
static const Field room_exit_step[] = {
    FLD(Action,I1), FLD(Height,I1), FLD(KeepPreviousY,FLAG), FLD(Width,I1),
    FLD(X,I1), FLD(Y,I1), END
};
static const Field room_exit[] = {
    FLD(DecelerateAutoScroll,F1), FLD(RoomExitDelay,F1), FLD(RoomExitSteps,ROOM_EXIT_STEP_LIST),
    FLD(StopAutoScroll,FLAG),
    /* The cooked writer collapses null to empty; these are decoded strings,
     * not a promise about a later live getter's nullability. */
    FLD(TargetEntrance,STR), FLD(TargetScenePath,STR), END
};
static const Field sound_trigger[] = {
    FLD(PlaySound,SOUND), FLD(TriggeredBy,STR), END
};
static const Field handle[] = {
    FLD(Index,GUID), FLD(Value,GUID), END
};
static const Field spawner[] = {
    FLD(DeactivateOnAnimationFinished,FLAG), FLD(FreezeDuration,F1), FLD(IdleAnim,ANIM),
    FLD(IdleStartingFrame,I1), FLD(ManageEnemyAnimations,FLAG), FLD(Offset,F3),
    FLD(PauseAnimatorBeforeSpawning,FLAG), FLD(PostSpawnAnim,ANIM),
    FLD(PostSpawnOverlayAnim,ANIM), FLD(ShakeDuration,F1), FLD(ShakeIntensity,F2),
    FLD(SpawnAnim,ANIM), FLD(SpawnDuration,F1), END
};
static const Field particle[] = {
    FLD(Definitions,PARTICLE_DEFS_LIST), FLD(StartWithAutoScroll,FLAG), FLD(TimeLimit,F1), END
};
static const Field particle_def[] = {
    FLD(Delay,F1), FLD(Path,STR), FLD(TimeLimit,F1), END
};

static const Field boss[] = {
    FLD(AttackPositionBottomLeft,F2), FLD(AttackPositionBottomRight,F2),
    FLD(AttackPositionTopLeft,F2), FLD(AttackPositionTopRight,F2), FLD(BlockEndAnim,ANIM),
    FLD(BlockStartAnim,ANIM), FLD(BossDeathBounceCount,I1), FLD(BossDeathBounceDecelX,F1),
    FLD(BossDeathBounceHorizontalReboundMultiplier,F3),
    FLD(BossDeathBounceVerticalReboundExtraFactor,F1),
    FLD(BossDeathBounceVerticalReboundMinSpeedX,F1),
    FLD(BossDeathBounceVerticalReboundMultiplierX,F1), FLD(BossDeathBounceVerticalReboundZ,F1),
    FLD(BossDeathCameraBoundsOffsetHorizontal,I1), FLD(BossDeathFallImpulseX,F1),
    FLD(BossDeathFallImpulseZ,F1), FLD(BossDeathShakeAmplitude,F1),
    FLD(BossDeathShakeDuration,F1), FLD(BossDeathShakeFrequency,F1),
    FLD(BossDeathStaggerStartSound,SOUND), FLD(EnragedHPRatio,F1),
    FLD(EnragedMovementSpeedFactor,F1), FLD(EnragedTriggerAttack,ATTACK_SETTINGS_OBJECT),
    FLD(GrabBreakDuration,F1), FLD(GrabBreakHPRange,F2), FLD(GrudgeHitCountEnraged,MP_INT_LIST),
    FLD(GrudgeRememberDurationEnraged,MP_FLOAT_LIST), FLD(HopDurationFar,F1),
    FLD(HopDurationNear,F1), FLD(HopIntensityFar,F1), FLD(HopIntensityNear,F1),
    FLD(HUDName,STR), FLD(InitialSummonCooldown,F2), FLD(InternalName,STR),
    FLD(IntroCutsceneObjectName,STR), FLD(KOFallAnim,ANIM), FLD(KOSound,SOUND),
    FLD(KOVOSound,SOUND), FLD(MaxHPGainPerAdditionalPlayer,I1),
    FLD(MaxReinforcedHPGainPerAdditionalPlayer,I1), FLD(MidBoss,FLAG),
    FLD(OutroCutsceneObjectName,STR), FLD(PostCreditCutsceneObjectName,STR),
    FLD(ProximityClearDelay,F1), FLD(ProximityReactionActivateDelay,F1),
    FLD(ProximityReactionZone,I4),
    FLD(ReinforcedHPRepairDamageThresholdGainPerAdditionalPlayer,I1), FLD(RunEndAnim,ANIM),
    FLD(RunStartAnim,ANIM), FLD(SummonMaxCount,I1),
    FLD(SummonMaxCountGainPerAdditionalPlayer,I1), FLD(Summons1p,BOSS_SUMMON_LIST),
    FLD(Summons2p,BOSS_SUMMON_LIST), FLD(Summons4p,BOSS_SUMMON_LIST), END
};
static const Field boss_summon[] = {
    FLD(HPRatio,F1), FLD(SpawnCooldown,F2), FLD(SpawnGroup,GROUP), FLD(SummonOnce,FLAG), END
};
static const Field beetle[] = {
    FLD(ElectroBeamDuration,F1), FLD(ElectroBeamEnterScreenSpeed,F1),
    FLD(ElectroBeamLeaveScreenAcceleration,F1), FLD(ElectroBeamLeaveScreenSpeed,F1),
    FLD(ElectroBeamMovementSpeed,F1), FLD(ElectroBeamRerouteTime,F1), END
};

/* Exact concrete original Player serializer suffixes after original
 * inherited Player or WebUsingPlayer fields, proven by serializer order. */
static const Field irn[]={FLD(PassiveDuration,F1),END};
static const Field shh[]={FLD(AchievementComboRequirement,I1),FLD(PassiveMeleeAdditionalDamage,F1),FLD(PassiveMeleeCount,I1),END};
static const Field brb[]={FLD(HammerEnergyUsagePerSecond,I1),END};
static const Field bkp[]={FLD(SonicCounterAdditionalDamage,F1),END};
static const Field phx[]={FLD(PullSpeed,F1),END};
static const Field phv[]={FLD(CosmicAbsorptionFocusBonus,I1),FLD(FollowUpPowerAttackTriggerTime,F1),END};
static const Field cap[]={FLD(MoralePassiveEnergyRegenAmount,I1),FLD(MoralePassiveTeamAssistedAdditionalDamage,F1),END};
static const Field vnm[]={FLD(AchievementComboRequirement,I1),END};
static const Field wlv[]={FLD(FeralGrabMaxStabs,I1),FLD(GrabLungeForce,F3),FLD(GrabLungeForceAir,F3),FLD(HoldBlockReleaseTime,F1),FLD(HoldGrabMaxIdleTime,F1),END};
static const Field svs[]={FLD(AchievementComboRequirement,I1),FLD(AirAttackCoastHorizontalAcceleration,F1),FLD(AirAttackCoastHorizontalSpeed,F1),FLD(AirAttackCoastVerticalAcceleration,F1),FLD(AirAttackCoastVerticalMaxSpeed,F1),FLD(CosmicAwarenessParryAttack,ATTACK_REF_LIST),FLD(RisingAttackAnim,ANIM),FLD(RisingAttackCoastHorizontalAcceleration,F1),FLD(RisingAttackCoastHorizontalSpeed,F1),FLD(RisingAttackCoastLandingSpeed,F1),FLD(RisingAttackCoastVerticalAcceleration,F1),FLD(RisingAttackCoastVerticalMaxSpeed,F1),FLD(RisingAttackPushUpHeightThreshold,F1),END};
static const Field stm[]={FLD(ChargedUpDuration,F1),FLD(ConvertDodgedProjectilesToChargedUp,FLAG),FLD(SpecialAreaEffect,I4),FLD(SpecialProjectile,D_PROJECTILE_ATTACK),FLD(SpecialProjectileShootTimeInterval,F1),END};
static const Field rck_grenade[]={FLD(Chance,I1),FLD(Projectile,D_PROJECTILE_ATTACK),END};
static const Field rck[]={FLD(Grenades,ROCKET_GRENADE_LIST),FLD(RocketFXAttachedPath,STR),FLD(RocketFXDetachedPath,STR),FLD(SpecialAttackAngleScaleY,F1),FLD(SpecialAttackAngleScaleZ,F1),FLD(SpecialAttackCenterOffsetFromPivotZ,F1),FLD(SpecialAttackMaximumAngleDivisorZ,F1),FLD(TinkererNukeGrenadeChance,I1),END};
static const char projectile_derived[] =
    "ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.ProjectileAttackStats, Game, "
    "Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]";

static const char enemy_derived[] =
    "ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.EnemyAttackStats, Game, "
    "Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]";

static const char melee_derived[] =
    "ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.MeleeAttackStats, Game, "
    "Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]";

static bool tag(MarvelCookedReader *r, const char *expected, MarvelCookedBytes *out)
{
    MarvelCookedBytes id;
    if (!marvel_cooked_string(r,&id) || !marvel_cooked_string_equals(id,expected))
        return false;
    if (out)
        *out=id;
    return true;
}

static MarvelCookedRoleField event(const Sink *s, const char *owner, const char *name)
{
    MarvelCookedRoleField f={0};
    f.owner=owner; f.name=name; f.depth=s->depth;
    for(size_t i=0;i<s->depth;++i) {
        f.list[i]=s->list[i];
        f.index[i]=s->index[i];
    }
    return f;
}

static bool fields(MarvelCookedReader *, Sink *, const char *, const Field *);

typedef struct ListFormat {
    const char *outer_tag, *item_tag, *owner;
    const Field *fields;
    size_t minimum_bytes;
} ListFormat;

static const ListFormat lists[] = {
    {NULL,"ParisSerializer.StringPairReadWriter","StringPair",pair,3},
    {NULL,"ParisSerializer.EnemyAttackSettingsReadWriter","EnemyAttackSettings",attack_set,4},
    {NULL,"ParisSerializer.CharacterAttackInfoReadWriter","CharacterAttackInfo",attack_info,2},
    {NULL,"ParisSerializer.SpawnSequenceIDForListReadWriter","SpawnSequenceIDForList",sequence_info,2},
    {NULL,"ParisSerializer.EndBlockInfoReadWriter","EndBlockInfo",end_block,3},
    {NULL,"ParisSerializer.WaveInfoReadWriter","WaveInfo",wave,15},
    {NULL,"ParisSerializer.WaypointInfoReadWriter","WaypointInfo",waypoint,13},
    {"ParisSerializer.MultiplayerIntReadWriter",NULL,"MultiplayerInt",mpi,4},
    {"ParisSerializer.MultiplayerFloatReadWriter",NULL,"MultiplayerFloat",mpf,4},
    {NULL,NULL,"ParisCurveKey",curve_key,20},
    {NULL,NULL,"Single",mpf,4},
    {NULL,"ParisSerializer.GameObjectHandleReadWriter","GameObjectHandle",handle,3},
    {NULL,"ParisSerializer.ParticleFXSystemDefinitionReadWriter","ParticleFXSystemDefinition",particle_def,10},
    {NULL,NULL,"BossSummonInfo",boss_summon,14},
    {NULL,"ParisSerializer.EnemyAttackSettingsReadWriter","EnemyAttackSettings",attack_set,1},
    {NULL,"ParisSerializer.ParisCurveReadWriter","ParisCurve",paris_curve,1},
    {NULL,NULL,"RoomExitStep",room_exit_step,21},
    {NULL,NULL,"RocketRacoonGrenadeSettings",rck_grenade,5}
};

static bool list_field(MarvelCookedReader *r,Sink *s,const char *owner,const Field *d)
{
    const ListFormat *a=&lists[d->wire-PAIR_LIST];
    MarvelCookedRoleField f=event(s,owner,d->name);
    int32_t n=1;
    const bool nested=d->wire==ATTACK_SETTINGS_OBJECT || d->wire==PARIS_CURVE_OBJECT;
    if (a->outer_tag && !tag(r,a->outer_tag,&f.wire_type))
        return false;
    if (s->depth>=2 || (!nested && (!marvel_cooked_i32(r,&n) || n<0 ||
        (size_t)n>(r->bytes.size-r->at)/a->minimum_bytes)))
        return false;
    if (nested && !tag(r,a->item_tag,&f.wire_type))
        return false;
    f.kind=nested ? MARVEL_ROLE_NESTED_OBJECT : MARVEL_ROLE_LIST_COUNT;
    if (!nested)
        f.value.count=(size_t)n;
    if (!s->fun(s->ctx,&f))
        return false;
    s->list[s->depth++]=d->name;
    for (size_t i=0;i<(size_t)n;++i) {
        s->index[s->depth-1]=i;
        if ((!nested && a->item_tag && !tag(r,a->item_tag,NULL)) || !fields(r,s,a->owner,a->fields))
            return false;
    }
    --s->depth;
    return true;
}

static bool scalar_field(MarvelCookedReader *r,Sink *s,const char *owner,const Field *d)
{
    MarvelCookedRoleField f=event(s,owner,d->name);
    const char *wrap=NULL;
    f.width=1;
    switch(d->wire) {
    case FLAG: f.kind=MARVEL_ROLE_BOOL; break;
    case I4: f.width=4; /* fall through */
    case I1: f.kind=MARVEL_ROLE_I32; break;
    case F3: case F2: case F1: f.kind=MARVEL_ROLE_F32; f.width=(size_t)(d->wire-F1+1); break;
    case RGBA: f.kind=MARVEL_ROLE_RGBA; f.width=4; break;
    case STR: f.kind=MARVEL_ROLE_STRING; break;
    case GUID: f.kind=MARVEL_ROLE_GUID; break;
    case ANIM: wrap="ParisSerializer.AnimationIDReadWriter"; f.kind=MARVEL_ROLE_STRING; break;
    case SOUND: wrap="ParisSerializer.SoundIDReadWriter"; f.kind=MARVEL_ROLE_STRING; break;
    case GROUP: wrap="ParisSerializer.GroupIDReadWriter"; f.kind=MARVEL_ROLE_STRING; break;
    case D_ATTACK: wrap=melee_derived; f.kind=MARVEL_ROLE_GUID; f.width=3; break;
    case ATTACK: wrap="ParisSerializer.AttackIDReadWriter"; f.kind=MARVEL_ROLE_GUID; f.width=2; break;
    case ENEMY_ATTACK: wrap="ParisSerializer.EnemyAttackIDReadWriter"; f.kind=MARVEL_ROLE_GUID; break;
    case ATTACK_GROUP: wrap="ParisSerializer.EnemyAttackGroupIDReadWriter"; f.kind=MARVEL_ROLE_GUID; f.width=2; break;
    case ATTACK_STATE: wrap="ParisSerializer.EnemyAttackStateIDReadWriter"; f.kind=MARVEL_ROLE_STRING; f.width=2; break;
    case KO_ID: wrap="ParisSerializer.KnockdownTypeIDReadWriter"; f.kind=MARVEL_ROLE_STRING; f.width=2; break;
    case SPAWN_SEQUENCE: wrap="ParisSerializer.SpawnSequenceIDReadWriter"; f.kind=MARVEL_ROLE_GUID; break;
    case ANIM_TEXTURE: wrap="ParisSerializer.AnimationTextureIDReadWriter"; f.kind=MARVEL_ROLE_STRING; break;
    case D_ENEMY_ATTACK: wrap=enemy_derived; f.kind=MARVEL_ROLE_GUID; f.width=3; break;
    case D_PROJECTILE_ATTACK: wrap=projectile_derived; f.kind=MARVEL_ROLE_GUID; f.width=3; break;
    case CUBE_ID: wrap="ParisSerializer.CosmicCubeIDReadWriter"; f.kind=MARVEL_ROLE_STRING; break;
    default:return false;
    }
    if (wrap && !tag(r,wrap,&f.wire_type))
        return false;
    switch (f.kind) {
    case MARVEL_ROLE_BOOL: if (!marvel_cooked_flag(r,&f.value.flag)) return false; break;
    case MARVEL_ROLE_I32:
        for(size_t i=0;i<f.width;++i) if(!marvel_cooked_i32(r,&f.value.intv[i])) return false;
        break;
    case MARVEL_ROLE_F32:
        for(size_t i=0;i<f.width;++i) if(!marvel_cooked_f32(r,&f.value.floatv[i])) return false;
        break;
    case MARVEL_ROLE_RGBA: {
        MarvelCookedBytes b;
        if (!marvel_cooked_read_bytes(r,4,&b)) return false;
        memcpy(f.value.rgba,b.data,4);
        break;
    }
    case MARVEL_ROLE_STRING:
        for(size_t i=0;i<f.width;++i) if(!marvel_cooked_string(r,&f.value.text[i])) return false;
        break;
    case MARVEL_ROLE_GUID:
        for(size_t i=0;i<f.width;++i) if(!marvel_cooked_guid(r,&f.value.guid[i])) return false;
        break;
    default: return false;
    }
    return s->fun(s->ctx,&f);
}

static bool fields(MarvelCookedReader *r,Sink *s,const char *owner,const Field *d)
{
    for (;d->name;++d)
        if (!(d->wire>=PAIR_LIST ? list_field(r,s,owner,d) : scalar_field(r,s,owner,d)))
            return false;
    return true;
}

MarvelCookedStageType marvel_cooked_stage01_role_type(MarvelCookedBytes reader)
{
    static const char *const known[]={
        NULL,"ParisSerializer.EnemyReadWriter","ParisSerializer.CutscenePlayerReadWriter",
        "ParisSerializer.CameraBlockTriggerReadWriter","ParisSerializer.BeatEmUpCameraReadWriter",
        "ParisSerializer.WaypointContainerReadWriter","ParisSerializer.CutsceneNodeReadWriter",
        "ParisSerializer.PlayerSpawnPointReadWriter","ParisSerializer.RoomEntranceReadWriter",
        "ParisSerializer.BasicAnimatedGameObjectReadWriter","ParisSerializer.BasicShadowAnimatedGameObjectReadWriter",
        "ParisSerializer.CurveObjectReadWriter","ParisSerializer.BreakableReadWriter",
        "ParisSerializer.EnemyRusherReadWriter","ParisSerializer.TrooperShieldReadWriter",
        "ParisSerializer.HealthPickupReadWriter","ParisSerializer.EnergyPickupReadWriter",
        "ParisSerializer.CosmicCubePickupReadWriter","ParisSerializer.CosmicCubeBreakableReadWriter",
        "ParisSerializer.SoundTriggerReadWriter","ParisSerializer.AnimatedEnemySpawnerReadWriter",
        "ParisSerializer.ParticleFXReadWriter","ParisSerializer.BeetleReadWriter",
        "ParisSerializer.RoomExitReadWriter"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
        ,"ParisSerializer.BreakableSpawnerReadWriter"
        ,"ParisSerializer.EnemyGrabberReadWriter"
#endif
    };
    for (size_t i=1;i<sizeof known/sizeof known[0];++i)
        if (marvel_cooked_string_equals(reader,known[i]))
            return (MarvelCookedStageType)i;
    return MARVEL_COOKED_STAGE_UNSUPPORTED;
}

static bool actor_base(MarvelCookedReader *r,Sink *s)
{
    return fields(r,s,"AnimatedGameObject",animated) && fields(r,s,"Actor2d",actor);
}
/* FallenHeroReadWriter calls Actor2dReadWriter inline, then exactly one
 * BinaryReader.ReadInt32 -> set_ShaderPaletteIndex. No Character fields,
 * stock Player defaults, or trailing bytes. */
bool marvel_cooked_fallen_hero_template_read(MarvelCookedBytes bytes,
    MarvelCookedObjectPrefix *prefix,MarvelCookedRoleFieldFn emit,void *ctx)
{
    if (!prefix || !emit) return false;
    MarvelCookedReader root={.bytes=bytes}, tail={0};
    MarvelCookedObjectPrefix p={0};
    Sink s={.fun=emit,.ctx=ctx};
    static const Field derived[]={ {"ShaderPaletteIndex",I1}, {NULL,FLAG} };
    if (!marvel_cooked_flat_object_open(&root,&p,&tail) || root.at!=root.bytes.size ||
        !marvel_cooked_string_equals(p.reader_name,"ParisSerializer.FallenHeroReadWriter") ||
        !actor_base(&tail,&s) || !fields(&tail,&s,"FallenHero",derived) || tail.at!=tail.bytes.size)
        return false;
    *prefix=p; return true;
}

static bool character_base(MarvelCookedReader *r,Sink *s)
{
    return actor_base(r,s) && fields(r,s,"Character",character);
}

static bool npc_base(MarvelCookedReader *r,Sink *s)
{
    return character_base(r,s) && fields(r,s,"NonPlayerCharacter",npc);
}

bool marvel_cooked_player_base_read(MarvelCookedReader *reader,
                                    MarvelCookedRoleFieldFn emit, void *ctx)
{
    if (!reader || !reader->bytes.data || reader->at>reader->bytes.size || !emit)
        return false;
    MarvelCookedReader r=*reader;
    Sink s={.fun=emit,.ctx=ctx};
    if (!character_base(&r,&s) || !fields(&r,&s,"Player",player))
        return false;
    *reader=r;
    return true;
}

/* Source-decoded loose character template, not a Scene row. */
bool marvel_cooked_cosmic_ghost_rider_template_read(MarvelCookedBytes bytes,
                                                    MarvelCookedObjectPrefix *prefix,
                                                    MarvelCookedRoleFieldFn emit, void *ctx)
{
    if (!prefix || !emit)
        return false;
    MarvelCookedReader root={.bytes=bytes}, tail={0};
    MarvelCookedObjectPrefix p={0};
    Sink s={.fun=emit,.ctx=ctx};
    if (!marvel_cooked_flat_object_open(&root,&p,&tail) || root.at!=root.bytes.size ||
        !marvel_cooked_string_equals(p.reader_name,"ParisSerializer.CosmicGhostRiderReadWriter") ||
        !marvel_cooked_player_base_read(&tail,emit,ctx) ||
        !fields(&tail,&s,"CosmicGhostRider",cosmic_ghost_rider) ||
        tail.at!=tail.bytes.size)
        return false;
    *prefix=p;
    return true;
}

/* Complete source-decoded loose template only; visitors are staging
 * sinks and must discard all events on failure. Neither API resolves
 * a player slot, selects a template, or admits a live native body. */
static bool hero_template_read(MarvelCookedBytes bytes, const char *type,
                               const char *owner, const Field *derived,
                               bool uses_web, MarvelCookedObjectPrefix *prefix,
                               MarvelCookedRoleFieldFn emit, void *ctx)
{
    if (!prefix || !emit)
        return false;
    MarvelCookedReader root={.bytes=bytes}, tail={0};
    MarvelCookedObjectPrefix p={0};
    Sink s={.fun=emit,.ctx=ctx};
    if (!marvel_cooked_flat_object_open(&root,&p,&tail) || root.at!=root.bytes.size ||
        !marvel_cooked_string_equals(p.reader_name,type) ||
        !marvel_cooked_player_base_read(&tail,emit,ctx) ||
        (uses_web && !fields(&tail,&s,"WebUsingPlayer",web_using_player)) ||
        !fields(&tail,&s,owner,derived) || tail.at!=tail.bytes.size)
        return false;
    *prefix=p;
    return true;
}

bool marvel_cooked_nova_template_read(MarvelCookedBytes bytes,
                                      MarvelCookedObjectPrefix *prefix,
                                      MarvelCookedRoleFieldFn emit, void *ctx)
{
    return hero_template_read(bytes,"ParisSerializer.NovaReadWriter",
                              "Nova",nova,false,prefix,emit,ctx);
}
bool marvel_cooked_spiderman_template_read(MarvelCookedBytes bytes,
                                           MarvelCookedObjectPrefix *prefix,
                                           MarvelCookedRoleFieldFn emit, void *ctx)
{
    return hero_template_read(bytes,"ParisSerializer.SpidermanReadWriter",
                              "Spiderman",spiderman,true,prefix,emit,ctx);
}

bool marvel_cooked_player_template_read(MarvelCookedBytes bytes,MarvelCookedObjectPrefix *prefix,
                                      MarvelCookedRoleFieldFn emit,void *ctx)
{
    MarvelCookedReader root={.bytes=bytes}, tail={0};MarvelCookedObjectPrefix p={0};
    if(!prefix||!emit||!marvel_cooked_flat_object_open(&root,&p,&tail)||root.at!=bytes.size)return false;
    if(marvel_cooked_string_equals(p.reader_name,"ParisSerializer.CosmicGhostRiderReadWriter"))
        return marvel_cooked_cosmic_ghost_rider_template_read(bytes,prefix,emit,ctx);
    const struct {const char*type,*owner;const Field*fields;bool web;} types[]={
        {"ParisSerializer.NovaReadWriter","Nova",nova,false},
        {"ParisSerializer.SpidermanReadWriter","Spiderman",spiderman,true},
        {"ParisSerializer.IronmanReadWriter","Ironman",irn,false},
        {"ParisSerializer.SheHulkReadWriter","SheHulk",shh,false},
        {"ParisSerializer.BetaRayBillReadWriter","BetaRayBill",brb,false},
        {"ParisSerializer.BlackPantherReadWriter","BlackPanther",bkp,false},
        {"ParisSerializer.PhoenixReadWriter","Phoenix",phx,false},
        {"ParisSerializer.PhylaVellReadWriter","PhylaVell",phv,false},
        {"ParisSerializer.CaptainAmericaReadWriter","CaptainAmerica",cap,false},
        {"ParisSerializer.VenomReadWriter","Venom",vnm,true},
        {"ParisSerializer.WolverineReadWriter","Wolverine",wlv,false},
        {"ParisSerializer.SilverSurferReadWriter","SilverSurfer",svs,false},
        {"ParisSerializer.StormReadWriter","Storm",stm,false},
        {"ParisSerializer.RocketRacoonReadWriter","RocketRacoon",rck,false}
    };
    for(size_t i=0;i<sizeof types/sizeof types[0];i++)if(marvel_cooked_string_equals(p.reader_name,types[i].type))
        return hero_template_read(bytes,types[i].type,types[i].owner,types[i].fields,types[i].web,prefix,emit,ctx);
    return false;
}

bool marvel_cooked_stage01_role_read(MarvelCookedReader *reader, MarvelCookedStageType type,
                                     MarvelCookedRoleFieldFn emit, void *ctx)
{
    if (!reader || !reader->bytes.data || reader->at>reader->bytes.size || !emit)
        return false;
    MarvelCookedReader r=*reader;
    Sink s={.fun=emit,.ctx=ctx};
    bool ok;
    switch(type) {
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    /* Original #311 distinct EnemyGrabber constructor, base Enemy #269
     * only. Do not reinterpret this row as MARVEL_COOKED_STAGE_ENEMY. */
    case MARVEL_COOKED_STAGE_ENEMY_GRABBER:
        ok=npc_base(&r,&s) && fields(&r,&s,"Enemy",enemy);
        break;
#endif
    case MARVEL_COOKED_STAGE_ENEMY:
    case MARVEL_COOKED_STAGE_ENEMY_RUSHER:
    case MARVEL_COOKED_STAGE_TROOPER_SHIELD:
    case MARVEL_COOKED_STAGE_BEETLE:
        ok=npc_base(&r,&s) && fields(&r,&s,"Enemy",enemy);
        if (ok && type==MARVEL_COOKED_STAGE_ENEMY_RUSHER) ok=fields(&r,&s,"EnemyRusher",rusher);
        if (ok && type==MARVEL_COOKED_STAGE_TROOPER_SHIELD) ok=fields(&r,&s,"TrooperShield",shield);
        if (ok && type==MARVEL_COOKED_STAGE_BEETLE)
            ok=fields(&r,&s,"Boss",boss) && fields(&r,&s,"Beetle",beetle);
        break;
    case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER: ok=fields(&r,&s,"CutscenePlayer",cutscene); break;
    case MARVEL_COOKED_STAGE_CAMERA_BLOCK: ok=fields(&r,&s,"CameraBlockTrigger",camblock); break;
    case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA: ok=fields(&r,&s,"BeatEmUpCamera",camera); break;
    case MARVEL_COOKED_STAGE_WAYPOINTS: ok=fields(&r,&s,"WaypointContainer",waypoint_container); break;
    case MARVEL_COOKED_STAGE_CUTSCENE_NODE:
    case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:
    case MARVEL_COOKED_STAGE_ROOM_ENTRANCE: ok=true; break; /* source exact no further fields */
    case MARVEL_COOKED_STAGE_BASIC_ANIMATED:
    case MARVEL_COOKED_STAGE_BASIC_SHADOW:
        ok=fields(&r,&s,"BasicAnimatedGameObject",basic_animated) &&
           (type==MARVEL_COOKED_STAGE_BASIC_ANIMATED || fields(&r,&s,"BasicShadowAnimatedGameObject",basic_shadow));
        break;
    case MARVEL_COOKED_STAGE_CURVE: ok=fields(&r,&s,"CurveObject",curve_object); break;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    case MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER:
        ok=npc_base(&r,&s) && fields(&r,&s,"Breakable",breakable) &&
           fields(&r,&s,"BreakableSpawner",breakable_spawner);
        break;
#endif
    case MARVEL_COOKED_STAGE_BREAKABLE:
    case MARVEL_COOKED_STAGE_CUBE_BREAKABLE:
        ok=npc_base(&r,&s) && fields(&r,&s,"Breakable",breakable) &&
           (type==MARVEL_COOKED_STAGE_BREAKABLE || fields(&r,&s,"CosmicCubeBreakable",cube_breakable));
        break;
    case MARVEL_COOKED_STAGE_HEALTH_PICKUP:
        ok=actor_base(&r,&s) && fields(&r,&s,"Pickup",pickup) && fields(&r,&s,"HealthPickup",health); break;
    case MARVEL_COOKED_STAGE_ENERGY_PICKUP:
        ok=actor_base(&r,&s) && fields(&r,&s,"Pickup",pickup) && fields(&r,&s,"EnergyPickup",energy); break;
    case MARVEL_COOKED_STAGE_CUBE_PICKUP:
        ok=actor_base(&r,&s) && fields(&r,&s,"Pickup",pickup) && fields(&r,&s,"CosmicCubePickup",cube_pickup); break;
    case MARVEL_COOKED_STAGE_ROOM_EXIT:
        ok=fields(&r,&s,"Trigger",trigger) && fields(&r,&s,"RoomExit",room_exit); break;
    case MARVEL_COOKED_STAGE_SOUND_TRIGGER:
        ok=fields(&r,&s,"Trigger",trigger) && fields(&r,&s,"SoundTrigger",sound_trigger); break;
    case MARVEL_COOKED_STAGE_ANIMATED_SPAWNER:
        ok=fields(&r,&s,"AnimatedGameObject",animated) && fields(&r,&s,"AnimatedEnemySpawner",spawner); break;
    case MARVEL_COOKED_STAGE_PARTICLE_FX: ok=fields(&r,&s,"ParticleFX",particle); break;
    default:return false;
    }
    if (!ok||r.at!=r.bytes.size)
        return false;
    *reader=r;
    return true;
}

typedef struct {
    MarvelCookedRoomExitTrigger value;
    MarvelCookedRoomExitTarget *staged_targets;
    MarvelCookedRoomExitTarget current;
    size_t staged_capacity, next_target;
    bool have_zone, have_once, have_targets, have_index, keep_targets;
    MarvelCookedBytes target_entrance, target_scene_path;
    bool keep_destination, have_entrance, have_scene_path;
} RoomExitTriggerRead;

static bool room_exit_trigger_field(void *ctx, const MarvelCookedRoleField *f)
{
    RoomExitTriggerRead *s = ctx;
    if (f->depth == 1 && !strcmp(f->list[0],"Targets")) {
        if (!s->have_targets || s->next_target >= s->value.target_count ||
            f->index[0] != s->next_target || strcmp(f->owner,"GameObjectHandle") ||
            f->kind != MARVEL_ROLE_GUID || f->width != 1)
            return false;
        if (!strcmp(f->name,"Index") && !s->have_index) {
            s->current.serialized_index = f->value.guid[0];
            s->have_index = true;
        } else if (!strcmp(f->name,"Value") && s->have_index) {
            s->current.serialized_value = f->value.guid[0];
            if (s->keep_targets)
                s->staged_targets[s->next_target] = s->current;
            ++s->next_target;
            s->have_index = false;
        } else {
            return false;
        }
        return true;
    }
    if (s->keep_destination && !f->depth && !strcmp(f->owner,"RoomExit")) {
        if (!strcmp(f->name,"TargetEntrance")) {
            if (s->have_entrance || f->kind != MARVEL_ROLE_STRING || f->width != 1)
                return false;
            s->target_entrance = f->value.text[0];
            s->have_entrance = true;
        } else if (!strcmp(f->name,"TargetScenePath")) {
            if (s->have_scene_path || f->kind != MARVEL_ROLE_STRING || f->width != 1)
                return false;
            s->target_scene_path = f->value.text[0];
            s->have_scene_path = true;
        }
        return true;
    }
    if (f->depth || strcmp(f->owner,"Trigger")) return true;
    if (!strcmp(f->name,"Targets")) {
        if (s->have_targets || f->kind != MARVEL_ROLE_LIST_COUNT ||
            (s->keep_targets && (f->value.count > s->staged_capacity ||
                                 (f->value.count && !s->staged_targets))))
            return false;
        s->value.target_count = f->value.count;
        s->have_targets = true;
    } else if (!strcmp(f->name,"Zone")) {
        if (s->have_zone || f->kind != MARVEL_ROLE_I32 || f->width != 4)
            return false;
        s->value.x = f->value.intv[0];
        s->value.y = f->value.intv[1];
        s->value.width = f->value.intv[2];
        s->value.height = f->value.intv[3];
        s->have_zone = true;
    } else if (!strcmp(f->name,"TriggerOnce")) {
        if (s->have_once || f->kind != MARVEL_ROLE_BOOL || f->width != 1)
            return false;
        s->value.trigger_once = f->value.flag;
        s->have_once = true;
    }
    return true;
}

static bool room_exit_trigger_read(const MarvelCookedObjectPrefix *prefix,
    MarvelCookedReader *tail, MarvelCookedRoomExitTrigger *out, RoomExitTriggerRead *staged)
{
    if (!prefix || !tail || !out ||
        marvel_cooked_stage01_role_type(prefix->reader_name) != MARVEL_COOKED_STAGE_ROOM_EXIT)
        return false;
    MarvelCookedReader r = *tail;
    if (!marvel_cooked_stage01_role_read(&r,MARVEL_COOKED_STAGE_ROOM_EXIT,
                                       room_exit_trigger_field,staged) ||
        !staged->have_zone || !staged->have_once || !staged->have_targets || staged->have_index ||
        staged->next_target != staged->value.target_count ||
        (staged->keep_destination && (!staged->have_entrance || !staged->have_scene_path)))
        return false;
    *out = staged->value;
    *tail = r;
    return true;
}

bool marvel_cooked_room_exit_trigger_read(const MarvelCookedObjectPrefix *prefix,
                                          MarvelCookedReader *tail,
                                          MarvelCookedRoomExitTrigger *out)
{
    RoomExitTriggerRead staged = {0};
    return room_exit_trigger_read(prefix,tail,out,&staged);
}

bool marvel_cooked_room_exit_trigger_read_targets(const MarvelCookedObjectPrefix *prefix,
    MarvelCookedReader *tail, MarvelCookedRoomExitTrigger *out,
    MarvelCookedRoomExitTarget *staged_targets, size_t staged_capacity)
{
    RoomExitTriggerRead staged = {.staged_targets=staged_targets,.staged_capacity=staged_capacity,
                                  .keep_targets=true};
    return room_exit_trigger_read(prefix,tail,out,&staged);
}

bool marvel_cooked_room_exit_read_authored(const MarvelCookedObjectPrefix *prefix,
    MarvelCookedReader *tail, MarvelCookedRoomExitAuthored *out,
    MarvelCookedRoomExitTarget *staged_targets, size_t staged_capacity)
{
    if (!out)
        return false;
    RoomExitTriggerRead staged = {.staged_targets=staged_targets,
        .staged_capacity=staged_capacity,.keep_targets=true,.keep_destination=true};
    MarvelCookedRoomExitTrigger trigger;
    if (!room_exit_trigger_read(prefix,tail,&trigger,&staged))
        return false;
    *out = (MarvelCookedRoomExitAuthored){.trigger=trigger,
        .target_entrance=staged.target_entrance,.target_scene_path=staged.target_scene_path};
    return true;
}
