#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r89-early-gamemenu-cache";p="$d/xbox/recovery-r88-context-targets"
(cd "$r";sha256sum -c "$p/PROLOGUE-CONTEXT-TARGETS-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
python "$x/transform-early-menu-process.py" "$q"
cp "$x/build-early-gamemenu-cache-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-EARLY-GAMEMENU-CACHE-STAGED-SOURCE-SHA256SUMS")
