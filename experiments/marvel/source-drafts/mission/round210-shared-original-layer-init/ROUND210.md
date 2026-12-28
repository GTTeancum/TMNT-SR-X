# R210 — shared original Layer construction and GameObjectLayer.Init

Independent source-only owner recovered from supplied original ParisEngine.dll
(SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805).
No authored stage name, synthetic layer/actor or live provider. Typed
constructor/allocation and virtual receiver calls require actual owner callbacks.

* #16466 and #16467 Layer constructors (18 IL bytes each): IL0001 empty
  Description backing field 0x040025c9, IL000c base Object ctor. Layer-argument
  overload does not read its argument at all. Both use one shared base method.
* #16403 GameObjectLayer ctor (51): IL0001 GameObjectComparer #16453 ctor,
  store _objectComparer 0x040025b7; IL000c actual HashSet<String> TypeSpec871,
  store _objectNames 0x040025b8; IL0017 List<GameObject2d> TypeSpec786,
  store _objectsToTick 0x040025b9; source Rectangle.Empty then actual
  CollisionLayerBounds backing field 0x040025c0; direct #16466 base ctor
  IL002d. No invented initialization of other fields.
* #16480 Layer.Init is one literal ret byte. #16404 GameObjectLayer
  get_GameObject2dList (17): actual Scene2d.Active #13031, if genuine null
  return null; else actual #13109. The latter's saving branch creates a
  temporary filtered list; its genuine return remains provider-owned, not
  assumed to be the backing list. This matters even though ordinary Init
  usually sees the non-saving branch.
* #16421 GameObjectLayer.Init (75): direct #16480 at IL0001; i=0; loop
  begins through Count at IL003c, fresh #16404 per Count. Body separately
  gets list/index/Data.GameObject #16387/ParisObject.Initialized; when false
  IL0022 repeats list/index/Data.GameObject and invokes the actual fresh
  actor's virtual Init at IL0033. Increment then fresh Count. No snapshot,
  filter, skip null, active-scene substitution, or retained stale actor.
  Source null getter is a legitimate return; its subsequent virtual list
  dereference cannot succeed. Host reports incomplete on such invalid
  callback path instead of inventing managed exception handling.

Reuses R160 representative and R172 common Rectangle type. Actual Playfield
#16526/R208 calls Layer.Init virtually, so a genuine layer dispatch must
select this override when appropriate. #16437/#16438 R209 remain separate.
No R208 modification or active dispatch binding. Remaining actual layer
constructor, type/collection/scene getter and actor virtual callbacks are
not claimed to have been bound or exercised.

Host verification (abstract callbacks only):
```sh
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I experiments/marvel/source-drafts/mission/round160-shared-original-scene-get-player \
  -I experiments/marvel/source-drafts/mission/round172-shared-original-scene-screen-visibility \
  experiments/marvel/source-drafts/mission/round210-shared-original-layer-init/verify-original-layer-init.c \
  -o /tmp/verify-r210 && /tmp/verify-r210
```
PASS 161. Tests original constructor order, every failing and invalidating
callback, wrong occurrence, literal base Init, changing Active/list/actor
identity between real source reads, already initialized actors, null Active
and list/data/actor, no stale actor call. No actual actor, layer, resources,
graphics, physics, game execution, native compilation, root startup,
CharacterInfo held operation or guest test.
