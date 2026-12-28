# R216 — shared original Scene/Playfield retained logical metadata accessors

Independent original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
No new renderer, physics, map, layer, scene, game-time progression, or asset.

* #16504 Playfield.CollisionLayer (18 IL bytes): actual LayerList
  getter #16503, item index0, actual castclass TileLayer. Null cast
  stays null; wrong type failure is not search/skip, no fabricated layer.
* #16522 Playfield.Is3D (12): actual _renderList field 0x040025d1,
  actual RenderList #16363 raw Is3D backing 0x0400259f. #16523 setter
  already implemented R207, directly reused (no duplicate setter).
* #13153 Scene2d.PlayfieldSize (40): original Playfield getter once and
  nullable CollisionLayer; genuine null => actual Vector2.Zero;
  otherwise actual virtual GetLayerRect #16668, directly call R212
  qualifying actual method receiver (no substitute dimensions), then
  original #12465 ParisMath.Size: Rectangle Width→Single and
  Height→Single to Vector2. No new common rectangle or tile math.
* #13151 Scene2d.Is3D (31): initial Playfield null check, then fresh
  Playfield getter for actual #16522; initial null reads actual
  EngineSettings singleton and Default3DScenes. Not a default guessed
  false. #13152 (21) setter checks then re-reads Playfield, calls
  original R207 #16523; genuine initial null returns without changing
  EngineSettings. Fresh null fails the actual virtual dereference.
* #13094 ShouldUpdateGameTime (22): initial HUD getter null false;
  otherwise fresh HUD and actual virtual HUD #13276 ShouldUpdateGameTime.
  Base #13276 literal true cannot substitute actual override.
  This is metadata only, no clock progression.

R160/R172 shared reference/geometry types, R207 actual setter and
R212 actual rectangle reused. Binding callbacks are source-authority
contracts for actual virtual targets and retained object providers;
same context required for direct subowner call. No runtime integration
or R207/R212 modification. Failed source/authority leaves getter
output untouched and does not invent managed exception handling.

Strict host fixture:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round172-shared-original-scene-screen-visibility" \
 -I "$m/round207-shared-original-playfield-load-layers" \
 -I "$m/round212-shared-original-layer-metadata" \
 "$m/round216-shared-original-scene-playfield-metadata/verify-original-scene-playfield-metadata.c" \
 -o /tmp/verify-r216 && /tmp/verify-r216
```
PASS 57: exact combined #13153→#16504→#16668→#12465 callback
sequence, every full-path failure, genuine null Playfield/TileLayer,
wrong cast/owner context, actual fresh Playfield receiver for get/set
and fresh HUD receiver, default settings only at original null branch,
fresh null failure, conditional HUD getter output. No actual layer/map,
Scene/HUD, rendering, physics, asset, network, native/guest or held work.
