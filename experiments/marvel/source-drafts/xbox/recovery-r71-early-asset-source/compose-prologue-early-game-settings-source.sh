#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r71-early-asset-source";p="$d/xbox/recovery-r70-prologue-manifest-texture-probes";a="$d/assets/recovery-r96"
(cd "$r";sha256sum -c "$p/PROLOGUE-TEXTURE-MANIFEST-PROBES-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
(cd "$a";sha256sum -c SHA256SUMS)
patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$x/original-first-settings-asset-source-prefix.opt-in.patch"
patch --batch --forward --fuzz=0 -p1 -d "$s" <"$x/original-first-settings-asset-source-prefix.opt-in.patch"
cp "$a/"marvel_game_loaded_death_animation.{c,h} "$s/experiments/marvel/"
cp "$x/build-prologue-early-game-settings-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-EARLY-GAME-SETTINGS-STAGED-SOURCE-SHA256SUMS")
