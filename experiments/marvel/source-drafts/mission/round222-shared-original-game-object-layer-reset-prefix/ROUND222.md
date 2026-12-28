# R222 — original shared Layer.Reset and GameObjectLayer.Reset logical metadata prefix

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Independent actual #16435 logical prefix IL0000–005e before any actor
enumeration/removal/reset, relevant R194 Playfield.Reset virtual
layer callback. No collision solver, body/actor or actual layer.

* #16486 base Layer.Reset (8 IL bytes) is **not** literal ret: direct
  ForceHidden=false setter #16473. Derived actual #16435 begins
  with direct base call IL0001; no hidden-field substitute.
* Actual retained _objectNames 0x040025b8 HashSet.Clear, actual
  global Active Scene saved once at IL0016. Actual captured Active
  Playfield, direct #16504 getter via R216 actual LayerList[0] cast,
  then actual virtual #16668 TileLayer.GetLayerRect directly shared
  R212 source owner with real qualified provider, raw actual
  CollisionLayerBounds setter.
* Fresh actual CollisionLayerBounds getter copied to local V2,
  source captured Scene.Offset #13043 (same Scene, not fresh Active),
  original #12397 ParisMath.ToPoint X then Y conv.i4, using existing
  R172 ordinary finite in-range conversion; actual pure Rectangle.Offset
  on that local struct. **Original never writes the offset local back
  to any field**. No geometry repair or body change. Native target
  CLR behavior outside R172 qualified ordinary conversion not inferred.
* Original #16420 OverrideCollisionBounds(nullable absent) via direct
  R212 exact owner: changed old present→write absent then dirty=true;
  old absent→no write. Then original explicit #16414
  CollisionBoundsDirty=false unconditionally. Do not eliminate first
  write or keep stale true.
* Stop at original #16435 IL005e immediately before fresh list Count
  and subsequent actor lifecycle. Boundary same reset occurrence and
  retained actual Active Scene only, not original Reset return. No
  live actor removal/Unspawn/Uninit/Reset/PostReset/visibility work.

Reuses actual R216 Playfield getter and R212 rectangle/override, R172
conversion and shared types. Same actual provider context throughout,
actual source authority/typed receiver qualification. No actual state
operations exercised; fixture abstract values only. Failed provider
leaves boundary unpublished. No actual scene/actor/layer, collision,
resources, network, assets, native/guest or held verification.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round172-shared-original-scene-screen-visibility" \
 -I "$m/round207-shared-original-playfield-load-layers" \
 -I "$m/round212-shared-original-layer-metadata" \
 -I "$m/round216-shared-original-scene-playfield-metadata" \
 "$m/round222-shared-original-game-object-layer-reset-prefix/verify-original-game-object-layer-reset-prefix.c" \
 -o /tmp/verify-r222 && /tmp/verify-r222
```
PASS65. Exact source callback order and single retained Active,
two fresh scale values, rectangle source field write once then local
offset discarded, changed/absent override dirty ordering, every
failure and ownership-loss prefix, null Active, mismatched typed
owner contexts/wrong reset occurrence. No actor-loop invocation.
