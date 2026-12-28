# R233 — shared original Scene2d constructor direct Registry/CollisionManager composition

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual #13022 logical source constructor prefix R203, direct two
genuine typed constructor dependencies:
* IL0087 actual newobj GameObjectRegistry #17878 before backing
  0x04001f34 and before Context base; direct R204 original Object
  ctor then actual ConcurrentDictionary<Guid,GameObject2d> store.
* IL0130 actual newobj CollisionManager #13562, then actual
  Scene setter/backing through original R203 MSCTOR_COLLISION_MANAGER
  field publication, before Ready=false. Direct R204 constructor
  and optional R232 exact six typed ListOfUnique<T>→R231 shared
  source ctor in original retained collection order. No collision
  Init/Reset/body or registry registration. True original actual
  actor/registry/scene callbacks remain unbound.

Exact optional R203 two-file patch (header and legacy host fixture
optional-field initializer plus return for fixture reuse).
New explicit collection typed binding: actual unconstructed child
receiver and source occurrence, distinct from actual Scene
constructor receiver/occurrence, same parent context and owner.
Direct actual shared child source callback sequence then original
field publication. Absent optional binding retains old genuine
typed callback; present invalid never falls back. Other R203
fields and original source order unchanged. Stop at existing
AWAITING_EMPTY_PIXEL original static resource branch IL0192,
not actual #13022 return. R206 independent actual return gate
unchanged. No actual HUD/resource/asset/view/static creation,
scene/registry/body/actor/time/GUID, collision/physics/network,
native/guest or held work.

Exact independent no-fuzz replay: R203 header predecessor
57edaa01ed86b79ddc235ee63fbc0ac24b37adce26b73db346e56c7186c7310d,
patched c1a9cbb2c06891d73f139f9cfc941a8390f98cac5bfed3390bfab990295d7542,
patched fixture dbc947321e02a2c7abe1277f548eed4f360d756917d292a903ad06bad544348a.
R232 dependency exact patched R204 header
ca61370cc42279aa18a009b900b6432221fa4c13d4aaa4b4ef39812b1c6ba1ec.
Original source files unmodified.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
r=$(mktemp -d)
q=$(mktemp -d)
cp "$m/round203-shared-original-scene-constructor-prefix/"{marvel_original_scene_constructor_prefix.h,verify-original-scene-constructor-prefix.c} "$r"/
patch --batch --fuzz=0 -d "$r" -p1 < "$m/round233-shared-original-scene-collection-ctor-composition/0001-scene-direct-collection-constructors.opt-in.patch"
cp "$m/round204-shared-original-registry-collision-construction/"{marvel_original_registry_collision_construction.h,verify-original-registry-collision-construction.c} "$q"/
patch --batch --fuzz=0 -d "$q" -p1 < "$m/round232-shared-original-collision-unique-list-composition/0001-collision-shared-unique-list.opt-in.patch"
for spec in "$m/round233-shared-original-scene-collection-ctor-composition/verify-original-scene-collection-ctor-composition.c" "$r/verify-original-scene-constructor-prefix.c" "$m/round206-shared-original-scene-constructor-composition/verify-original-scene-constructor-composition.c"; do
 gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I "$r" -I "$q" -I "$m/round157-shared-original-scene-ready-method" \
  -I "$m/round160-shared-original-scene-get-player" \
  -I "$m/round172-shared-original-scene-screen-visibility" \
  -I "$m/round186-shared-original-camera-reset-lifecycle" \
  -I "$m/round182-shared-original-collection-id" \
  -I "$m/round231-shared-original-list-of-unique" \
  -I "$m/round205-shared-original-scene-constructor-tail" \
  "$spec" -o /tmp/verify-r233
 /tmp/verify-r233
done
```
PASS117 new full abstract prefix with two direct typed constructors
and all six canonical ListOfUnique source sequences, thirteen Scene
fields and eleven Collision fields, every reached callback failure,
actual child/type/context rejection, no publishing failed children.
Fixture uses abstract empty HUD + loading gate, no actual scene
or UI, no Active publication, stop awaiting actual resource branch.
R203 PASS194, R206 PASS31 unchanged, 342 total / 117 new.
