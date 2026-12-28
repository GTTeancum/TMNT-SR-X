# R218 — original shared TileLayer copy constructor logical tail

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Exact #16602 237-byte constructor, shared IL0000–0066 directly
calls R217 prefix, same actual destination occurrence and actual source
layer reference, same provider context. Actual #18608 RenderPriorityID
dependency remains qualified original callback; Wave is implementing
canonical typed owner, not duplicated here.

IL0066–00e7 source logic:
* Get actual source virtual TileMap #16619 and length; new outer
  jagged array of same length then raw _tilemap publication.
* Fresh source map/length for each original outer loop condition.
  Each body captures actual destination _tilemap and index before
  fresh source TileMap/row length; new empty row of that length,
  store in captured destination map at original index.
* Fresh source map/row length for each original inner condition.
  Each body captures fresh destination map and actual row for
  current source i, index j, original new Tile(0) through direct
  R217 actual #16564 ctor and stores new reference in same captured
  row. **Does not read source TileID or clone tile contents**; this
  constructor makes blank tiles with source layout. No constant
  stage dimensions, padding, snapshot or invented source tile data.
* After loops, fresh source virtual TileSize and raw destination
  _tileSize; fresh source TileScale and raw _tileScale. Then source
  virtual TilesetFilename at IL00e2. Original direct #16605 setter
  at IL00e7 can involve actual file loading, texture operations,
  optimization and graphics handling, not authorized for live
  work here. Stop at AWAIT_TILESET_FILENAME, publish only structural
  next-call arguments (same actual source/destination occurrence,
  exact caller16602/IL00e7/callee16605, nullable source filename).
  Not a call receipt, not a successful setter or complete constructor.
  No fake callback return, no skip or substitution. Actual source
  final ret IL00ec remains external.

Every original list/array read/new allocation and Tile creation is
a qualified source callback contract; abstract fixture never allocates
actual layers, maps, tiles, actors or source resources. Null invalid
dereference fails closed after prior actual order; no managed exception
simulation. R217/R210 existing common constructors unchanged. No active
root, renderer, physics, network, scene/asset, native, guest or held work.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round172-shared-original-scene-screen-visibility" \
 -I "$m/round186-shared-original-camera-reset-lifecycle" \
 -I "$m/round210-shared-original-layer-init" \
 -I "$m/round217-shared-original-tile-layer-construction" \
 "$m/round218-shared-original-tile-layer-copy/verify-original-tile-layer-copy.c" \
 -o /tmp/verify-r218 && /tmp/verify-r218
```
PASS 143. Jagged abstract row lengths2/0 and fresh source map identities,
actual destination map/row capture, blank TileID zero and two actual
newobj source callback occurrences, original source size/scale after
loops, boundary exact method/IL/refs, every callback failure and
authority-loss prefix with no boundary publication, zero outer array,
nullable filename, null source/map/row and wrong constructor occurrence.
No actual assets/maps/layers or setter invocation.
