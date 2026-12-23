# High: shared actual native AnimatedGameObject / Actor2d / Character lifecycle

Source-only next-round backup. Every listed path belongs at
`experiments/marvel/` with same basename. Root is sole backup writer,
Xbox helper sole product build owner. No assets, native generated
packages, original IL dumps/decoded files, test binaries or XBE.

## Exact manifest (11 files)

- `marvel_stage01_native_animated_base.c`
- `marvel_stage01_native_animated_base.h`
- `marvel_stage01_native_common_actor.c`
- `marvel_stage01_native_common_actor.h`
- `marvel_stage01_native_body_materializer.c` (updated)
- `marvel_stage01_native_body_materializer.h` (updated)
- `marvel_stage01_native_first_live.c` (updated)
- `marvel_stage01_native_first_live.h` (updated)
- `verify_stage01_native_common_actor.c`
- `verify_stage01_common_actor_pool_census.c`
- this `HIGH-COMMON-ACTOR-REPORT.md`

Dependencies: Wave exact v4 Animator patch/headers and native terrain;
Mission generic `marvel_stage01_native_common_character.[ch]` plus common
CharClass refactor, actor/factory/actual typed catalog; Asset actual
typed hero/enemy and native resource/FX/AttackList owner; prior High
membership/placement and first-live source. Do not mix stock native
Actor2d/Character Init with this source path.

## Concrete implemented inherited lifecycle

- Exact source `ParisObject.Init`: actual HasFocus/Initialized, real
  AddMessageLinks only for nonpool. Original nonvirtual
  InitDefaultPropertyValues(false) is a verified empty source method.
  Source GameObject2d.Disposed=false; original AnimatedGameObject.Init
  on real native loaded Animator (no eager Reset, play or substituted
  animation), actual Animator2dData.Init and source-backed typed event
  owner. Native Wave v4 AnimMarvelMessageOps gate/canDeliver/deliver
  retains exact actor, original kind/custom/value, actual scene gate;
  literal known absent original subscriber is owner-qualified, not an
  unknown silent skip. Source play uses numerical CurrentAnimationID
  replay and actual previous frame/delay; physical source resource
  views with same authenticated backing/palette accepted only through
  actual typed owner. Base setters preserve Dirty and InitialPosition
  before initialized, source Active collision invalidation, exact
  visibility-group Reset, source animator message flags/facing/color;
  GameObject2d.Tick hits/actual network gate, PostTick sector
  nearest-even Math.Round.
- Source Actor2d.CreateBody produces actual native embedded Character
  body from actual CollisionBox unless exact Rectangle.Empty, actual
  source collision mask/type, camera offsets, position then RigidBody
  Reset. Actual source FSM Init and AddStates callback. RigidBody.Reset
  physical prior/intermediate position, acceleration/speed/max/nullable
  decay and factor reset, collision/linked/prediction source calls;
  source Enabled invalidates rigid/game object before actual field
  write, disable cleanup. Actor2d.Active distinct, original prediction
  transition only false→true; Position source native body + animator
  + actual shadow floor (body field or active point-floor when disabled)
  + real overlay/equipment native coordinate. Source Character flipping
  chooses actual authored flip clip before field write; source Visible
  sets real animator, shadow and actual overlay/equipment visible gates.
- Character.Init exact source order: real common overlay animator and
  component list Add/Owner callback, typed indexed/standard Flash and
  three source pulse calls, all 16 original AnimationID source bindings
  (empty ID distinguished from absent clip, not fallback), actual
  overlay typed v4 receiver, embedded DamageTaker/Freezable/
  Pushback/Shakable owner setup, source effective shadow(s), actual
  trail/flash/equipment, actual global pool calls and ordered
  Components.Init. Source full Character.Reset direct actual base+
  RigidBody, original ordered component Reset, status/trail/flash/
  shadow owners, actual HealthStat reset behavior (BasicHealthStat
  direct clamp, source Player override false, previously installed
  actual fixed HeroInfo stat still owned across reset), Freezable
  StopFreeze, Pushback/Shakable, hit/attack/grab/sync/armor source
  state, explicit original regen condition, selected source palette.
  Source GameObject2d.PostReset is verified empty; Character visits
  real ordered component PostReset.
- Direct common actual source frame ordering: FSM.PreTick change gate,
  exact ordered components; Character.Tick shadow toggle / actual
  delayed message owner / previous ground, trail, flash, equipment,
  timers, ground detection from real correction + actual body scene
  and displacement, component list, Animator typed Tick / original
  FSM.Tick, native real DamageTaker/Freezable timers incl native v4
  frame flags, Pushback/Shake, shadow/status/turn/armor. Actual
  Actor2d/Character.PostTick source sector, FSM, actual pending/native
  physical body position, landed Z speed, real grab/hop/overlay/
  components/shadow. Native Character.DetectStep uses actual signed
  terrain point scan and source PlayfieldCollisionType. No synthetic
  geometry or collision floor.
