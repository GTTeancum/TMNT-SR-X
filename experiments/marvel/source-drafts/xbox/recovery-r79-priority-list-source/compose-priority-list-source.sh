#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r79-priority-list-source";p="$d/xbox/recovery-r78-binary-readers-row7"
w="$d/wave/recovery-r118-priority-source";w17="$d/wave/recovery-r117-actual-render-list";w15="$d/wave/recovery-r115-camera-parent-composite"
(cd "$r";sha256sum -c "$p/PROLOGUE-BINARY-READERS-ROW7-STAGED-SOURCE-SHA256SUMS")
for i in "$w" "$w17" "$w15";do (cd "$i";sha256sum -c SHA256SUMS);done
(cd "$r/egr-stage/experiments/marvel";sha256sum -c "$w/EXACT-R76-BASE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$w"/marvel_product_render_priority_source.{c,h} "$w"/transformed/* "$s/"
cp "$w17"/combined/marvel_prologue_camera_pass.{c,h} "$s/"
test "$(sha256sum "$q/xbox/render/render.c"|cut -d' ' -f1)" = 8a9fb397ffb6ce3b266ebc96b387db8c1534ee7be07ecfe4251b58afadbd2022
cp "$w15/combined/render.c" "$q/xbox/render/render.c"
python "$x/transform-priority-list.py" "$s"
cp "$x/build-priority-list-source-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-PRIORITY-LIST-SOURCE-STAGED-SOURCE-SHA256SUMS")
