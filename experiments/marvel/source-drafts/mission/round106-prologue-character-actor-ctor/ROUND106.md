# R106 actual Character/Actor2d/AnimatedGameObject/GameObject2d/Animator ctor source

Source-only R105 successor, exact eight-file
original-prologue-diagnostic-character-actor-ctor.opt-in.patch.
No new C unit; same R103/R104/R105 candidate source units. Preserve actual
future source compile-only runtime guard. No NativeApp registration or
true R57 Scene read provider invoked, no actual root-completed source
constructor, Read, native VT/Init/append, selected Stage, source input,
consent or guest. Source constructor completion only if genuine source
ownership callbacks are eventually all bound and reached; do not conflate
isolated host callback fixtures with real process source execution.

## Exact original Character #4989
- IL000d DamageTaker ParisEngine #20126 actual nested separate
  HealthStat #20171 actual HP1, max1, min0, then three true
  CanBeHurt/InvulnerableOnHurt/BlinkWhenInvulnerable field stores.
  Native Character's hp/min/max and flags are direct same real
  physical carrier backing, not second copied health state. Distinct
  source component/reference identities remain required. Owner null
  until actual later Init. Pushback #20218 actual dir/initialSpeed/
  lastPosition Vector3.Zero, speedFactor1, Object ctor then distinct
  CanBePushedBack and CanPushbackBeMirrored true setter visits.
  Freezable #20163 and ShakableSimple #20233 Object ctor only.
  Actual four distinct refs then true field stores. No body Init.
- IL003a,0046,0052,005e independently constructed source two-slot
  Character[] homing target, float[] X, float[] Y, nullable<float>[]
  timer. Native target/Y backing actual embedded arrays with distinct
  source identity; missing native X source preserved independently;
  actual native split nullable timer presence/value arrays retained via
  one source-owned array wrapper. No shared invented array.
- Empty equipment animation set, HasShadow true, PreviouslyOnGround
  true, shaderPalette1, KnockdownDirection.Zero, FollowGrabInstigator
  true. Three independently new actual AnimationID attack/loop/recovery.
  ShadowRenderer #2356 actual object, silhouette scale Zero, Visible
  true, independently new named AnimationID("Medium"), no shadow
  Animator or asset load. ProcessKill true; separate original outgoing
  delayed message collection and components list. ShakeOnHurt/Parry
  true, CanKnockdown true, threshold-1, impulse scale1, GrabVictimOffset
  (37,-.1). Exact actual GameSettings.Singleton #3647 at IL0120 and
  property DefaultVulnerabilityDepth source Range (not guessed native
  box) retained in R103 early real settings owner as property14 and
  sixteenth distinct getter; authentic cooked source [-8,+8].
- Actual ground bounce impulses (100,200)/(100,0), thrown bounce
  (250,100)/(200,0), PushbackSpeedFactor/HurtDurationFactor1, original
  empty PreDeath/Death FX paths, Transparent slow/regen/stagger colors.
  Seventeen independent original AnimationID refs: Idle, default
  Run/Turn/JumpAntic/JumpUp/JumpApex/JumpDown, three true JumpDown flags,
  default Land, Hitstun/HitstunFlying named Hitstun, default Stagger,
  actual FX\StaggerFX path, four explicitly empty named knockdown/
  GetUp IDs, Down and KO both independent named Down. Actual named
  AnimationID(string) #17050 -> BaseAnimationCollectionID #16778 ->
  generic #9678 direct virtual set_ID once; default #17049 -> Clear
  also once. Actual CacheInvalidation/#9159 null UpdatedList branch,
  source literal identity notifications preserved, never an animation
  asset load. Original walk90/accel1440, collide camera true, run180/
  accel1440. Eight separate default SoundIDs, exact equipment pairs
  list, regen amount1/interval1/path FX\HealthRegen/offset(0,0,55),
  CanDoDamage true, StaggerFXPivot.Zero, HurtOnThrownBounce and
  IsEquipmentVulnerable true. These are source field bodies and
  native representable mirrors, not initialized stock CharClass.

