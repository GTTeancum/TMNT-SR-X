#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage"
x="$d/xbox/recovery-r78-binary-readers-row7";p="$d/xbox/recovery-r77-button-source-cache";h="$d/high/recovery-r86";m="$d/mission/round99-prologue-diagnostic-camblock-002"
(cd "$r";sha256sum -c "$p/PROLOGUE-BUTTON-SOURCE-CACHE-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for i in "$h" "$m";do (cd "$i";sha256sum -c SHA256SUMS);done
for f in "$h/original-process-binary-reader-source.opt-in.patch" "$m/original-prologue-diagnostic-camblock-row7-trigger-source.opt-in.patch";do patch --batch --forward --fuzz=0 --dry-run -p1 -d "$s" < "$f";patch --batch --forward --fuzz=0 -p1 -d "$s" < "$f";done
cp "$h"/marvel_original_binary_readers.{c,h} "$h/marvel_original_binary_reader_specs.inc" "$s/experiments/marvel/"
cp "$x/build-binary-readers-row7-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-BINARY-READERS-ROW7-STAGED-SOURCE-SHA256SUMS")
