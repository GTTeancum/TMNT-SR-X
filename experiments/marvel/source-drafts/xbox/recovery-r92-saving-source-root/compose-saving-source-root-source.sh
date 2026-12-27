#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r92-saving-source-root";p="$d/xbox/recovery-r91-saving-nested-cache";h="$d/high/recovery-r92"
(cd "$r";sha256sum -c "$p/PROLOGUE-SAVING-NESTED-CACHE-STAGED-SOURCE-SHA256SUMS")
(cd "$h";printf '%s  SHA256SUMS\n' 6db115c1e8c7872c7b4d73312346e95d41580de720238d4d6e55b2743e8a339f|sha256sum -c -;sha256sum -c SHA256SUMS)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
(cd "$q/egr-stage";patch -p1 --fuzz=0 < "$h/original-savinghud-typed-native-source.opt-in.patch")
cp "$h"/marvel_saving_source_owner.{c,h} "$q/egr-stage/experiments/marvel/"
python "$x/transform-saving-source-root.py" "$q"
cp "$x/build-saving-source-root-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-SAVING-SOURCE-ROOT-STAGED-SOURCE-SHA256SUMS")
