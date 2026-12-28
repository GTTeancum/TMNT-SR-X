# R236 — shared original Scene.Init direct PoolManager prerequisite composition

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Exact #13169 Scene.Init IL014c actual GameObjectPoolManager.Singleton
#12978, IL0151 callvirt #12980 Init (method flags 0x86 nonvirtual;
literal ret, actual receiver null-check/occurrence), immediately
followed by existing actual Playfield getter IL0156.

Exact optional one-file R200 follow-up after R234 (same original
Scene.Init source order). Direct shared R235 singleton source owner:
actual retained pool static backing, actual new manager constructor
through R235 only when actual singleton first read null; existing
original second read, returned actual manager. Then actual distinct
nested Init occurrence on same returned manager, direct original
#12980 qualified literal ret. No pool Preload, actor, identity,
body/resource/registry/scene activity. Explicit typed binding context
and original current pool-lane provider authority before/after,
actual manager/Init call authority. Absent opt-in retains previous
genuine getter/non-null check known literal base behavior; present
invalid never fallback. No generated occurrence or substituted manager.

Original #13169 actual view-resource receipt gate is unchanged.
Helper inside original call order after actual preceding CollisionManager
Init; explicit binding additionally requires independent actual
current pool-lane authority (IL014c after prior original operations),
not structural source reference alone. No actual prior resource
receipt or Reset/source return generated. R234 typed collision
and R197 neutral rebind prerequisite unchanged, no call to
actual Playfield/Scene lifecycle in fixture.

Exact R234 predecessor header 1ebb973dfd06d83b93a64b9fd18c681e6b22341ee6d75b2696576f4b9e3345d1,
patched 533db63729877222f8a13d2362e0dae79bb15d374a09e7f5633a46e16079789f.
R200→R234→R236 independent zero-fuzz byte-identical replay, prior
R197 neutral extraction exact22cfaa7b5b8664677453311f9b930102697547869d532ac539a44f88353a5dfe.
No original source files changed. No native/asset/held work.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
r=$(mktemp -d)
q=$(mktemp -d)
cp "$m/round200-shared-original-scene-init-before-reset/"{marvel_original_scene_init_before_reset.h,verify-original-scene-init-before-reset.c} "$r"/
patch --batch --fuzz=0 -d "$r" -p1 < "$m/round234-shared-original-collision-init-unique-list/0001-collision-init-shared-unique-list.opt-in.patch"
patch --batch --fuzz=0 -d "$r" -p1 < "$m/round236-shared-original-scene-pool-init-composition/0001-scene-init-pool-direct-source.opt-in.patch"
cp "$m/round197-shared-original-scene-reset-prefix/"{marvel_original_scene_reset_prefix.h,verify-original-scene-reset-prefix.c} "$q"/
patch --batch --fuzz=0 -d "$q" -p1 < "$m/round200-shared-original-scene-init-before-reset/0001-shared-scene-object-rebind.patch"
for spec in "$m/round236-shared-original-scene-pool-init-composition/verify-original-scene-pool-init-composition.c" "$r/verify-original-scene-init-before-reset.c" "$m/round234-shared-original-collision-init-unique-list/verify-original-collision-init-unique-list.c" "$m/round235-shared-original-pool-manager-construction/verify-original-pool-manager-construction.c"; do
 gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I "$r" -I "$q" -I "$m/round160-shared-original-scene-get-player" \
  -I "$m/round162-shared-original-scene-spawn-lock" \
  -I "$m/round166-shared-original-scene-repopulate-groups" \
  -I "$m/round168-shared-original-scene-cache-reset" \
  -I "$m/round172-shared-original-scene-screen-visibility" \
  -I "$m/round199-shared-original-scene-init-prefix" \
  -I "$m/round182-shared-original-collection-id" \
  -I "$m/round231-shared-original-list-of-unique" \
  -I "$m/round235-shared-original-pool-manager-construction" \
  "$spec" -o /tmp/verify-r236
 /tmp/verify-r236
done
```
PASS44 new abstract source prerequisite checks: actual existing
fresh manager and new singleton callback sequence, actual Init
occurrence gate, every new path callback failure/ownership loss,
fresh null, wrong occurrence/context, lane/actual call/literal
denial, explicit no fallback, legacy path independently
unchanged. Structurally matching mock view receipt explicitly
denied by actual resource provider before any pool/source callback,
not passed as valid actual Scene.Init. R200 PASS66, R234 PASS45,
R235 PASS63 unchanged (218 aggregate). No actual runtime manager,
pool creation, Scene, resources, identity, network/native/held.
