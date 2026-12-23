# High: selected CharacterInfo and concrete first live player paths

Source only. All listed files in this draft lane are intended under
`experiments/marvel/` with same basename; existing materializer files replace
the corresponding prior High draft. No original or converted assets, private
IL dumps, private decoded files, binaries, XBE, or generated package in Git.
Root owns source backup; Xbox owner owns product build.

## Exact manifest

- `cooked_stage01_character_info.c`
- `cooked_stage01_character_info.h`
- `marvel_stage01_character_info.c`
- `marvel_stage01_character_info.h`
- `marvel_stage01_native_first_live.c`
- `marvel_stage01_native_first_live.h`
- `marvel_stage01_first_live_settings.c`
- `marvel_stage01_first_live_settings.h`
- `marvel_stage01_native_body_materializer.c` (updated)
- `marvel_stage01_native_body_materializer.h` (updated)
- `verify_stage01_character_info.c`
- `verify_stage01_character_attack_source.c`
- `verify_stage01_first_live_settings.c`
- this `HIGH-FIRST-LIVE-REPORT.md`

Dependencies: existing High scene membership/pool/placement/body/source state
files; Asset's cooked body roles, native body resource registry (physical
animator backing), cooked attack catalog, GUID attack lease and native
`marvel_native_attack_owner.[ch]` + lineage verification; actual GameSettings
reader. No source fallback, no stock PlayerInit or TCHR dependencies. The
Mission common CharClass opt-in patch is distinct from these updated
materializer files.

## Actual source evidence