## Actual Actor2d / Animated / GameObject2d / Animator call chain
- Character IL03c6 calls ParisEngine #9027, actual independent FSM
  #9747 current/next/previous255 plus distinct dictionary, real native
  state fields same carrier; collisionBox.Empty source field, Body
  not yet created. Actual #17718 AnimatedGameObject: FaceRightOnStart
  true, AnimColor.White, AnimationOffset.Zero, AudibilityZone.Empty,
  EnableAnimationMessagesOnStart/Reenable/MasterVisibility true. Then
  actual #9330, *before* any Animator allocation.
- #9330 source active/startActive=true, linked/current/initial zero,
  actual distinct hits dictionary; exact original NewGuid via
  current existing reader GUID source owner/collision registry and
  durable serial. No authored Guid substitution. Filename empty,
  actual local DateTime.Now source ticks via existing platform helper.
  Two separate RenderPriorityID #18607 refs, base CollectionIDString
  default empty (not indexed; actual ID, IsEmpty notifications).
  ParisObject #9685 SavedDataScope3/HasFocus true, distinct original
  instance properties HashSet, Object ctor. Character #5175 virtual
  HorizontalFlipped(false) equal initial false jumps directly
  to base; Animated #17720 actual getter observes null Animator,
  no premature PlayAnimation or clip query; simple native source
  flip false. New separate Children collection, Dirty=false,
  ObjectType/Name empty; actual Enemy #7195 Name delegates to Actor2d
  #9040 and GameObject2d #9409 source literal. MarkForRemove false,
  InitialPosition zero, Locked/EditorHidden/Selected false,
  ForceNetworkSync true/SendReliable false.
