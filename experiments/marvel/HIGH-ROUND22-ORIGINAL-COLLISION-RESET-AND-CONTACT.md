# Round 22 – Original CollisionManager.Reset and source body contact

## Source evidence, no source substitution

Original user-supplied ParisEngine.dll method metadata/IL establishes:
Scene2d.Reset invokes actual source layer Reset before Playfield.Reset, then
DamageDisplay.Reset then CollisionManager.Reset. CollisionManager.Reset
clears _activeRigidBodies and all _cacheCollisionType dictionary value lists;
clears attacker, defender, enemy and friendly lists; sets CollisionPeakTime
and totalCollisionTime to double 0 and _totalCollisionCount to int 0; outside
Editor mode calls UpdateBodiesCache and TestBodyCollisions. It neither clears
_cacheNeedTest nor pending invalidated body/object lists. In Editor mode it
does not reset the TestBodyCollision counters (does not call that method).
Actual collision Reset is NOT a physics Tick, displacement, Camera collision,
or attack cache update.

Original TestBodyCollisions and SolveCollision IL establish the ordered actual
source body-mask/type tests, actual prior position and lazy quadrant, Y then X,
positive minimum intersection checks, actual owner OnCollision, source target
CollisionType bit1 and mover.CollideWithTiles & target.PlayfieldType guard,
floor/ceiling previous top/bottom fall-through handling, target previous
displacement and per-axis DisableRepulseOnX/Y, source PlayfieldCollision,
PushedAgainst, exact source linked-child condition, and final source body
Position and actual owner Position setters. Original RigidBody.Position reads
and writes the same Vector3Displacement.Position. The exact original setter
only invalidates its quadrant when actual X or Y difference exceeds
Single.Epsilon, retaining earlier invalidation. Original RigidBody.DoCameraCollision clears CameraCollision then returns when
mask bit1024 absent; actual Pickup.Reset and Trigger.Reset have no camera bit.
The existing Pickup direct adapter is corrected to source guard and actual
owner.Position fallback (for any later true camera bit). Original Character and Pickup
inherit GameObject2d.OnCollision return true and HasCollidedWith empty; only
Projectile and Trigger override OnCollision in actual Game.exe/ParisEngine
metadata. Source contact count is incremented before actual HasCollidedWith.

The actual Stage01 typed actor census is 211 Enemy/rusher/shield/Boss class
rows, 13 Breakable/CubeBreakable, 9 Pickup and precisely 3 original
SoundTrigger. All 13 current Breakable IsPlayfield false (the actual source
true branch is guarded by Mission). Original Breakable true branch would set
CollisionType129 and PlayfieldType131; new exact source body PlayfieldType
setter retains CLR ctor0 for current actual source. No fake repulse when
real source target type/tile gate is false.

SoundTrigger is a distinct Trigger subclass, NOT Actor2d. Original Trigger.Init
constructs real RigidBody(owner,Zone), sets actual position, clears targets,
calls GameObject2d.Init. RigidBody ctor has PreviousPosition0, type/playfield
type0, mask and tiles65535, CanGoUpThroughFallThrough true; Trigger.Reset does
NOT invoke RigidBody.Reset; sets Enabled true, type16, mask2, tiles0, then base
Reset. Trigger.OnCollision invokes virtual DoTrigger(other.Owner) then returns
false. Original Trigger.DoTrigger sends source message11 NULL to non-null other
owner, and TriggerOnce may deactivate (all actual source three repeat).
SoundTrigger override uses source PlaySound actual SoundID channel -1 after
base (all actual TriggeredBy empty). Original active RigidBody.set_Enabled
queues rigid and GameObject invalidation; false clears source collision
correction/link cleanup before storing Enabled. Actual original Scene01 has
zero RoomExit; no fake extra Trigger. Mission owns the actual native three
Trigger sidecar/Init/Reset/virtual dispatch; this lane exposes explicitly
authenticated current Trigger-body ref adapters to the actual common collision
domain. Do not also install old separate sound_contact_phase shortcut.

## Implementation

* marvel_source_collision_cache.[ch]: actual list Reset with retained pending
  invalidated/cacheNeedTest lists and exact timing/collision count fields.
* marvel_source_collision_frame.[ch]: actual original frame Reset after
  authenticated source cache bind to exact same Scene/room generation and
  logical GameObject cache. Full original TestBodyCollisions when not Editor,
  with actual ordered cache and source solver; failed partial Reset sticky.
  Both Reset and Tick retain actual TestBodyCollision count outputs.
* marvel_source_body_contact_solver.[ch]: source SolveCollision arithmetic
  and actual source operations. Missing reached link owner fails; no fake
  link, no omitted genuine collision/trigger.
* marvel_stage01_native_common_actor.[ch]: actual retained RigidBody
  PlayfieldType constructor/source setter, source link flags/displacement,
  source CanGoUpThroughFallThrough, exact source body pushed-against allocation
  ref in addition to native compatibility pointer. Original reset/tick clears
  exact source ref when original setter writes null.
* marvel_stage01_collision_domain.[ch]: direct real existing Character and
  Pickup source body contact and original inherited owner callbacks. Actual
  source Trigger separate body domain via attached independent authentic
  current Scene/member owner; only native OBJ_MARVEL_SOUND_TRIGGER accepted
  by that route. Actual source rigid invalidation and logical physical
  invalidation, pose/commit/phase, exact Trigger virtual OnCollision false
  after real DoTrigger callback. Capacity >= actual common capacity +12.
  Original linked-child owner remains required only if source link operation
  is genuinely reached. No cast from Trigger/Pickup to Character.

## Tests and status boundary

All five changed runtime C modules and dependent common/hero/body-materializer
modules host native-header C11 -Wall -Wextra -Werror syntax PASS with actual
source native SoundTrigger enum and invalidation hook. Explicit UNIT ONLY
verify_source_collision_reset_contact.c rebuilt and passed UBSan: exact
source reset list/timing controls, preserved pending invalidations/need-test,
wrong room generation rejection, real source SolveCollision arithmetic on
nonplayfield/normal repulse/disabled repulse/fallthrough/link-attach fixture
controls. This is not a guest actual full-room contact proof.

Actual preceding guest work is independent: all412 source native actors and
reverse417 layer sequence passed; HeroV5 actual class source attachment and
PostTick passed, without selected PlayerInfo/Story consent/input. The current
complete original CollisionManager.Reset proof must bind genuine source body
cache before original source Init, actual three SoundTrigger bodies, logical
cache and actual source direct frame adapters. Mission/Xbox informed; no full
native selected movement or gameplay is claimed here.

## Exact source manifest

All same basenames under experiments/marvel/; host test is unit-only and not
linked into product.

* marvel_source_collision_cache.c
* marvel_source_collision_cache.h
* marvel_source_collision_frame.c
* marvel_source_collision_frame.h
* marvel_source_body_contact_solver.c
* marvel_source_body_contact_solver.h
* marvel_stage01_native_common_actor.c
* marvel_stage01_native_common_actor.h
* marvel_stage01_collision_domain.c
* marvel_stage01_collision_domain.h
* verify_source_collision_reset_contact.c
* HIGH-ROUND22-ORIGINAL-COLLISION-RESET-AND-CONTACT.md

No original binaries, asset bytes, converted artifacts or private receipts.
