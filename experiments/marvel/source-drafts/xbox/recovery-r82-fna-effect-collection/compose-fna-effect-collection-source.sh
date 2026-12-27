#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r82-fna-effect-collection";p="$d/xbox/recovery-r81-main-reader-row9";w="$d/wave/recovery-r120-fna-effect-parameters"
(cd "$r";sha256sum -c "$p/PROLOGUE-MAIN-READER-ROW9-STAGED-SOURCE-SHA256SUMS")
(cd "$w";printf '%s\n' 'f9d471afe2e47d7b6406ca4202abacb14a38b918b61a8f204c461d0c3edb02b7  marvel_original_effect_parameters.c' 'b0e47aa3f8c7aa858504304ccfddce947670fcda8e40db7f9ce9a3d065dc627f  marvel_original_effect_parameters.h' | sha256sum -c -)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$w"/marvel_original_effect_parameters.{c,h} "$s/"
python "$x/transform-fna-collection.py" "$s"
cp "$x/build-fna-effect-collection-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-FNA-EFFECT-COLLECTION-STAGED-SOURCE-SHA256SUMS")
