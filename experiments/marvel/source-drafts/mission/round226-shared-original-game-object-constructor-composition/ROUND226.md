# R226 — shared original GameObject2d constructor composition with actual-return gate

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Exact #9330 method 249 bytes: original R224 IL0000–00f3, actual
virtual #9358 invocation IL00f3, then literal ret IL00f8. No missing
logical suffix between that call and return. Distinct source virtual
override resolution required; cannot substitute #9358 for another
actual override.

Direct source-only composition, no duplicated constructor logic:
1. Actual source prefix/current owner, same retained object and
   constructor occurrence, direct R224 source callback sequence.
   Wait AWAIT_DISPOSED, with exact structural R224 boundary.
2. Distinct actual nested setter occurrence, same object, exact
   caller9330/IL00f3/actual resolved target9358/requested true,
   independently qualified actual parent/child dispatch in R225.
   Direct R225 source callback sequence only. On qualified callback
   sequence completion stop AWAIT_ACTUAL_RETURN. No synthetic call
   occurrence, no auto-upgrade from source tests to real runtime.
3. Separate observation-only API requires independent actual source
   return provider, same object/constructor and distinct actual
   setter occurrences, exact method9330/ret IL00f8/method9358/call
   IL00f3, actual setter-return and original constructor-return
   flags. Structure and a source phase flag alone cannot establish
   actual source return. Provider must prove genuine original
   lifecycle and source return for both occurrences. Never generate
   a receipt from source-only callback sequence.

No actual source constructor, instance, actor, scene, MessageSystem,
time/identity generation, retirement, unlink, resource, network,
native or held work. R224/R225 code unchanged and qualified providers
not bound. Any derived GameObject2d constructor (R220/frontend etc.)
still requires genuine original actual source return, not this source
composition completion or an abstract fixture.

Strict verification:
```sh
m=experiments/marvel/source-drafts/mission
w=experiments/marvel/source-drafts/wave
c=$(mktemp -d)
cp "$m/round182-shared-original-collection-id/"{marvel_original_collection_id.h,verify-original-collection-string-raise.c} "$c"/
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-string-indexed-constructors/string-indexed-constructors.opt-in.patch"
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-render-priority-id/render-priority-id.opt-in.patch"
for spec in "$m/round224-shared-original-game-object-construction/verify-original-game-object-construction.c" "$m/round225-shared-original-game-object-disposed/verify-original-game-object-disposed.c" "$m/round226-shared-original-game-object-constructor-composition/verify-original-game-object-constructor-composition.c"; do
 gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I "$c" -I "$m/round160-shared-original-scene-get-player" \
  -I "$m/round162-shared-original-scene-spawn-lock" \
  -I "$m/round166-shared-original-scene-repopulate-groups" \
  -I "$m/round168-shared-original-scene-cache-reset" \
  -I "$m/round172-shared-original-scene-screen-visibility" \
  -I "$m/round197-shared-original-scene-reset-prefix" \
  -I "$m/round224-shared-original-game-object-construction" \
  -I "$m/round225-shared-original-game-object-disposed" \
  "$spec" -o /tmp/verify-r226
 /tmp/verify-r226
done
```
PASS39 new structural checks (source method/IL and same object/ctor/
nested identity, distinct nested occurrence, source-return flags,
wrong contexts/authority/phase/target, denied actual provider and
source setter admission, inability to use a structurally matching
receipt without actual source authority). No valid mock receipt
accepted by observe_return; fixture provider always denies actual
constructor/setter/return operations. R224 165 and R225 56 isolated
previous source callback tests independently rerun unchanged,
260 aggregate checks, 39 new. No actual source execution.
