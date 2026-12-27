#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r73-early-menu-settings";p="$d/xbox/recovery-r72-process-scene-root"
(cd "$r";sha256sum -c "$p/PROLOGUE-PROCESS-SCENE-ROOT-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
python "$x/transform-menu.py" "$q/egr-stage/experiments/marvel"
cp "$x/build-menu-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-EARLY-MENU-SETTINGS-STAGED-SOURCE-SHA256SUMS")
