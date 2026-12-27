# R105 complete Enemy/NPC source field bodies; actual Character base still missing

Source-only exact R103/R104 successor. Apply
original-prologue-diagnostic-enemy-npc-ctor-fields.opt-in.patch
to R104 Enemy ctor/root C/H, R103 settings projection C/H and Rusher
C/H, and same R81 canonical native AttackList owner C/H.
Existing two R103 new C units and R104 root C unit remain selected;
no new production unit. All ten source files tested exact no-fuzz
application and compiled isolated. Keep existing future source
compile-only hard runtime refusal, no NativeApp invocation or source
diagnostic admission, no selected Stage, source input, append or guest.
This does not claim actual complete Enemy/NPC constructors: both
original constructor returns still require actual Character #4989
and its Actor2d→AnimatedGameObject→GameObject2d→Animator base owner.

## Actual original Game.exe Enemy #7465 IL0377..05b5
R104 prior exact first settings and four independently retained
TintedFlashAnimation objects, actual two Multiplayer wrapper/source
EngineSettings getter scopes remain unchanged. Actual remaining:
- IL0377 MaxBlockCounterDelay=.3, ReactionCooldown=1.5,
  ActionInterruptCooldown typed value (.5,.3,.15).
- IL03a8 actual GameObjectHandle #17578 source object and constructor
  indexed Guid default Clear, then explicit Guid.Empty setter again.
  Distinct SpawnSequences list, custom AnimationID #17049, actual
  EnemyAttackID #2852 (source=null, isMelee=false, default Guid).
- StaggerDuration1, StaggerVFXOffset(0,0,85), min combat reach16;
  distinct DeathExplosionAttack DerivedAttackID<MeleeAttackStats>,
  useBodyAttackBox=true/radius72/armed by melee=true and proximity=true,
  distinct DeathExplosionAnimation ID, delay.5/radius80/face96,
  DistanceCheckTime(.5,1), ThrownDisplacement.Zero.
- Seven independently constructed actual AnimationID objects
  IdleAnimFlying, RunAnimFlying, HeldAnim, ThrownAnim, BlockAnim,
  BlockAnimFlying, GrabReactionPushAwayAnim. Original #17049 sets
  index -1 then #16777 -> #9156 -> base Clear #9679 calls virtual
  set_ID #16785, virtual InvalidateCache #17052 -> #16786 actual
  TriggerUpdateListEvent #9159, only if real delegate nonnull.
  New original object has null UpdatedList, source and sourceData;
  actual literal no subscriber branch then resets animation index,
  stores original nonnull empty string and emits ID/IsEmpty/ID
  virtual notifications; #9683 OnPropertyChanged literal ret.
  R105 explicitly preserves source call/field order and counts,
  not a guessed native animation asset or Animator already allocated.
- StatusLinkOffset(4,0,48), ReinforcedArmorStartMaxHP12,
  CloseFrontReadyDist64, roaming actual ranges (.3,.7),(.2,.5),(5,8).
  IL0534 real GameSettings.Singleton #3647 and actual property
  FasterEnemiesDefaultMoveSpeedFactor #3616. R105 retains thirteenth
  precise cooked source property in R103 existing early GameSettings
  owner, fifteenth actual source getter occurrence through same
  original process typed object/id/cache and actual scope. Authored
  factor 1.5; no hardcoded source getter value. Actual Impulse
  sprint bounce horizontal(150,300), vertical(50,300).
- IL0573 distinct DerivedAttackID<MeleeAttackStats> constructor
  #1477 with literal source name BurningEnemyDetonation -> AttackID
  #867. This constructor *really* performs GetAttack; distinct from
  later Enemy.Init/Rusher.Init named or GUID references. The default
  indexed base Clear, Guid.Empty setter happens first. Actual
  AttackList.Singleton #887 first static read; null branch sets
  _nameCache exactly this name and skips second lookup; present branch
  reads Singleton AGAIN, then exact GetAttack(name) #903. Present
  but missing source name returns null and leaves default nameCache
  null (not the null-singleton branch). No invented absent value or
  stock named attack substitution allowed.

## Source named Find / actual row Init and ID
Original #903 creates actual display class #11058 (Object ctor),
sets name, then actual predicate delegate with target retained same
display class and source method #11059. Original predicate obtains
actual row.Name and string equality. List.Find forward first match,
actual found row.Init #983 before return; original #867 then actual
found row.ID getter and virtual #1479/#869 indexed source setter,
index=-1 before Guid store, actual notifications and _nameCache=null.
R105 retains distinct source identities for BurnAttackID, closure
and delegate under current actual source constructor. Existing actual
NativeAttackOwner native lineage/source Init used, with a narrow
opt-in read_named_predicate_reached API executing source predicate
once per ordered actual typed row, rejects a callback inconsistent
with same original exact name, stops at first match then calls actual
row Init via existing source owner, returns actual native row and
source lineage. No second scan interpreted as a source call.
No changes to ordinary name/GUID lookup or native stock combat.

