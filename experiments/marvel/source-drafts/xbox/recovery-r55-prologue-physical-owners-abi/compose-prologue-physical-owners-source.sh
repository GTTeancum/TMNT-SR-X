#!/usr/bin/env bash
set -euo pipefail
# Three absolute paths: exact R54 source root, new empty native source sibling,
# mapped source-drafts root. No SDK build, original assets, link or guest.
r="$1";q="$2";d="$3";m="$d/mission";h="$d/high";out="$d/xbox/recovery-r55-prologue-physical-owners-abi";s="$q/egr-stage"
(cd "$r";sha256sum -c "$d/xbox/recovery-r54-prologue-transport-source-compile/PROLOGUE-TRANSPORT-STAGED-SOURCE-SHA256SUMS")
mkdir "$q"
for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$m/round82-breakable-spawner-source-read" "$m/round84-enemy-grabber-source-read" "$m/round85-enemy-grabber-native-source" "$h/recovery-r70" "$m/round86-prologue-physical-admission" "$m/round87-prologue-source-layer" "$m/round88-prologue-native-character-factory" "$m/round89-prologue-texture-source" "$m/round90-prologue-camera" "$h/recovery-r72" "$h/recovery-r73" "$h/recovery-r74" "$h/recovery-r75" "$h/recovery-r76";do (cd "$i";sha256sum -c SHA256SUMS);done
patch_exact(){ patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$1";patch --batch --forward --fuzz=0 -p1 -d "$s" <"$1";}
patch_exact "$m/round82-breakable-spawner-source-read/original-prologue-breakable-spawner-reader.opt-in.patch"
patch_exact "$m/round84-enemy-grabber-source-read/original-prologue-enemy-grabber-reader.opt-in.patch"
cp "$m/round85-enemy-grabber-native-source/"marvel_product_enemy_grabber_source.{c,h} "$s/experiments/marvel/"
cp "$h/recovery-r70/"marvel_breakable_spawner_source.{c,h} "$s/experiments/marvel/"
cp "$m/round86-prologue-physical-admission/"marvel_product_prologue_distinct_actor.{c,h} "$s/experiments/marvel/"
cp "$m/round87-prologue-source-layer/"marvel_product_prologue_layer.{c,h} "$s/experiments/marvel/"
cp "$m/round88-prologue-native-character-factory/"marvel_product_prologue_character_factory.{c,h} "$s/experiments/marvel/"
cp "$m/round89-prologue-texture-source/"marvel_product_prologue_texture.{c,h} "$s/experiments/marvel/"
cp "$m/round90-prologue-camera/"{marvel_product_prologue_camera,marvel_product_prologue_waypoint_spawn}.{c,h} "$s/experiments/marvel/"
cp "$h/recovery-r72/"marvel_prologue_collision_source.{c,h} "$s/experiments/marvel/"
cp "$h/recovery-r73/"marvel_prologue_playfield_runtime.{c,h} "$s/experiments/marvel/"
patch_exact "$h/recovery-r74/original-body-collision-displacement-source.opt-in.patch"
cp "$h/recovery-r74/"marvel_prologue_collision_manager.{c,h} "$s/experiments/marvel/"
cp "$h/recovery-r75/"marvel_prologue_character_body_domain.{c,h} "$s/experiments/marvel/"
patch_exact "$h/recovery-r76/original-prologue-heightmap-publish-occurrence.opt-in.patch"
cp "$h/recovery-r76/"marvel_prologue_native_map_owner.{c,h} "$s/experiments/marvel/"
cp "$out/build-prologue-physical-owners-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$out/PROLOGUE-PHYSICAL-OWNERS-STAGED-SOURCE-SHA256SUMS")
