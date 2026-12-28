# R232 — original CollisionManager constructor direct shared ListOfUnique<T> composition

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual #13562 constructor 129 IL bytes, genuine retained collection
dependency for ordinary Scene #13022 ctor; not any collision processing.

Exact optional R204 two-file patch (header + fixture optional-field
initializer and explicit return to reuse abstract provider). Direct
R231 #13570 ListOfUnique<T> source method in six original typed newobj
occurrences, same actual parent constructor and each genuine distinct
child newobj/ctor occurrence/TypeSpec:
* IL0001 activeRigidBodies TypeSpec1202 ListOfUnique<RigidBody>;
* IL0017,0022,002d,0038 attacker/defender/enemy/friendly TypeSpec1205
  ListOfUnique<GameObject2d>;
* IL005a CacheNeedTest TypeSpec1202 fresh second RigidBody list.
Source actual new unconstructed typed receiver callback, exact closed
generic type and field occurrence qualified by owner, direct common
List<T>/HashSet<T>/Object ctor, only then original R204 field store.
No duplicate generic constructor or fake body/cache contents.
Actual other five fields and original Object ctor order remain
unchanged R204 (two HashSets, List<Int32> capacity8, dictionary,
mutex). Explicit typed binding failure never uses old callback;
absent opt-in retains prior genuine typed constructor callback.
Original R204 header SHA256
4f42f4fbf95711962d1cbfad1d5e2205fa38e72016213e1cad4e7232d0eaf618,
patched ca61370cc42279aa18a009b900b6432221fa4c13d4aaa4b4ef39812b1c6ba1ec;
patched fixture 2fe9a46cc774596f6381d41f4653ccaacf8bff7d564676569fc9d4a6f2387083.
Independent no-fuzz replay byte-identical. Original files unchanged.

Same actual context/occurrence and real typed source identities,
actual generic R231 construct authority, no actual runtime binding.
R204/R231 callback sequence completion is not a genuine runtime
constructor return. No Init/Reset/collision test, body/actor/scene
creation, actual collection/mutex allocation, physics, assets,
identity generation, rendering, network, native/guest or held.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
r=$(mktemp -d)
cp "$m/round204-shared-original-registry-collision-construction/"{marvel_original_registry_collision_construction.h,verify-original-registry-collision-construction.c} "$r"/
patch --batch --fuzz=0 -d "$r" -p1 < "$m/round232-shared-original-collision-unique-list-composition/0001-collision-shared-unique-list.opt-in.patch"
for spec in "$m/round232-shared-original-collision-unique-list-composition/verify-original-collision-unique-list-composition.c" "$r/verify-original-registry-collision-construction.c" "$m/round231-shared-original-list-of-unique/verify-original-list-of-unique.c"; do
 gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I "$r" -I "$m/round160-shared-original-scene-get-player" \
  -I "$m/round182-shared-original-collection-id" \
  -I "$m/round231-shared-original-list-of-unique" "$spec" -o /tmp/verify-r232
 /tmp/verify-r232
done
```
PASS115 new: original parent field/child source callback order,
six separate actual typed newobj references and inner list/set
tokens, all eleven field identities distinct in fixture, every
callback failure, wrong closed generic/owner/context, original
ownership revoked on allocation and explicit no legacy fallback.
R204 PASS33 and R231 PASS50 unchanged, 198 aggregate. Test values
are abstract tokens, no actual collision or source execution.
