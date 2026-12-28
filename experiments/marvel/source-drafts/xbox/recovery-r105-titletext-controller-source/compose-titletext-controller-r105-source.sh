#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";p="$d/xbox/recovery-r103-popup-info-source";x="$d/xbox/recovery-r105-titletext-controller-source"
(cd "$r";sha256sum -c "$p/POPUP-INFO-R103-STAGED-SOURCE-SHA256SUMS")
test "$(sha256sum "$r/build.py"|cut -d' ' -f1)" = c588cc3db3977f862f3b2c4f46ebb66f49a75f3053e0e9674314cb2a2278df90
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done;cp "$r/build.py" "$q/build.py"
python "$x/transform-titletext-controller.py" "$q"
(cd "$q";sha256sum -c "$x/TITLETEXT-CONTROLLER-R105-STAGED-SOURCE-SHA256SUMS")
test "$(sha256sum "$q/build.py"|cut -d' ' -f1)" = de2c0379caa49331204974a568044641487fb89401949d858dab28c00f6599a6
