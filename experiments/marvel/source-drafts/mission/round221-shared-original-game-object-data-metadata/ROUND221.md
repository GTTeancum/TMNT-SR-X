# R221 — shared original GameObjectData default ctor and logical predicates

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Independent source metadata only.

* #16381 default constructor (36 IL bytes) is byte-identical initial
  field/base prefix shared by #16383/#16384/#16385: _goTemplate empty,
  Saveable true, SceneOwner empty, actual Object ctor. Extract actual
  reusable default constructor from existing R209 #16385 in one exact
  file opt-in patch. #16385 directly calls this then its existing
  actual GameObject and Saveable setters, no additional source writes.
  #16383/#16384 distinct template/type and actor/resource dependencies
  not invoked or modified; no SerializingScope changes.
* #16389 GameObjectData.ShouldBeRemoved (53): actual GameObject getter,
  actual MarkForRemove true immediately returns true; else actual
  PoolObject false returns false. True PoolObject reads fresh actual
  GameObject Active; active true returns false. False reads fresh
  actual GameObject KeepFromPoolRemoval, return inverse. No actual
  removal, unspawn, dispose, cache/tick mutation or synthetic actor.
* #16440 GameObjectLayer.IsNameInUse (13) actually only raw _objectNames
  HashSet<String>.Contains(name); other source input argument unused.
  No list scan or string identity substitute. #16444 actual
  _objectsToTick List<GameObject2d>.Contains(actor) (13), genuine
  nullable arguments passed unchanged to qualified actual collection
  semantics. No tick activation, additions, or changes to these fields.

Exact optional R209 header replay no-fuzz:
predecessor SHA256 fa9050b2c70e27d2e81d1df274abd25b7f746f76ab6aeaa160d17f0e35089e34;
patched SHA256 af3ce8bc8312ece5299ad1be4e551860c0286feba29d1184c718405340a799ca.
Independent byte-identical replay, original unchanged. R209 regression
PASS47. New GCC strict UBSan PASS42. Actual provider identity/ctor
occurrence, source field order, fresh actor handles each property,
all four short-circuit outcomes and callback failures/authority loss,
null actors and actual nullable membership inputs, failures leave
outputs unchanged. No actual data, actors, layer, scene, resources,
Save/serialization, graphics, physics, network, native or held work.

Reproduce:
```sh
m=experiments/marvel/source-drafts/mission
d="$m/round221-shared-original-game-object-data-metadata"
r=$(mktemp -d)
cp "$m/round209-shared-original-layer-object-insertion/"{marvel_original_layer_object_insertion.h,verify-original-layer-object-insertion.c} "$r"/
patch --batch --fuzz=0 -d "$r" -p1 < "$d/0001-game-object-data-default-ctor.opt-in.patch"
for spec in "$r/verify-original-layer-object-insertion.c" "$d/verify-original-game-object-data-metadata.c"; do
 gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I "$r" -I "$m/round160-shared-original-scene-get-player" \
  -I "$m/round167-shared-original-scene-object-insertion" \
  "$spec" -o /tmp/verify-r221
 /tmp/verify-r221
done
```