- Actual virtual Disposed=true #9358 then #9718 actual
  MessageSystem.Singleton/UnlinkAll #13797. R106 actual process root
  requires same already-owned process MarvelOriginalProductMessageSystem
  (explicit new bind_messages below), actual same physical row10 native
  body/incarnation and current source ctor phase. Uses existing real
  source unlink_all channel traversal/identity, no fake no-op. Scene
  remains null (#9360 no unregister/register for null prior and target),
  Creator=null; second actual local DateTime.Now. Native active and
  disposed both true per source separate fields.
- Only after successful #9330 (incl real Unlink) original #17718
  new actual Animator2d #16808 and literal #17728 backing setter.
  Native retained exact &same_character.anim distinct source identity,
  sidecar source color/path/visibility/position and CLR defaults not
  stock set/clip load. Exact ctor blinkOriginalColor.White,
  path empty, EnableAnimationMessages=true, then 16 ordered setters:
  PlaySpeed1, Visible true, Position2D.Zero, HasJustChangedFrame false
  (#16887 false skips all event dispatch), Horizontal/VerticalFlipped
  false, Delay0, Finished=false, IsBlinking=false, AnimColor.White,
  IsVisibleOnScreen/IsAudibleOnScreen true, AnimationData=null literal
  #16816, AlignScreen=false, OverrideTexture=null, Scale1.
  AudioMessageEnabled distinct CLR default false mapped native audioOff
  true, loopingSound null mapped native invalid handle; no animatorInit,
  SetAnimationData(true), asset read, source event dispatch or audio.
  Actor2d then true FaceRightOnStart #17742 -> second virtual horizontal
  false (same value; no source clip query, actual two Animator getters
  and matching native/source setter), BodyComponent=null literal.
- Character remainder IL03d5 actual Actor2d virtual CollisionBox
  setter #9034 stores Rectangle(0,0,1,1), actual ContextManager.Singleton
  #19990 null test then distinct second Singleton and EditorMode getter.
  Exact actual diagnostic process current context manager must exist;
  if EditorMode true actual original CreateBody is unavailable in this
  diagnostic scope and fails closed *before* fake body. Noneditor
  actual BodyComponent=null, so no native body collision rect call.
  Source CollisionBox sidecar distinct from not-yet-created RigidBody.
  Character.MinHP/MaxHP #5319/#5317 delegate actual retained DamageTaker
  and HealthStat #20168/#20170 setters clamp native actual HP0..1 (HP stays1),
  actual InvulnerableOnHurt/BlinkWhenInvulnerable false. StatusEffectList
  #3880 actual independent object + list, Object ctor then true
  same physical Character Owner setter. Source refs distinct; host
  fixture detected and corrected embedded object/inner-list address
  alias before final native compile.

Only after these real source visits/returns can existing R102 source
Enemy/NPC/Character base constructor mark complete. Removed historical
generic construct_enemy_base callback invocation (ABI retained), so
cannot bypass direct exact source chain or duplicate it. Direct source
root owns same completed constructor and specifically actual native
Animator pointer+identity. EnemyRusher #7932 then actual literal
CanBeGrabbed=false #5034, CanGrab=false #5170, WalkSpeed250 #5123,
same source instance backing, not stock CharClass. Next actual
R102 RDR_GAMEOBJECT_READ source callback is deliberately absent.
No physical native VT, GameObjectData append, typed Character
Read, Animator/Texture lease, Init/Reset/PostReset or Attack.Init beyond
already actual named source constructor path R105. All later Read
supplied callbacks must authenticate same actual existing constructor.

## Root wiring scope only (not invoked)
Existing marvel_prologue_diagnostic_enemy_root_bind(owner, actual
ProcessSceneRoot, actual retained SettingsCtor) binds the Character
source extension to same independently qualified current reader/row
after row9 enable and before actual emit. New
marvel_prologue_diagnostic_enemy_root_bind_messages(owner, actual
same NativeApp MarvelOriginalProductMessageSystem) must be invoked
after prior bind but before actual source reader entered; validates
same generation/globals and prepared actual owner, no creation/send/
Unlink in registration. Actual #9358 callback performs real
marvel_original_product_messages_unlink_all on current physical source
object/incarnation with independently authenticated source phase and
disposed backing. Actual NewGuid uses same already-qualified reader's
source Guid owner and original collision registry. Exact two context
getter occurrences read same actual ProductSourceSingletons
context_manager ID with owns_actual_context_manager and same
process synchronized source state; distinct actual editor getter.
No source memo or literal false EditorMode. Missing actual messages/
guid/context provider refuses reached source occurrence. Existing
actual complete R57 prior root/Scene source integration still missing;
no invocation added in NativeApp. R105 actual AttackList source owner
unchanged.

## Verification
- Native pinned NXDK clang19.1.7 i386 COFF seven units: settings
  projection, process settings ctor, actual diagnostic EnemyRoot,
  EnemyCtor, Rusher, Reader, ProcessSceneRoot. Final compile includes
  exact source binary/priority/Main GameMenu switches and unknown
  C escape rejection. Eight-file patch exact no-fuzz, outputs compared.
  No full native link, guest or actual original source scene runtime.
- Host UBSan actual strict GameSettings source fourteen fields,
  sixteen getter values, new source Range [-8,+8], prior flash 83
  frames math regression, truncated/wrong-size negatives.
- Six explicit HOST CALLBACK FIXTURE source branches (two
  AttackList source fixture presence variants × three constructor
  callback cases) use actual strict original scene/AttackList/
  GameSettings/EngineSettings and real native Enemy/AttackList
  allocation; actual host entropy+source GUID collision check
  and real local DateTime.Now helper. Explicit missing MessageSystem
  callback blocks actual GameObject disposed boundary before Animator;
  positive fixture unlink and editor=true blocks original unsupported
  CreateBody before StatusEffectList/Character ctor return;
  positive noneditor fixture callbacks execute whole source field
  constructor then actual inherited setters and refuse unavailable
  actual GameObject Read. Verified nested reference uniqueness,
  same actual native HP/pushback/homing/Animator backing, exact
  source Guid/time/16 Game +2 Engine getter counts, no premature
  Animator, source names/FX paths, status ownership and no append.
  Deliberate TEST ONLY source callbacks for settings/AttackList,
  Unlink and ContextManager, not actual production source process
  ownership or root execution. Fixture native allocator and raw
  source data do not constitute actual source Ready/selected Stage.