- Native hero materializer now embeds this common actor; directly
  executes inherited source common Init, Reset and PreTick/Tick/
  PostTick, rather than broad whole-common callbacks. Exact source
  class-specific Player.Tick early/suffix and reached current hero
  CharacterInfo gate remain explicit source visits. Concrete native
  body source class adapters for original 41/46 AddStates, same
  actual source FSM, external health stat attach/reset, known scoped
  source virtual getters, actual source air-grab vs ordinary gravity,
  native position/active/flip/force-sync. Source Player.IsOnGround,
  IsFrozen, IsKO and IsFlying first-live reads use actual common
  body/retained stat fields, not guessed controller input. Actual
  source KO/Knockdown/Hurt and CanCurrentlyDoDamage/CanBeFrozen
  typed dispatch on true native Character; unimplemented *reached*
  later combat calls fault instead of stock substitution. Source
  states8/9/later now require actual implementation when reached,
  not as fictional prerequisites for initial source construction.
  Native actual cinematic source identity and hidden field saved
  beside currentCutscene pointer; clear at actual release/state1
  destructor and source Player.Reset hidden flag.

## Actual source/runtime evidence and verification boundaries

- Asset helper reported **actual Xemu guest original AttackList.Init**
  PASS using the shared AnimatedBase: real 576 mounted attack records,
  43 source AddPool requests, 3 registered native persistent source FX
  pools ×16 = 48 actual initialized detached FX bodies. The real global
  owner distinguished source typed resource/physical animator backing,
  source Init, actual pool registration. No actual FX playback/message/
  combat or hero admission claimed by High. Asset owns concrete FX
  factory and guest evidence.
- Actual Stage01 full typed original Scene2d census (UBSan): source
  Character.Init requests 12 `FX\SpawnBin` DeathFX pools, 224
  `FX\HealthRegen` HealthRegenFX pools, no nonempty PreDeathFX.
  Source exact AddPool(size5,persistent=true) irrespective of regen
  activation; same actual keys deduplicate by original owner. Scoped
  Nova and Spider also source HealthRegen key. SpawnBin is actual
  ParticleFXReadWriter and strict ParticleSystemProject, not regular
  FX; Asset building exact source owner. Do not report these pools
  complete from census.
- Actual Nova original body/globals and actual native v4 converted
  animator parse: host C -Wall/-Wextra/-Werror + UBSan explicit fixture
  checks source common CreateBody/Init/Reset, actual 16×16 native box,
  source mask, actual animation binding and overlay, source HealthRegen
  request, source non-reset current HP1, source gravity800/max−1800,
  typed owner binding and denied absent owner. 24 fixture component
  observations only. This unit test uses host parsed data-only asset
  and fixture owner callbacks; NOT physical GPU backing, real selected
  participant, live component ownership or native guest player.
- Latest common actor/base and updated body materializer/first-live/
  spawn service compile warning-clean against actual Wave opt-in v4
  native headers, scene membership/pooled patches, Asset and Mission
  source APIs. Actual source census and earlier all 15 CharacterInfo/
  source attack/setting tests remain source-only. No helper XBE build,
  no native room actor mount or selected hero movement claimed.

## Exact remaining product gaps

Mission actual concrete native Enemy/Rusher/Shield/Beetle/Breakable
constructors and subtype Init/Reset/Spawner/attack owners must instantiate
the common carrier with real accepted source occurrence, effective class
properties and physical same-scene native membership. Source common
calls still require actual component ownership: Flash pulse/renderer and
shadow/trail/status list with complete actual resources, real source
typed animation handlers, message/links/groups/position/scene/network
owners, real data-backed global pools incl HealthRegen/SpawnBin, concrete
Enemy/Boss/Breakable source-specific handlers at their reached visits.
Do not supply generic success callback for any of these.

Hero materializer still requires actual retained selected fixed HeroInfo/
CharacterInfo/participant and body resource leases (including actual
native menu/control and class source Player.Init subtype), source actual
Player Tick early/prefix/suffix component operations, real controller
source inputs and actual current Scene owner. Common actor implementation
provides inherited field/order/physical routines, not a fake complete
product provider. Source class-specific later Jump/Fall/combat gated
on actual reach. Actual native room admission/render/screenshot and
first controllable hero remain unverified.
