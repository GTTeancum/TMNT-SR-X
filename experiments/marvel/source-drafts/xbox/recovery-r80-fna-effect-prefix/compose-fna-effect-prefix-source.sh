#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r80-fna-effect-prefix";p="$d/xbox/recovery-r79-priority-list-source"
(cd "$r";sha256sum -c "$p/PROLOGUE-PRIORITY-LIST-SOURCE-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$x"/marvel_source_fna_cache.{c,h} "$s/"
python "$x/transform-fna-effects.py" "$s"
cp "$x/build-fna-effect-prefix-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-FNA-EFFECT-PREFIX-STAGED-SOURCE-SHA256SUMS")
