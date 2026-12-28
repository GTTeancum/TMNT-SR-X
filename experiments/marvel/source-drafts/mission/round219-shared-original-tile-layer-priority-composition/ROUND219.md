# R219 — direct canonical RenderPriorityID in shared TileLayer constructor

Independent original ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual #16601/#16602 IL0051 source ldstr "Background", IL0056 newobj
RenderPriorityID #18608 and IL005b priority field publication. #18608
direct String named #9157, actual virtual #18610 sets _cached=false,
_info=null then direct generic #9673 and final #9158 ID raise. Canonical
Wave extension now completed/verified; no indexed fallback, no renderer
or resource lookup.

Exact two-file opt-in patch to R217 shared header and legacy host
fixture (fixture only adds absent optional field and explicit return
so its abstract provider can also be reused). One shared control flow
for bool/default/copy prefixes, directly calls actual canonical
`marvel_original_render_priority_id_ctor` for explicit typed binding.
Original source literal provider first, typed value ownership checked,
actual newobj unconstructed receiver second, exact typed constructor
then original priority backing write and R210 base ctor. Same retained
actual TileLayer occurrence, same context and qualified typed owner
through constructor; typed common callbacks must retain that ownership.
No duplicate String/cached/info implementation. Absent opt-in keeps
preexisting independently qualified constructor callback; present but
invalid never invokes legacy callback. R218 copy boundary remains
unchanged, no filename setter or fake complete copy return.

Exact replay chain:
- R182 predecessor header 6795f8610418a98d8a71f046e9a87876fc16c8ac2a62aaafaf66cf845831d25d.
- Wave indexed patch followed by Wave render-priority patch, zero fuzz;
  header SHA7741e08738f5c931e7015d690a447e57565f749a53e0b7c5b906e6b039bfc910,
  fixture SHA3c88ff1a2ae53a26f020622cf1125be2c673fa88af691b54455a22a09ca7252c.
- R217 predecessor header cbd20b502a544886a0b2ae39ebee70c4e452ce7390b6f534ab644f10e2f84175.
- R219 exact zero-fuzz patched header
  f6a5aa18be95272232299c25a515b662bd9c37155d925c3617cce38928859e07,
  fixture 9c23a9e1a89c733b71bd2a72aeff0600fe47ebfc3fbed90fbf3beb6dd7d3d47e.
  Independent replay compared byte-identical, original files unchanged.

Reproduce from private repository:
```sh
m=experiments/marvel/source-drafts/mission
w=experiments/marvel/source-drafts/wave
c=$(mktemp -d)
t=$(mktemp -d)
cp "$m/round182-shared-original-collection-id/"{marvel_original_collection_id.h,verify-original-collection-string-raise.c} "$c"/
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-string-indexed-constructors/string-indexed-constructors.opt-in.patch"
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-render-priority-id/render-priority-id.opt-in.patch"
cp "$m/round217-shared-original-tile-layer-construction/"{marvel_original_tile_layer_construction.h,verify-original-tile-layer-construction.c} "$t"/
patch --batch --fuzz=0 -d "$t" -p1 < "$m/round219-shared-original-tile-layer-priority-composition/0001-tile-layer-shared-priority.opt-in.patch"
gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I "$m/round160-shared-original-scene-get-player" "$c/verify-original-collection-string-raise.c" -o /tmp/r219-canonical
/tmp/r219-canonical
for spec in "$t/verify-original-tile-layer-construction.c" "$m/round218-shared-original-tile-layer-copy/verify-original-tile-layer-copy.c" "$m/round219-shared-original-tile-layer-priority-composition/verify-original-tile-layer-priority-composition.c"; do
 gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
  -I "$t" -I "$c" -I "$m/round160-shared-original-scene-get-player" \
  -I "$m/round172-shared-original-scene-screen-visibility" \
  -I "$m/round186-shared-original-camera-reset-lifecycle" \
  -I "$m/round210-shared-original-layer-init" "$spec" -o /tmp/verify-r219
 /tmp/verify-r219
done
```
PASS181 canonical, 66 R217 unchanged, 143 R218 unchanged, 74 new
direct composition (464 aggregate, 74 new). Exact integrated callback
order, typed source value/receiver, original nonindexed cached/info
clears and actual property notifications, all reached failure and
authority loss prefixes, bad source literal/receiver/typed target,
indexed exclusion and context mismatch, no fallback callback ever
invoked with explicit binding. No actual source layer/map/actor,
renderer, texture/asset, network, native, guest, root or held operation.
