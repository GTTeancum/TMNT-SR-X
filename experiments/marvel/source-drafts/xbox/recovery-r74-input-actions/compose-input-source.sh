#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r74-input-actions";p="$d/xbox/recovery-r73-early-menu-settings"
(cd "$r";sha256sum -c "$p/PROLOGUE-EARLY-MENU-SETTINGS-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
python "$x/transform-input.py" "$q/egr-stage/experiments/marvel"
cp "$x/build-input-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-INPUT-ACTIONS-STAGED-SOURCE-SHA256SUMS")
