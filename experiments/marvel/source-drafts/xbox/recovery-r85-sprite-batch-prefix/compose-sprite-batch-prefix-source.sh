#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r85-sprite-batch-prefix";p="$d/xbox/recovery-r84-recursive-menu-enemy-prefix"
(cd "$r";sha256sum -c "$p/PROLOGUE-RECURSIVE-MENU-ENEMY-PREFIX-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$x"/marvel_source_sprite_batch.{c,h} "$s/"
python "$x/transform-sprite-batch-prefix.py" "$q"
cp "$x/build-sprite-batch-prefix-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-SPRITE-BATCH-PREFIX-STAGED-SOURCE-SHA256SUMS")
