# R223 — original shared Playfield.InsertSpecialTileLayer prefix boundary

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual #16527 original method 36 IL bytes. This source-only owner covers
IL0000–0009, not the resource-dependent setter or later return.

* IL0000 ldc.i4.1, IL0001 actual newobj TileLayer(bool) #16601,
  local at IL0006, load same local and source arg3 filename at IL0007–0009.
  Actual unconstructed receiver callback and actual constructor
  occurrence, direct existing R217 shared boolean true owner. Do **not**
  call parameterless #16600 (which would incorrectly set White).
  R219 canonical typed priority binding remains available through same
  ctor ops, no duplicate constructor or priority body.
* Stop before actual virtual #16605 TilesetFilename setter at IL0009.
  Structural handoff same original Playfield/actual method occurrence,
  source index/description/filename (nullable source String refs intact),
  same actual retained local TileLayer/ctor occurrence, method16527
  call IL0009 callee16605. No invocation, no actual asset/texture
  processing and no fabricated setter completion. No Description
  IL0010, LayerList.Insert IL001d or original return IL0023 claim.
* Generic actual #16527 caller accepts original index unchanged;
  no fixed authored layer or default fallback. Explicit R220
  #16502→#16527 wrapper requires exact parent structural boundary
  (method16502 IL0082 callee16527 index0) and independently qualified
  actual nested #16527 source occurrence, same Playfield/index/string
  identities/actual parent constructor occurrence; parent authority
  checked before and after child source sequence. Structural boundary
  alone cannot prove actual caller invocation. No synthetic actual
  constructor receipt.

Exact R219 replay dependency header f6a5aa18be95272232299c25a515b662bd9c37155d925c3617cce38928859e07,
canonical Wave header 7741e08738f5c931e7015d690a447e57565f749a53e0b7c5b906e6b039bfc910.
R220 source owner unchanged. Host reuses exact patched R217 abstract
fixture, no actual layer/map/actor allocation or resource provider.
Source argument tokens are abstract test identities, no actual source
receipt/activation. Actual callback ownership and current source
occurrence required; caller must still supply actual asset setter
return, Description, insertion and #16527 return later.

Strict host (replay exact canonical/R219 patches as R219 report):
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
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$t" -I "$c" -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round172-shared-original-scene-screen-visibility" \
 -I "$m/round186-shared-original-camera-reset-lifecycle" \
 -I "$m/round210-shared-original-layer-init" \
 -I "$m/round220-shared-original-playfield-construction" \
 "$m/round223-shared-original-special-layer-prefix/verify-original-special-layer-prefix.c" \
 -o /tmp/verify-r223 && /tmp/verify-r223
```
PASS70. Direct boolean true source order (no White/tint), source
retained args/local boundary, every callback failure/ownership loss,
wrong parent method/occur­rence/filename/index, lost actual parent
authority after child sequence, generic actual index -2 preserved,
nullable source strings retained, typed receiver/context and call
rejections. No live assets or source layer, map, draw, actor, scene,
resource, network, native build, guest, root or held operation.