R104 concrete root adapter now additionally uses same actual
globals.attack_load original source owner, read_published checks
actual original source publication and same native owner/ID.
Missing root/provider fails; a source-null result requires same real
owner proving unset singleton/no original global receipt. Existing
R57 actual current Main/Scene scope must supply genuine root first.
Only actual old current row10, same process Monitor/source typed
data/row9 commit may execute the two source singleton getter callbacks.
The actual closure/delegate callback permits precisely named source
Find while its exact synchronous scope is live. Native predicate
callback uses source row ordinal match and actual original name.
Found source ID read separately via exact actual native row pointer
and source lineage. No use of generic native combat execution.

User authorized actual strict original raw Attacks decoded741160
SHA4e0728920eb7be9b26bbdf2d7da7020f227c8845ae4213478b50abc48d3ed63c,
actual full 576 typed rows. The unique actual name occurs at source
ordinal574, class Melee, original Guid 85404e4c7acf499088ad131fbf01a316,
DamageType Normal. This ID is an observed source result and test
qualification only; production ctor obtains it from same actual
source owner. Normal has no SlowedFX/CosmicHoldFX pool request; actual
existing row Init leaf still visited on found row before ID read.
A missing source name returns true/null only from actual source
Find owner, never by hiding provider failure.

- Following named ID source store: burn damage radius44,
  recovery.6, detonation time.8, WarningOffset Vector2.Zero.
  IL05aa actual EnemyReplication #7469 -> NPCReplication #8975 ->
  CharacterReplication #5580 actual independently allocated bool[2]
  ReplicateHomingData then Object base. Other source Character
  current/instant hit, grab target, last attacker, NPC force packet
  flags/target, Enemy seek/roam/strafe/spawn flags CLR zero/null, no
  native network packet or activation. Original field store only
  after same replication object/array completed. Enemy field body
  complete only as prefix before actual base call IL05b5.

## Actual original NonPlayerCharacter #8952 source fields
IL0002 actual independently new PickupToDropHandle, IL000d separately
new TriggerHandle; each original indexed Guid Clear and explicit
Guid.Empty call #17578, two setters with six source literal-no-op
notifications, field stores after construction. TriggerEventSupport
int.MaxValue, SnapRewardOffset Vector3.Zero. Actual distinct
FallInHoleSound SoundID #20431 -> #9166 default Clear indexed string
empty ID, three source literal-no-op notifications. Original base
Character #4989 call at IL0039 is next exact unavailable constructor.
No native source Actor/Animator/Scene/base/Init fabricated.

Reference note: CollectionID<T> #9677 ctor calls Clear #9679, actual
default Guid/empty string; indexed #9163/#9169 reset index before
actual #9673 field store then virtual ID and IsEmpty notifications,
extra ID notice, #9682→#9683 literal ret. R105 also corrects previous
R102 derived Rusher five default AttackID and two default SoundID
constructor notification receipts; each independent new object,
single actual default indexed setter and three notices, AttackID
#869 nameCache=null. No source AttackList lookup for those default
IDs. GameObjectHandle is beforefieldinit; static Invalid .cctor
#17590 exists, but original instance constructor here does not
read Invalid, no invented repeated static ctor visit. Source
actual first static Invalid owner to be required at its true use.

## Verification boundaries
- Native pinned NXDK clang19.1.7 i386 COFF eight source units PASS
  (settings projection, process settings ctor, native AttackList owner,
  EnemyCtor, actual process EnemyRoot, Rusher, diagnostic Reader,
  actual process SceneRoot), same future source ABI macros. Ten-file
  patch exact no-fuzz and applied outputs compared. No full native
  link, guest or original source scene read.
- Host UBSan on actual strict GameSettings source: 13 properties,
  15 getter values including actual factor1.5, all prior 83 source
  color frame math, invalid/truncated/size negatives.
- Host UBSan genuine raw→native AttackList mount and source callback
  fixture: all576, actual named predicate visit575 (0..574), native/
  source row574 lineage and real source row Init path (Normal no pool),
  wrong and unauthorized predicate refused, missing fixture name
  Find visits576 returns null. No actual process Singleton or source
  gameplay; host fixture source-global callback explicit.
- Host UBSan whole source-backed constructor CALLBACK FIXTURE only:
  actual raw LevelPrologue row10, real native Enemy carrier,
  genuine raw Engine/Game/Attack parser and real native AttackList
  mount, actual source fields and allocation order including 9 derived
  references, four flash arrays/objects, two Multiplayer arrays,
  15 Game +2 Engine getter callbacks, actual named source predicate
  on same native source owner, exact row574 ID, replication and NPC
  fields. Explicit separate fixture for source-null singleton branch
  verifies no second read/Find and nameCache literal; neither fixture
  creates actual process root or content/scene provider. Fixed fixture
  source callbacks use actual parsed source values, not source-runtime
  success; they are never compiled into the native candidate. Both
  deliberately stop at Character #4989 with base_ctor_done=false,
  no native VT, actual GameObjectData publication or append, source
  Init/Reset/PostReset, Attack execution, Animator/media/render or
  user selection. No actual native source root invocation claim.
