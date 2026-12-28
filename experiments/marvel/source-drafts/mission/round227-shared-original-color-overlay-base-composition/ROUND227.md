# R227 — original ColorOverlay derived constructor / shared GameObject2d base composition

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual #17653 (15 IL bytes): raw OVERLAY_PADDING field0x0400276a=32
at IL0003, IL0009 direct nonvirtual #9330 GameObject2d .ctor,
sole ret IL000e. Source priority is reusable shared base composition,
not duplicate UI or authored actor behavior. Character helper retains
its existing actual #9330 receipt requirements in MenuObject; no
frontend code changes.

Exact optional one-file R220 refactor extracts original padding
prefix, existing R220 constructor source calls same prefix then
unchanged actual base callback. Predecessor SHA256
cb8571ccdecc9f49ffebabc84785e4cff26db15927c14b075bd33ae02f1b21fa,
patched 02b47bb2b8248c89b63e9a25d5c4d12cc6441a01b6a6e4779d198d102119cf0b.
Independent zero-fuzz byte-identical replay, original source unchanged.

Direct R227 source-only composition:
1. Actual derived constructor occurrence and retained object;
   direct shared R220 padding prefix, wait AWAIT_BASE_CALL.
2. Actual distinct base constructor call #17653 IL0009→#9330
   with same retained overlay and exact independently qualified
   actual base occurrence. Direct R226 composition handles source
   prefix then waits for actual nested #9358 source setter occurrence.
3. Direct R226 nested setter callback sequence and wait for actual
   #9330 return. No auto-promotion of abstract success to actual
   base return; actual independent R226 source return receipt required.
   Only after actual R226 observed return, await distinct actual
   derived ret IL000e. No extra source suffix exists.
4. Separate observation-only derived return authority, same actual
   derived/base/setter occurrences, independently proven exact base
   return and original derived source return, exact original caller/
   callee/call/ret. Same retained R226 state required. Never create
   an actual receipt from logical callback completion.

No genuine runtime constructor or receipt is available or claimed.
R220 Playfield caller still needs actual whole ColorOverlay return;
this source composition does not qualify it. No actual actor/scene,
identity/time/retirement, messages, UI, assets, graphics, network,
native/guest or held work. All test providers are abstract, deny
actual base/derived return and nested setter dispatch.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
w=experiments/marvel/source-drafts/wave
c=$(mktemp -d)
r=$(mktemp -d)
cp "$m/round182-shared-original-collection-id/"{marvel_original_collection_id.h,verify-original-collection-string-raise.c} "$c"/
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-string-indexed-constructors/string-indexed-constructors.opt-in.patch"
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-render-priority-id/render-priority-id.opt-in.patch"
cp "$m/round220-shared-original-playfield-construction/"{marvel_original_playfield_construction.h,verify-original-playfield-construction.c} "$r"/
patch --batch --fuzz=0 -d "$r" -p1 < "$m/round227-shared-original-color-overlay-base-composition/0001-color-overlay-logical-prefix.opt-in.patch"
for spec in "$m/round227-shared-original-color-overlay-base-composition/verify-original-color-overlay-base-composition.c" "$r/verify-original-playfield-construction.c" "$m/round226-shared-original-game-object-constructor-composition/verify-original-game-object-constructor-composition.c"; do
 gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I "$r" -I "$c" -I "$m/round160-shared-original-scene-get-player" \
  -I "$m/round162-shared-original-scene-spawn-lock" \
  -I "$m/round166-shared-original-scene-repopulate-groups" \
  -I "$m/round168-shared-original-scene-cache-reset" \
  -I "$m/round172-shared-original-scene-screen-visibility" \
  -I "$m/round197-shared-original-scene-reset-prefix" \
  -I "$m/round224-shared-original-game-object-construction" \
  -I "$m/round225-shared-original-game-object-disposed" \
  -I "$m/round226-shared-original-game-object-constructor-composition" \
  "$spec" -o /tmp/verify-r227
 /tmp/verify-r227
done
```
PASS34 new structural (exact method/IL/actual identities, distinct
base occurrence, same R226 retained state, bad source phase/context/
actual call/return, padding abstract sequence once, no valid mock
base or derived actual return accepted). R220 PASS134 and R226
PASS39 regressions independently rerun unchanged. 207 aggregate,
34 new. No actual runtime activation.
