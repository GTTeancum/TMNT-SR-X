#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
p="$d/xbox/recovery-r60-prologue-diagnostic-constructor-abi";x="$d/xbox/recovery-r61-process-serializer-scope"
(cd "$r";sha256sum -c "$p/PROLOGUE-DIAGNOSTIC-CONSTRUCTOR-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$p/build-prologue-diagnostic-constructor-compile-only.py" "$q/build.py"
patch --batch --forward --fuzz=0 --dry-run -p1 -d "$q/egr-stage" <"$x/original-process-parisobject-static-source-scope.opt-in.patch"
patch --batch --forward --fuzz=0 -p1 -d "$q/egr-stage" <"$x/original-process-parisobject-static-source-scope.opt-in.patch"
(cd "$q";sha256sum -c "$x/PROCESS-SERIALIZER-STAGED-SOURCE-SHA256SUMS")
