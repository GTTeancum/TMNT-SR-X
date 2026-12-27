#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r83-renderer-tail";p="$d/xbox/recovery-r82-fna-effect-collection";w="$d/wave/recovery-r121-alpha-test-effect"
(cd "$r";sha256sum -c "$p/PROLOGUE-FNA-EFFECT-COLLECTION-STAGED-SOURCE-SHA256SUMS")
(cd "$w";printf '%s\n' '0730608ed8e37f0ceaf2d43ac0895bdef364be9688629182b32ee5e1c641aa32  marvel_original_alpha_test_effect.c' 'd6f88b8ea829450fc4055b7b05847a299eba90a36dad5bb2edd836adca614a9b  marvel_original_alpha_test_effect.h' | sha256sum -c -)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$x"/marvel_source_renderer_init_tail.{c,h} "$x"/marvel_source_graphics_resources.{c,h} "$w"/marvel_original_alpha_test_effect.{c,h} "$s/"
python "$x/transform-renderer-tail.py" "$q"
cp "$x/build-renderer-tail-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-RENDERER-INIT-TAIL-STAGED-SOURCE-SHA256SUMS")
