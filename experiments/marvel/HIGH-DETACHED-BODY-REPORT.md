# High lane round 3 — detached native Player common lifecycle

New source paths under experiments/marvel/ (private branch, no asset or
binary publication):

- marvel_stage01_native_charclass.h
- marvel_stage01_native_charclass.c
- marvel_stage01_native_player_states.h
- marvel_stage01_native_player_states.c
- marvel_stage01_native_body_materializer.h
- marvel_stage01_native_body_materializer.c
- marvel_stage01_native_body_spawn_services.h
- marvel_stage01_native_body_spawn_services.c
- verify_stage01_native_charclass.c
- verify_stage01_native_player_states.c
- HIGH-DETACHED-BODY-REPORT.md

The native CharClass projection consumes full retained typed body
fields (collision/camera/walk/run, exact animation/sound IDs, authored
MaxHP, vulnerability depths, impulses, knockdown, FX flags) and actual
GameSettings gravity. Unserialized native carrier fields require explicit
original effective class/constructor/getter proof; no fillClass/TMNT
defaults. Host pure projection with actual privately decoded Nova and
Spiderman plus full actual GameSettings passed -Wall -Wextra -Werror +
UBSan: both actual 16x16 body, walk140/run320, gravity800/-1800, authored
MaxHP150. Extra missing runtime inputs are explicit unit fixtures, and
the live source lease/proof gate rejects them. This is not a native
body allocation/readiness proof.

Concrete detached native Player owner uses sceneObjectsAlloc with
stable Player-first wrapper, independent allocator generation and actual
Asset BodyLease/native resource registry. Compiled warning-clean host
syntax against exact native source/ABI, full typed Asset interfaces and
patched High membership/PlayerIndex. Native ObjectVT routes original
typed phases; the actual source class-supplied CharacterVT is checked,
retained and source state0/1 dispatch replaced with concrete
source-faithful implementation. It does not use stock playerInit,
playerSpawn, TCHR defaults or stock PlayerVT. Actual native Animator
instances are bound to exact qualified primary/overlay, special HUD,
player indicator and two distinct swap instances. Actual source
Silhouette label index is retained separately from mapped physical
palette view. Source Character.Init clip IDs resolved through real
owner. Original Player.Init overrides KnockdownThreshold with actual
GameSettings QuickHitCountForPlayerKnockdown, sets blink flag and exact
source backbuffer logical counts (Nova8/Spiderman10, not stock6).
Actual GrabReaction content and ButtonToPress are the independently
returned global owner objects from source LoadContent(global=true,
forceReload=false); real menu Init/Reset provider must use those exact
objects, not fabricate clones. Real PlayerThrownOnOthers native typed
attack must be mounted; no ordinal or guessed attack.

Source original lifecycle proof from actual managed IL: GameObject2d
set_Scene unregisters prior then stores/registers new even same room;
Disposed setter stores flag, true additionally UnlinkAllMessages, Scene
null, Creator null, actual DateTime.Now; false has no further effect.
Native materializer implements this concrete sequence using actual
registry/message/clock providers; retains actual time across repeated
pool admission. BaseSceneObject stored separately. Source Actor2d.Active
real body setter/invalidation and cleanup; no raw synthetic deactivation.
Source global PoolObject before Init, actual initialized at ParisObject.Init;
Disposed(true), Active(false) and non-saveable before pool owner appends.
No physical membership or participant created until High original
placement path.

Source FSM Init/ChangeState and Player.AddStates IL: Nova 41 state
slots, Spiderman inherits WebUsingPlayer four plus its one =>46;
source wait0/cutscene1/idle5/walk6/sprint7/jump8/fall9/land10.
Original StateWaitForGameToLoad and StateCutscene constructor/tick/
destructor concrete native implementation preserves source gravity,
actual body setter plus explicit invalidation, CanBeHurt, live
cutscene lock and .1s timer, ordered expiry and source state5 request.
Separate host fixture unit test passed strict compile/UBSan for source
branch/order, including actual CutsceneCollisionsEnabled setter
invalidation then separate destructor's repeated body setter/invalidation.
No live gameplay proof.

Original SetPlayerInfo now direct common source reference ordering:
fixed and alternate actual HeroInfo from retained PlayerInfo, then
CharacterInfo getters, actual palette reads per primary/overlay and
same-data mapped native views (do not replay animator), actual JustSwapped,
PlayerID HUD animation, cached energy/ammo reset, original fixed-health
Stat install, SetupAttacks and Activate provider. Native spawn services
route High placement actual same-room actor identity to this owner,
using actual source virtual state mapping, cached typed info and real
post-body displacement. Actual reset path preserves source component
callback boundaries, native Player HUD/swap resets, source Init/select
state and actual Nova reset timer/Spiderman web reset hooks.

Remaining blockers: live Asset registry completeness (actual mounted
native attack and original global Menu/controls and retained sheet draw
owners), actual complete typed class dispatch for source states 3..10
and reached remaining methods, real component/constructor/Character.Reset
and Player.Reset prefix/suffix callbacks, actual PlayerInfo roster,
health/SetupAttacks/Activate, actual global native pool creation and
retirement owner, actual authored room and product startup. Materializer
refuses missing class dispatch or actual independent source leases;
it has NOT been exercised with a genuine live materialized actor, no
XBE build/run from this helper, no stage mount/render/movement claim.
