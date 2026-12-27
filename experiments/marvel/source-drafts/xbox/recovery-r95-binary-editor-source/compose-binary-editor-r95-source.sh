#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r95-binary-editor-source";p="$d/xbox/recovery-r94-saving-prefix-native";h="$d/high/recovery-r95"
(cd "$r";sha256sum -c "$p/SAVING-PREFIX-NATIVE-STAGED-SOURCE-SHA256SUMS")
(cd "$h";printf '%s  SHA256SUMS\n' 34542ddfaf5d450bd5366d6af8cc2de33a87965b742cbdb9caa2b822e26c20f1|sha256sum -c -;sha256sum -c SHA256SUMS)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$r/build.py" "$q/build.py"
(cd "$q/egr-stage";patch -p1 --fuzz=0 < "$h/original-binary-reader-early-editor-getter.opt-in.patch")
python "$x/transform-binary-editor-root.py" "$q"
(cd "$q";sha256sum -c "$x/SAVING-PREFIX-R95-STAGED-SOURCE-SHA256SUMS")
