# R230 — shared original GameObjectRegistry retained lookup and actor registry source prerequisite

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Independent logical source methods adjacent to R204 actual Registry
constructor and R197 #9360 Scene setter/Register/Unregister callbacks.
Wave helper confirms no overlap with generic CollectionID work.
No actual registry, actor, scene, identity generation, or live state.

* #17877 ObjectCount (12): actual objects ConcurrentDictionary
  field0x040027a9, Count. #17884 Resolve (20): actual map TryGetValue
  on supplied original Guid, false literal null, true exact out value
  including genuine null. No scan/fallback or new ID.
* #17885 ResolveAs<T> (18): direct existing #17884 then original
  isinst/unbox.any generic T. Actual typed cast provider must retain
  reference identity/null; generic value-type or other invalid unbox
  cannot be coerced to fake object/nullable reference and remains
  provider failure. No invented type mapping.
* #17883 Unregister (21): capture objects field before actual actor
  virtual Id, actual TryRemove(Guid,out), original discards bool/out.
  If source map is null actor Id evaluation still happens before
  impossible map virtual call. No actual removal performed.
* #9556 GameObject2d.Register (40): raw _id field0x04001844 write of
  supplied original argument, actual nullable Scene getter once.
  Present => actual Scene.Registry and actual #17882 Register
  (same actor and mutable argument byref). Then second raw _id
  write of exact resulting byref argument even when Scene null.
  #17882 collision/generation behavior remains genuine qualified
  callback; no Guid generation, identity repair, logging, fallback.
* #9557 GameObject2d.Unregister (38): actual nullable Scene getter
  once, optional actual Scene.Registry → direct shared #17883;
  then only when clear_id true actual source Guid.Empty field value
  and raw _id store. No duplicate registration/body/scene owner.
  These are source callback sequences only, not actual actor registration
  or lifecycle/Scene proof. Existing R197 remains unchanged.

R160 exact reference lifetime and R166 original Guid value shared,
same actual provider contexts for direct common lookup/removal.
Source callback fixture typed Guid values are not authored or generated
live identities. No actual collection/actor/scene mutation, resources,
graphics/UI, asset/serialization, network, native/guest or held.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round166-shared-original-scene-repopulate-groups" \
 "$m/round230-shared-original-registry-retained-lookup/verify-original-registry-retained-lookup.c" \
 -o /tmp/verify-r230 && /tmp/verify-r230
```
PASS45. Actual count/resolve hit/miss/null and actual typed cast/null/
wrong identity; remove discarded success/miss and null dereference
order; Register two writes and actual byref changed result, nullable
Scene branch; Unregister actual registry/direct shared source and
clear optional; all full-path failure/ownership-loss prefixes,
wrong actor/provider context. No real source receipt or activation.
