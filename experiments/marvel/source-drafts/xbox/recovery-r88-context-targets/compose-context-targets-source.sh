#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r88-context-targets";p="$d/xbox/recovery-r87-alpha-program-owner"
(cd "$r";sha256sum -c "$p/PROLOGUE-ALPHA-PROGRAM-OWNER-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$x"/marvel_source_context_targets.{c,h} "$s/"
python "$x/transform-context-targets.py" "$q"
cp "$x/build-context-targets-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-CONTEXT-TARGETS-STAGED-SOURCE-SHA256SUMS")
