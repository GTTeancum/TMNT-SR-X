#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r93-saving-prefix-provider";p="$d/xbox/recovery-r92-saving-source-root";h="$d/high/recovery-r93"
(cd "$r";sha256sum -c "$p/PROLOGUE-SAVING-SOURCE-ROOT-STAGED-SOURCE-SHA256SUMS")
(cd "$h";printf '%s  SHA256SUMS\n' bb1bcc250ca9edbb48995fdfbf065752d120cb818f58fe19bdd2908e798d8802|sha256sum -c -;sha256sum -c SHA256SUMS)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
(cd "$q/egr-stage";patch -p1 --fuzz=0 < "$h/original-early-menu-base-disposed-popup-getter.opt-in.patch")
python "$x/transform-saving-prefix-provider.py" "$q"
cp "$r/build.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-SAVING-PREFIX-PROVIDER-STAGED-SOURCE-SHA256SUMS")
