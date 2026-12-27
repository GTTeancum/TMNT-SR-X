#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r87-alpha-program-owner";p="$d/xbox/recovery-r86-sprite-program-owner";w="$d/wave/recovery-r124-alpha-programs"
(cd "$r";sha256sum -c "$p/PROLOGUE-SPRITE-PROGRAM-OWNER-STAGED-SOURCE-SHA256SUMS")
(cd "$w";printf '%s\n' 'ea9da887cd484343199180c0604207a2bebbf7655ba244caf63cb186eff98702  marvel_original_alpha_programs.c' '4161319b6b4f125d1e06b31da2ddf68e55475917a790f0aba720769f95786bcf  marvel_original_alpha_programs.h' | sha256sum -c -)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$w"/marvel_original_alpha_programs.{c,h} "$s/"
python "$x/transform-alpha-program-owner.py" "$q"
cp "$x/build-alpha-program-owner-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-ALPHA-PROGRAM-OWNER-STAGED-SOURCE-SHA256SUMS")
