#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r86-sprite-program-owner";p="$d/xbox/recovery-r85-sprite-batch-prefix";w="$d/wave/recovery-r123-sprite-programs"
(cd "$r";sha256sum -c "$p/PROLOGUE-SPRITE-BATCH-PREFIX-STAGED-SOURCE-SHA256SUMS")
(cd "$w";printf '%s\n' 'c554781bab4c8221abbb887bd5ac94b40b891b007916d141ae35123ea222819b  marvel_original_sprite_programs.c' '1c71bfd4650b3aca53228ca8cdb9e90355e7a1930f7e2b6ba87699e342476447  marvel_original_sprite_programs.h' | sha256sum -c -)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$w"/marvel_original_sprite_programs.{c,h} "$s/"
python "$x/transform-sprite-program-owner.py" "$q"
cp "$x/build-sprite-program-owner-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-SPRITE-PROGRAM-OWNER-STAGED-SOURCE-SHA256SUMS")
