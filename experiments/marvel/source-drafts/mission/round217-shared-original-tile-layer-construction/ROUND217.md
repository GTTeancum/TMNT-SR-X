# R217 — shared original Tile / TileLayer constructor source logic

Independent original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
No actual map, layer, tile, resource, or scene created. Abstract typed
constructor/allocation metadata callbacks only.

* #16564 Tile(Int32) (14 IL bytes): actual nonvirtual Object ctor then
  #16566 TileID raw field 0x040025db setter, no physics/body.
* #16601 TileLayer(bool) (148) and #16602 copy overload (237) have
  byte-identical first IL0000–0066 constructor sequences. One common
  source prefix: _tileSize=8, _tilesetFilename empty, actual new
  List<ReloadableTexture> TypeSpec1282, _tileScale=8, actual new
  List<Int32> TypeSpec1009, Vector2.Zero→superParallaxPosition,
  TilesetInfoPath empty, fresh Vector2.Zero→SuperParallaxSpeed, actual
  new RenderPriorityID("Background") #18608 and priority field, then
  direct shared R210 #16466 Layer base constructor on same receiver.
  No texture resources, terrain, source-file lookup or loading.
* #18608 direct CollectionIDString named ctor #9157, actual non-indexed
  target. Wave helper coordinating common typed ctor, so this owner
  retains actual qualified RenderPriorityID constructor callback, not
  a duplicate indexed or inherited fallback.
* #16601 false stops after prefix. True IL0069–0093 actual new
  Tile[][] outer length1, raw _tilemap publication; fresh captured map,
  actual new Tile[] row length1 into row0; fresh actual map and row0
  captured before original new Tile(0), then direct recovered #16564
  and store tile into that same captured row. No synthetic contour,
  collision, scene or actual array allocated by the source-only adapter.
* #16600 parameterless (19): direct shared bool constructor true then
  actual Color.White and original #16626 ColorTint backing. The bool
  overload itself does NOT set Color.White.
* Copy ctor #16602 has distinct tail from IL0066; only exact shared
  prefix recovered here, no claim of full copy constructor/source
  asset loading or source map copy.

R160/R172/R186 common types and R210 exact base constructor reused.
Same actual constructor occurrence and provider context across base
and derived; genuine newobj receiver callbacks only. Source callback
completion not proof of live constructor, map or actual return
observations. No root/native/held/guest or actual layer/actor resources.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round172-shared-original-scene-screen-visibility" \
 -I "$m/round186-shared-original-camera-reset-lifecycle" \
 -I "$m/round210-shared-original-layer-init" \
 "$m/round217-shared-original-tile-layer-construction/verify-original-tile-layer-construction.c" \
 -o /tmp/verify-r217 && /tmp/verify-r217
```
PASS 66. Source shared prefix, false/true/default distinction, two
separate Zero provider calls (distinct test sentinel values demonstrate
fresh read, not real Vector2.Zero behavior), exact order, two fresh map
handles and retained row capture, actual Tile ctor before store, White
only default, every full-path failure and authority loss, mismatched
base/Tile provider context, wrong constructor occurrence. Abstract
fixture only, no live assets, actors, layers, physics, graphics,
network, native build, guest or held startup.
