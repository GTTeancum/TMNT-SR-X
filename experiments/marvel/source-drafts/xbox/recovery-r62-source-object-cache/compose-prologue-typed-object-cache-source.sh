#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r62-source-object-cache";p="$d/xbox/recovery-r61-process-serializer-scope"
(cd "$r";sha256sum -c "$p/PROCESS-SERIALIZER-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$x/build-prologue-typed-object-cache-compile-only.py" "$q/build.py"
patch --batch --forward --fuzz=0 --dry-run -p1 -d "$q/egr-stage" <"$x/original-first-engine-typed-object-cache.opt-in.patch"
patch --batch --forward --fuzz=0 -p1 -d "$q/egr-stage" <"$x/original-first-engine-typed-object-cache.opt-in.patch"
cp "$x/"marvel_source_object_cache.{c,h} "$q/egr-stage/experiments/marvel/"
(cd "$q";sha256sum -c "$x/PROLOGUE-TYPED-OBJECT-CACHE-STAGED-SOURCE-SHA256SUMS")
