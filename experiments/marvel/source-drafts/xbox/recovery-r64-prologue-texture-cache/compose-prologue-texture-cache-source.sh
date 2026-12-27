#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r64-prologue-texture-cache";p="$d/xbox/recovery-r63-prologue-diagnostic-reader"
(cd "$r";sha256sum -c "$p/PROLOGUE-DIAGNOSTIC-READER-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" <"$x/original-local-typed-cache-and-reloadable-key.opt-in.patch"
patch --batch --forward --fuzz=0 -p1 -d "$s" <"$x/original-local-typed-cache-and-reloadable-key.opt-in.patch"
cp "$x/"marvel_prologue_texture_cache.{c,h} "$s/experiments/marvel/"
cp "$x/build-prologue-texture-cache-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-TEXTURE-CACHE-STAGED-SOURCE-SHA256SUMS")
