# R231 — original shared ListOfUnique<T> retained collection source

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Independent exact original generic collection prerequisite of R204
CollisionManager constructor (ListOfUnique<RigidBody> TypeSpec1202,
ListOfUnique<GameObject2d> TypeSpec1205), R200 CollisionManager.Init
and R195 Reset. No actual body/actor/collision/registry, no live
collection or source activation. #17882 collision/identity-generation
source remains external genuine provider, not accessed for this task.
Wave confirms no generic collection overlap.

* #13570 ctor (29 IL bytes): actual new List<T> TypeSpec885
  (generic T signature 151225011300), _list field (MemberRef0x909),
  actual new HashSet<T> TypeSpec1216 (15128291011300), _present
  field0x90a, Object ctor. Same actual runtime generic specialization
  and constructor occurrence; no guessed collection identity.
* #13564 get_Item (13): actual _list and supplied unchanged index,
  actual List<T>.get_Item. #13565 Count (12): actual _list and Count.
  No index clamp or typed-value fabrication.
* #13566 Clear (23): actual _list.Clear then freshly read
  _present.Clear. No substitute collection, no omission.
* #13567 Add (40): actual _present.Contains(T); found immediate
  return, absent actual _list.Add(T), fresh _present.Add(T) with bool
  discarded. No additional dedup or transactional rollback.
* #13569 Remove (41): actual _present.Contains(T); absent immediate
  return, present _list.Remove(T), fresh _present.Remove(T); both
  bool results ignored. #13568 PushFront (34): direct shared Remove,
  actual _list.Insert(0,T), fresh _present.Add(T), result ignored.
  No replacement with C identity comparison, synthetic repair or
  source result normalization. Provider preserves original generic
  collection equality and mutation semantics.

R160 representative and original common R182 typed value token
reused (only type declaration, compatible with canonical extensions).
Genuine T can be reference/null/value represented by its qualified
opaque typed source value, not a guessed actor pointer. Actual
generic type and retained list/set authority required. No runtime
binding or R204/R195/R200 changes. No actual registry/scene/body/
identity, resource, asset, graphics, physics solver, network,
native/guest or held activity.

Strict source-only host:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round182-shared-original-collection-id" \
 "$m/round231-shared-original-list-of-unique/verify-original-list-of-unique.c" \
 -o /tmp/verify-r231 && /tmp/verify-r231
```
PASS50 abstract callback checks. Constructor list→set→base, exact
fresh handles, original index including negative provider failure,
typed null token, actual Contains short-circuit, discarded remove/add
bool, direct shared Remove→Insert0→set Add, fresh list/set reads,
every constructor/PushFront failure and invalidation, Clear failure,
wrong typed value/Type/occurrence. No actual collection mutation,
actor or source execution.
