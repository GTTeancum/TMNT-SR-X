# High lane: genuine Stage01 native placement ownership

Round 2 source drafts against original private work branch. These compose
with Mission's actual adopted room owner and Max's actual typed
CutsceneNode/Intro cast owner; they do not create a fake product startup.

## Source changes and patch ordering

Apply `scene-native-membership.opt-in.patch` first, then
`scene-native-pooled-player-admission.opt-in.patch` to the isolated copied
engine. The latter is specific to real pooled Player bodies and replaces
the dormant generic body-only seam on this product path. Max's
`stage01-native-cutscene-node-kind.opt-in.patch` applies afterwards with
zero fuzz (line offset only). Default sceneAdd still publishes legacy
views exactly as before. Actual pooled players now enter the native
physical actor list without creating a new controlling seat or authored
Level object row. Product PlayerIndex is an explicit native field bound
to the actor's actual placement identity, not a global selected index.

- `marvel_stage01_native_placement.[ch]` implements the scoped actual
  original Scene2d.SpawnPlayer visit for the live Player0Spawn marker,
  verifies its authoritative typed native member, native current room
  generation and adopted map, then actual source eligibility and original
  fixed-slot template selection. Its existing original
  `marvel_spawn_participant` sequencer preserves sequential AddPlayer
  calls. Actual local typed pool selection is oldest DisposedTime
  (strict <; first on tie), exact original growth request and reentrant
  retry/lock, native source member append, source layer set_Scene and BaseSceneObject=false, actual original Disposed(false) setter,
  InitialPosition/StartActive, creator clear, conditional Init, post-Init
  source Scene attach, Reset/PostReset/Load/JustSpawned. No generic
  sceneSpawnPooled, playerInit or gameSpawnPlayer. A changed physical
  position isn't repaired by overwriting it after Reset.
- After actual physical admission and source lifecycle, native
  actor identity is minted from the actual native member incarnation,
  true PlayerIndex is written and the already-captured seat/fixed slot is
  published. Original SpawnIn policy uses true physical XY and signed
  point floor from exact room map copy, native live Z and drop field,
  real cached cutscene identity, actual virtual SetPlayerInfo/state/audio
  providers, and genuine post-body displacement. Only then original
  final live Active loop and one actual PlayerInfo spawn notice. No
  rollback/retry of partial source effects, no stock Player* notice.
- `marvel_stage01_selected_template_provider.h`: actual retained
  PlayerInfo/HeroInfo readiness, selected fixed CharacterInfo's exact
  authored ActorTemplate, true empty branch on unavailable selected
  CharacterInfo, original beyond-list default only; cannot substitute
  StageData recommendations or another character. Actual provider
  failure is not a genuine normal empty/refused result.
- `marvel_stage01_native_pool_registry.[ch]`: exact retained source
  template input/lease, actual native global pool pointer, stable native
  allocation generation, real materializer owner and actual recorded
  DisposedTime. Re-observes selected CharacterInfo key and live native
  asset/allocation/pool/retirement before accepting. On actual global
  factory completion publish the template and native materialized
  allocation. On actual source Unspawn update recorded DisposedTime;
  full Uninit retires exact allocation generation, not the room member
  token. An inactive reserve is retained with real PlayerInfo attachment.
  No typed body parse alone authenticates native materialization.
- `marvel_stage01_native_placement_owner.[ch]`: concrete composite
  context adapter routes Mission's actual active room/typed marker,
  actual retained roster selection and High's actual global native pool
  proof to the placement visit, plus separately bound real remaining
  native lifecycle operations. Exposes
  `marvel_stage01_native_owner_active_scene` /
  `marvel_stage01_native_owner_visit_spawn` for Max and genuine floor /
  fixed-index lookups for actual product actor methods.

The Asset owner's complete actual typed Nova/Spiderman template reader
and full hydration/asset lease input descriptor are prerequisites for a
genuine native pool materializer. A decoded descriptor is not a body or
source-equivalent VT. The native registry's `owns_template_input` proof
callback validates that descriptor and independent retained resources;
`owns_materialized_body` plus true allocator generation prove actual
constructed Player. The original source global catalog/selection owner
must populate real selected HeroInfo records; this code never picks
recommendations itself. Product must supply real native class-specific
factory/Init/Reset/PostReset/Load/JustSpawned, SetPlayerInfo, FSM, actual
virtual Active/retention and original retirement timestamp operations.
None of these are filled with placeholder provider success. Mission
publishes the real room only after native Level/Stage, typed actors and
required dependencies are accepted, before ordinary Intro actor Tick.

## Host-only verification (00:50–00:55 ET)

`verify_stage01_native_placement.c` is explicitly a unit-only fixture:
actual patched native Scene, actual native physics, existing original
spawn/participant policies, true private verified Stage01 terrain section
as input, and isolated fixture provider services. It does NOT install an
actual typed Player, complete Stage artifact/room, or native Xbox game.
With -std=c11 -Wall -Wextra -Werror -fsanitize=undefined and
function-section GC, passed:

- serialized cast position 272,746 rejected, actual native marker fixture
  at source-authored 272,744 accepted;
- dynamic selected-template gate, actual empty in-range has no default,
  actual beyond-list branch only; forced source branch doesn't skip
  participant/roster/template/CanCurrentlySpawn checks;
- oldest disposed native pool member, not first available; physical two
  native body appends with neither extra legacy seat nor authored row;
  conditional Init and all three source scene attach visits, layer BaseSceneObject write, exact sequential source lifecycle ordering;
- lifetime-bound actor identity/fixed PlayerIndex/participant publication
  before SpawnIn, signed point-floor query from private real terrain and
  actual physical XY; final two-body Active pass, one notice, duplicate
  receiver key genuinely refused, stale floor after native Scene free
  rejected. Provider callbacks remain test fixtures only.

`verify_stage01_native_pool_registry.c` is likewise unit-only:
strict actual native membership and allocation-generation/provider-
contract checks, a genuine observed pool miss before growth publication,
negative materialization and duplicate-row tests, recorded retirement
time changes including backward local time, stale generation rejection,
retire exact old allocation and template lease protection. Passed host
UBSan. Composite owner C host syntax passed with warnings as errors.
The patched native Scene, original policies and new placement C were
compiled and linked only into private host tests, not an Xbox executable.

No complete Stage, authored actor factory, actual native dual player
admission, XBE boot, rendering or movement is claimed by these tests.

## Round 2 source-only backup manifest

All paths are under `experiments/marvel/` in the private work branch:
- scene-native-pooled-player-admission.opt-in.patch
- marvel_stage01_native_placement.h
- marvel_stage01_native_placement.c
- marvel_stage01_selected_template_provider.h
- marvel_stage01_native_pool_registry.h
- marvel_stage01_native_pool_registry.c
- marvel_stage01_native_placement_owner.h
- marvel_stage01_native_placement_owner.c
- verify_stage01_native_placement.c
- verify_stage01_native_pool_registry.c
- HIGH-PLACEMENT-REPORT.md

No generated terrain, private decoded files, test binaries, original
assets or proof receipt data are part of this source backup.
