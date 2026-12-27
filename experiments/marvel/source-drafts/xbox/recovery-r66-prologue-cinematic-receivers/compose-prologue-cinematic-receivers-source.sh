#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r66-prologue-cinematic-receivers";p="$d/xbox/recovery-r65-prologue-first-static-camera";m="$d/mission/round95-prologue-cinematic-receivers"
(cd "$r";sha256sum -c "$p/PROLOGUE-FIRST-STATIC-CAMERA-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
(cd "$m";sha256sum -c SHA256SUMS)
patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$m/original-prologue-room-message-actual-listener.opt-in.patch"
patch --batch --forward --fuzz=0 -p1 -d "$s" <"$m/original-prologue-room-message-actual-listener.opt-in.patch"
cp "$m/"marvel_product_prologue_camera_cinematic.{c,h} "$m/"marvel_product_prologue_cinematic_receivers.{c,h} "$m/"marvel_prologue_cinematic_identity.h "$s/experiments/marvel/"
cp "$x/build-prologue-cinematic-receivers-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-CINEMATIC-RECEIVERS-STAGED-SOURCE-SHA256SUMS")
