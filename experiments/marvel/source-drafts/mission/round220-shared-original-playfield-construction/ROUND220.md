# R220 — shared original Playfield logical constructor and actual special-layer boundary

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Actual #16502 source (137 IL bytes), the constructor prerequisite of
R207 #13218 LoadPlayfield's empty-path original branch.

* #16377 RenderList ctor (18 bytes): actual new List<RenderItem>
  TypeSpec1313, raw _items 0x0400259d, then nonvirtual Object ctor.
  Logical collection only; no rendering.
* #17653 ColorOverlayGameObject ctor (15): raw OVERLAY_PADDING=32
  field0x0400276a, direct actual #9330 GameObject2d base ctor. Exact
  qualified base callback remains required (all actual object identity,
  time, priority etc. dependencies), no actor creation/activation
  or substitute GUID/time implemented or exercised by fixture.
* #16502 IL0000–0021 actual new List<Layer> TypeSpec1181 and
  List<Tileset> TypeSpec1321 then field stores, actual new RenderList,
  direct #16377 shared owner before _renderList store.
* IL0021–006d two original source overlay newobjs, each same captured
  actual object: constructor #17653, original code literal for
  Name, actual virtual #9409 setter, original priority literal,
  actual unconstructed RenderPriorityID receiver and direct canonical
  shared #18608 constructor (actual #18610 nonindexed cached/info
  clears and source property notification), actual virtual #9405
  RenderPriority setter, then respective backing field. Original
  code names/priorities ("OVERLAY_BackgroundColorOverlay",
  "BackgroundFlash", "OVERLAY_ForegroundColorOverlay",
  "AboveForegroundVFX") are actual generic Playfield constructor
  constants, not Stage01-authored behavior. One shared overlay sequence
  for both, no duplicate source body or material/renderer lookup.
* Direct Object ctor IL006e. False boolean original path skips
  special layer and ends source logical callback sequence; does NOT
  establish a live ctor/Scene return. True path original literals
  Collision and Editor\collisionkit, structural next-call boundary
  index0, exact #16502 IL0082→#16527 InsertSpecialTileLayer. That
  original method actual new TileLayer(true), then resource-dependent
  TilesetFilename setter before Description and insertion. No special
  layer invocation here and no simulated source return. The boundary
  is only retained next-call arguments (actual Playfield constructor
  occurrence, source String identities); not an actual call receipt.

Canonical Wave indexed+RenderPriorityID exact zero-fuzz chain verified
in R219; use header SHA256
7741e08738f5c931e7015d690a447e57565f749a53e0b7c5b906e6b039bfc910.
Same source context across genuine render-list/overlay/priority owners,
literal and typed token authority required, original callback ordering.
Actual typed owner callbacks remain unbound; not a direct live actor
or graphics feature. All test identities are abstract fixture tokens.

Strict host (replay canonical patches in private scratch as R219):
```sh
m=experiments/marvel/source-drafts/mission
w=experiments/marvel/source-drafts/wave
c=$(mktemp -d)
cp "$m/round182-shared-original-collection-id/"{marvel_original_collection_id.h,verify-original-collection-string-raise.c} "$c"/
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-string-indexed-constructors/string-indexed-constructors.opt-in.patch"
patch --batch --fuzz=0 -d "$c" -p1 < "$w/recovery-shared-render-priority-id/render-priority-id.opt-in.patch"
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$c" -I "$m/round160-shared-original-scene-get-player" \
 "$m/round220-shared-original-playfield-construction/verify-original-playfield-construction.c" \
 -o /tmp/verify-r220 && /tmp/verify-r220
```
PASS134. Full original abstract callback trace and two distinct typed
overlay/priority identities, original source literal and token, actual
canonical ctor ordering, each failure and authority-loss prefix without
boundary publication, false/true constructor branch, wrong source
literal/target/typed owner context and constructor occurrence.
No actual layers/maps/actors/scene, assets, resources/drawing, hardware,
physics/network, native build, guest, root or held startup.
