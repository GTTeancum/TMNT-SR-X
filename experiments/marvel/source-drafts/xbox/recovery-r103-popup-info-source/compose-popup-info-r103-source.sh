#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
p="$d/xbox/recovery-r100-popup-warning-root";x="$d/xbox/recovery-r103-popup-info-source"
h="$d/high/recovery-r106";j="$d/high/recovery-r112"
(cd "$r";sha256sum -c "$p/POPUP-WARNING-R100-STAGED-SOURCE-SHA256SUMS")
test "$(sha256sum "$r/build.py"|cut -d' ' -f1)" = 9eeec5f99240c57b460caaf928b4884e5a4aeb2bf85da99f420d6028d3be08cc
(cd "$h";sha256sum -c SHA256SUMS);(cd "$j";sha256sum -c SHA256SUMS)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done;cp "$r/build.py" "$q/build.py"
patch --batch --forward --fuzz=0 -p1 -d "$q/egr-stage" < "$h/original-popup-info-retained-texture-source.opt-in.patch"
cp "$h"/marvel_info_nine_source_owner.{c,h} "$h/marvel_info_source_texture.h" "$s/"
patch --batch --forward --fuzz=0 -p1 -d "$q/egr-stage" < "$j/original-info-native-retained-loader-call.opt-in.patch"
python "$x/transform-info-cache.py" "$q"
python "$x/transform-info-root.py" "$q"
(cd "$q";sha256sum -c "$x/POPUP-INFO-R103-STAGED-SOURCE-SHA256SUMS")
test "$(sha256sum "$q/build.py"|cut -d' ' -f1)" = c588cc3db3977f862f3b2c4f46ebb66f49a75f3053e0e9674314cb2a2278df90
