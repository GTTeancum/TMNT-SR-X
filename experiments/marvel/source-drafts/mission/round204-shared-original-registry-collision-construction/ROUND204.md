# Original registry and collision-manager logical constructors

Source-only exact original ParisEngine GameObjectRegistry #17878 .ctor (18 IL bytes) and CollisionManager #13562 .ctor (129 IL bytes), actual reusable dependencies of Scene2d constructor R203. Original ParisEngine.dll SHA ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. No actual allocation, resource/state/actor/physics/native/root/guest/held activity.

## #17878
- IL0000–0006 actual System.Object nonvirtual base ctor.
- IL0006–0011 actual typed original parameterless TypeSpec1362 ConcurrentDictionary<Guid,GameObject2d> ctor, then field store registry.objects 0x27a9. This is the exact retained map used by original #17879 ClearAll/R197; not replacement regular Dictionary, invented registry identity, or registration of an actor.

## #13562
Actual original pre-base field initializers (fresh allocation callback per occurrence, no reuse/cached object):
- IL0000–0016 original ListOfUnique<RigidBody> TypeSpec1202 _activeRigidBodies 1fbe, HashSet<RigidBody> TypeSpec1207 _invalidatedRigidBodies 1fbf.
- IL0016–0042 four fresh original ListOfUnique<GameObject2d> TypeSpec1205 in order _attackerCache 1fc2, _defenderCache 1fc3, _enemyCache 1fc4, _friendlyCache 1fc5.
- IL0042–0059 original HashSet<GameObject2d> TypeSpec1206 _invalidatedObjects 1fc6, actual List<Int32> TypeSpec1009 capacity constructor(8) into _victimVulnerabilityBoxCollisionsDetected 1fc7. Original capacity not initial count or hardcoded authored entities.
- IL0059–007a new same original ListOfUnique<RigidBody> TypeSpec1202 into _cacheNeedTest 1fc8 (distinct from active), new original Dictionary<CollisionFlag,ListOfUnique<RigidBody>> TypeSpec1199 into _cacheCollisionType 1fc9, actual new System.Object mutex into _threadLock 1fca.
- IL007a–0081 nonvirtual System.Object base ctor after all eleven field stores. No CollisionManager.Init #13533, no Reset #13534, no bodies inserted, no dictionary flags initialized in this constructor. R200 and R195 are actual independent later methods on these retained fields.

Original type signatures decoded from authorized assembly metadata. Explicit typed constructor callbacks retain exact original source collection type and field identities. Existing R203 actual source Scene constructor can bind these helper bodies only on genuine original new-object occurrences; no actual provider or binding here. No substitute map/collection/solver. Missing callback or null original constructed ref fails incomplete; same actual constructor incarnation checked before/during calls and after.

Host GCC C11 Wall Wextra Werror UBSan PASS33. Exact abstract constructor trace before/after base, typed allocation/publication order, all eleven distinct abstract constructor objects, repeated source type separate constructor occurrences, List<Int32> capacity8, failure at every reached operation, null result/dynamic ownership revoke and stale constructor or manager identity. No actual allocations or body/state operations. A fixture source return means only its abstract callback sequence completed, not any actual game object's construction.

Compile from this directory:
    m=..
    cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I "$m/round160-shared-original-scene-get-player" verify-original-registry-collision-construction.c -o /tmp/verify-r204 && /tmp/verify-r204

Uses actual common R160 source reference/result type. No duplicate R197/R195/R200 field lifecycle or scene-specific code.
