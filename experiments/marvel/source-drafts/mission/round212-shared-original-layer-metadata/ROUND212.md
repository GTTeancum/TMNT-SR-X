# R212 — shared original logical TileLayer dimensions and override metadata

Independent original ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.

* #16627 TileLayer.Width (22 IL bytes): IL0001 actual _tilemap field
  0x040025ec and ldlen; zero returns 0. Nonzero re-reads that field,
  reads row index 0, ldlen, conv.i4. Do not infer width from a different
  row, source file, authored dimensions, or rectangular map invariant.
* #16628 Height (9): same actual field once and ldlen→conv.i4.
  #16631 Size (20): direct original Width then Height each converted R4,
  construct Vector2. No scale applied.
* #16668 GetLayerRect (34): original zero origin; direct Width times
  fresh TileScale #16615, then Height times fresh TileScale; unchecked
  Int32 multiplication exactly preserved without C signed-overflow UB.
  This is a logical rectangle only, not body/collision/terrain generation.
  Relevant original #16435 GameObjectLayer.Reset captures actual
  Active→Playfield→CollisionLayer and calls this original method at IL0025.
* #16420 GameObjectLayer.set_OverrideCollisionBounds (76): captures
  _overrideCollisionBounds and requested nullable structs. HasValue
  mismatch unequal; both absent equal; both present actual Rectangle
  op_Inequality; only changed case IL003d stores requested raw backing
  0x040025ba and then calls #16414 set_CollisionBoundsDirty(true). Keep
  the actual Rectangle equality provider and original setter order, no
  writes on equality. No collision test/cache rebuild or change to physics.

Reuses R160 exact representative and R172 shared Vector2/Rectangle types.
No actual map allocation/read, runtime layer, body, root or terrain. All
metadata values and array field/row handles require genuine qualified
providers. No live native or guest run. Returned result left untouched on
provider failure; source null dereference not converted to fake empty array.

Strict fixture:
```sh
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I experiments/marvel/source-drafts/mission/round160-shared-original-scene-get-player \
 -I experiments/marvel/source-drafts/mission/round172-shared-original-scene-screen-visibility \
 experiments/marvel/source-drafts/mission/round212-shared-original-layer-metadata/verify-original-layer-metadata.c \
 -o /tmp/verify-r212 && /tmp/verify-r212
```
PASS 64: changing retained map handle and two scale reads; exact Width/
Height/Size/Rect order; zero width; null map or row and wrong layer;
all nine full rect call failures and invalidations; unchecked integer
wrap; all nullable override comparison combinations, write-before-dirty,
and each changed-path callback failure/invalidation. Abstract callback
fixture only. No physics, graphics, assets, actual layer/actor, source
startup/held CharacterInfo, native, emulator or actual gameplay.
