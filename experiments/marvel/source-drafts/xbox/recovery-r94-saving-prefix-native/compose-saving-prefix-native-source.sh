#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
x="$d/xbox/recovery-r94-saving-prefix-native";p="$d/xbox/recovery-r93-saving-prefix-provider"
(cd "$r";sha256sum -c "$p/PROLOGUE-SAVING-PREFIX-PROVIDER-STAGED-SOURCE-SHA256SUMS")
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
cp "$r/build.py" "$q/build.py"
python "$x/transform-saving-prefix-native.py" "$q"
cmp "$q/build.py" "$x/build-saving-prefix-native.py"
(cd "$q";sha256sum -c "$x/SAVING-PREFIX-NATIVE-STAGED-SOURCE-SHA256SUMS")
