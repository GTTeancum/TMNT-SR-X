# R234 — shared original CollisionManager.Init direct ListOfUnique source dependency

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual #13533 (84 IL bytes), ordinary #13169 Scene.Init dependency
already recovered R200. Standalone independent logical collection
method only; no Scene Init/resource continuation invoked.

Original method order unchanged: IL0000 actual _cacheCollisionType
Clear; actual original CollisionFlag TypeDef0x02000a3e/Enum.GetValues/
typed Enumerable.Cast/actual enumerator, source MoveNext. Each
actual Current flag, fresh manager cache dictionary field at IL002f,
key retained, actual newobj TypeSpec1202 ListOfUnique<RigidBody> at
IL0035, original dictionary Add at IL003a using exact dictionary
captured before newobj. No hardcoded flags, actual rigid bodies or
physics; normal original enumerator finally Dispose retained.

Exact optional R200 two-file patch directly composes each actual
typed newobj through R231 #13570 original generic ctor. Actual
genuine receiver/ctor occurrence, closed TypeSpec1202, same manager,
enumerator occurrence, retained map and actual enum key require
qualified provider. Explicit typed binding failure never invokes
legacy callback; absent retains prior genuine typed owner callback.
No original dictionary mutation except source callback contract.
R200 Scene.Init actual-view receipt and later resource/actor
owners unchanged and uninvoked. Exact R197 neutral rebind prerequisite
patch independently replayed (header SHA22cfaa7b5b8664677453311f9b930102697547869d532ac539a44f88353a5dfe).

R200 header predecessor SHA256
eda54420ce1b13e9ca598147a6d2ef511385d2b7ff8c9cba12eb7dbc735e2cd8,
patched 1ebb973dfd06d83b93a64b9fd18c681e6b22341ee6d75b2696576f4b9e3345d1,
patched fixture 613cfacb99c5ade71b442974fdab6fbe348f8418817c120d4fda3023b1512355.
Exact zero-fuzz byte-identical replay. Original files unchanged.
No actual Scene/body/actor/collision/collection creation, identity,
physics/graphics/asset/resource, root/native/guest or held operation.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
r=$(mktemp -d)
q=$(mktemp -d)
cp "$m/round200-shared-original-scene-init-before-reset/"{marvel_original_scene_init_before_reset.h,verify-original-scene-init-before-reset.c} "$r"/
patch --batch --fuzz=0 -d "$r" -p1 < "$m/round234-shared-original-collision-init-unique-list/0001-collision-init-shared-unique-list.opt-in.patch"
cp "$m/round197-shared-original-scene-reset-prefix/"{marvel_original_scene_reset_prefix.h,verify-original-scene-reset-prefix.c} "$q"/
patch --batch --fuzz=0 -d "$q" -p1 < "$m/round200-shared-original-scene-init-before-reset/0001-shared-scene-object-rebind.patch"
for spec in "$m/round234-shared-original-collision-init-unique-list/verify-original-collision-init-unique-list.c" "$r/verify-original-scene-init-before-reset.c" "$m/round231-shared-original-list-of-unique/verify-original-list-of-unique.c"; do
 gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I "$r" -I "$q" -I "$m/round160-shared-original-scene-get-player" \
  -I "$m/round162-shared-original-scene-spawn-lock" \
  -I "$m/round166-shared-original-scene-repopulate-groups" \
  -I "$m/round168-shared-original-scene-cache-reset" \
  -I "$m/round172-shared-original-scene-screen-visibility" \
  -I "$m/round199-shared-original-scene-init-prefix" \
  -I "$m/round182-shared-original-collection-id" \
  -I "$m/round231-shared-original-list-of-unique" \
  "$spec" -o /tmp/verify-r234
 /tmp/verify-r234
done
```
PASS45 new: three abstract enum keys, each genuinely distinct typed
constructor token, original dictionary capture before newobj
(abstract provider changes its current map within ctor, Add still
uses retained prior map), all callback failures and original
enumerator Dispose, empty enum, rejected type/receiver/contexts
and no legacy fallback. R200 PASS66 and R231 PASS50 unchanged,
161 aggregate. No actual body/Scene/collection/physics or source
return proof, no actual Scene Init called.