- Full original CharacterInfoReadWriter (#911) exact setter/list order, each
  typed ID wrapper, custom swap sounds, MoveListInfo, scalar enum/byte widths,
  nested SwapActionSettings and original Engine SpeedOnAxis three floats.
  Strict EOF on all 15 original CharacterInfo roots. Fields staged before
  success never constitute live publication.
- Actual Nova: 10,067 decoded bytes / 281 visitor fields; Spiderman: 10,498 /
  283 fields. Actual retained ActorTemplate + AnimationSetPath must match
  selected HeroInfo's independent body lease and actual loaded CharacterInfo
  owner; decoded names, recommendations, catalog order or host proof alone do
  not identify a live participant. Both have Idle/Walk/Walkstart/Sprint/
  Sprintend/Land. Nova Walkend nonempty, Spiderman authored empty. No invented
  walk-end fallback clip.
- Player's original SetupAttacks order: clear/append standard, finisher,
  heavy/full, air, tackle, dodge fallback only on actually empty ID, clear/
  append powers, special, sprint passive, clear/append parries; Nova clears/
  appends NovaForceAttacks, Spider actual WebUsingPlayer/Spiderman captured/
  grazed (MeleeAttackStats), swinging kick and delivered (PlayerAttackStats)
  with source asserts. Generic Player getter MethodSpec #0x49 PlayerAttackStats,
  #0x46 MeleeAttackStats. Body calls actual global Asset NativeAttackOwner
  Getter/Init (first final GUID/native emitted row lineage, not source ordinal)
  rather than caller-synthesized pointers. Preserve genuine empty/missing
  null and fail on wrong typed class after real getter behavior.
- Actual Player.Init invokes PlayerThrownOnOthers named getter at exact source
  boundary; native pointer must equal retained resource lease, actual player
  subclass type. Player.Reset after Character.Reset invokes actual
  PlayerGrabDetection named getter; genuine null yields no GenerateDamageInfo,
  found must match exact retained resource and actual component visit. No
  stock damage evaluator use on sentinel/unsupported native attack fields.
- Original PlayerHealthStat ctor owns same actual participant/fixed-index
  HeroInfo; initial read to real setter clamp (prologue minimum1, otherwise
  source _minHP default0), real DamageTaker.HealthStat attachment; subsequent
  reads/writes repeat actual fixed HeroInfo getters and validate identity.
  Native Character HP fields mirrored from actual retained source stat, not
  independent MaxHP150 spawn default. Runtime source damage consumers must
  use these APIs; stock native Character direct HP mutation is not qualified.
- First actual owner Activate(null,null,0), same source indexed view and
  HeroInfo palette getter, true active camera horizontal direction,
  exact GameSettings windows and backing fields, original Active setter,
  all source action backbuffers, authority-gated SelectActivatedState
  source9 iff actual position Z > actual native seeded floor else source5;
  Stop real swap FX/trail and original optional slow effect. No different
  TeamHelp or hero-swap branch claimed.
- Direct real native dispatch for source states 0/1 (previous round) and now
  3(Inactive), 4(DelayActivation), 5(Idle), 6(Walk), 7(Sprint), 10(Land).
  Concrete source CharacterVT overrides IdleAnim and KO/Knockdown/Hurt
  source state ordinals plus actual PlayAnimation; no stock enum mapping.
  Land source actual selected LandAnimation and duration, WebUsingPlayer
  resets real WebSwing state via its component owner after base.
- Source HandleMovement(dt,true,true) is now direct true native body writes
  for nonflying (also source air acceleration branch), exact GetDirection
  gate HasControl, selected CharacterInfo speed*actual movement factor,
  grounded walk/run acceleration vs aerial JumpMoveAcceleration, last
  movement flip, actual authored empty TurnAnim for scoped Nova/Spider,
  read cap.z after reached turn, direct x/y cap and source exclusive X-else-Y
  reversal. No direct raw pad/stock input mapping, no guessed neutral if
  controller source unavailable. FlyingHelper update is actual separate
  callback only if reached. Idle/Walk/Sprint exact ordered original predicate
  and method calls; special/swap/attack and sprint component operations require
  real source implementations if reached.
- Original AnimatedGameObject.PlayAnimation re-enables actual message gate
  from typed field and Character chooses real available flip clip. Actual
  Animator2d.Play compares numerical CurrentAnimationID (not name string)
  for replay, retaining old frame/delay on keepFrame. Use actual loaded
  native animator, fail on missing clip instead of stock animation zero.
- Original complete GameSettings exact typed read yields HeroSwapAttackLink
  window1, CancelIntoPower window0.35, JumpMoveAcceleration1600, reversal
  factor0.8, SprintDeceleration1200, SprintMinimumDuration0.25 and
  SprintMaxVerticalSpeed24. Live owner must tie exact retained accepted
  source to same class GameSettings owner.

## Verification boundaries

Actual original assets remained private. Host `-Wall -Wextra -Werror` +
UBSan full CharacterInfo test passed 15/15 authored roots, each exact EOF,
last-byte truncation, one-byte trailing, rejected visitor, insufficient
storage no publication. Actual owned Nova/Spider body + selected CharacterInfo
+ complete original AttackList source reference pass: Nova 15 found / 1 empty,
Spider 14 found / 2 empty, both authored dodge fallback, zero missing/wrong
class. This is source resolution only, NOT live attack Init; Asset's separate
native TATK mount proves actual typed native rows, global FX pool registration
still needed. Settings actual typed read and truncation rejection passed UBSan.
New materializer, first-live and spawn service code is warning-clean host
syntax against actual native headers and latest Asset native resource/attack
owner interfaces. No successful native body materialization or XBE run
claimed by this helper.

Remaining production blockers: actual source GameObjectPoolManager body/FX
pool ownership + global Init; actual selected live participant roster and
source controller/action owner; exact live body resource registry including
native global GrabReaction menu/control Init+Reset and physical backing;
actual Actor2d/Character/Player subtype init/reset component dispatch, real
DamageTaker stat link, source actual WebSwing/rope owner, actual source
Jump(8)/Fall(9) implementation (mandatory source provider), source remaining
combat/vtable methods and exact room publication; real source active Scene
and actual physics/frame execution. The first-live methods require genuine
global owner pointers, real allocation membership and same current native
room; do not provide fixture success or stock fallback. This round does not
claim controllable guest or complete player implementation.
