#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r68-process-manifest";p="$d/xbox/recovery-r67-prologue-raw-texture-source";a="$d/assets/recovery-r95"
(cd "$r";sha256sum -c "$p/PROLOGUE-RAW-TEXTURE-SOURCE-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
(cd "$a";sha256sum -c SHA256SUMS)
patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$x/original-process-engine-manifest-source-root.opt-in.patch"
patch --batch --forward --fuzz=0 -p1 -d "$s" <"$x/original-process-engine-manifest-source-root.opt-in.patch"
cp "$a/"marvel_original_manifest_files.{c,h} "$s/experiments/marvel/"
cp "$x/build-prologue-process-manifest-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-PROCESS-MANIFEST-STAGED-SOURCE-SHA256SUMS")
