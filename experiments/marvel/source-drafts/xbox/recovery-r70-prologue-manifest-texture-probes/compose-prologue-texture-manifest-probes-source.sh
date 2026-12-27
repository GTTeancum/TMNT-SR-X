#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r70-prologue-manifest-texture-probes";p="$d/xbox/recovery-r69-prologue-diagnostic-path-reader"
(cd "$r";sha256sum -c "$p/PROLOGUE-DIAGNOSTIC-PATH-READER-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$x/original-nested-texture-manifest-source-probes.opt-in.patch"
patch --batch --forward --fuzz=0 -p1 -d "$s" <"$x/original-nested-texture-manifest-source-probes.opt-in.patch"
cp "$x/build-prologue-texture-manifest-probes-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-TEXTURE-MANIFEST-PROBES-STAGED-SOURCE-SHA256SUMS")
