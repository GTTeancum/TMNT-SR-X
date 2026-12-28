#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";p="$d/xbox/recovery-r105-titletext-controller-source";x="$d/xbox/recovery-r107-player-save-character-gate"
(cd "$r";sha256sum -c "$p/TITLETEXT-CONTROLLER-R105-STAGED-SOURCE-SHA256SUMS")
test "$(sha256sum "$r/build.py"|cut -d' ' -f1)" = de2c0379caa49331204974a568044641487fb89401949d858dab28c00f6599a6
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done;cp "$r/build.py" "$q/build.py"
python "$x/transform-player-save-source.py" "$q"
python "$x/transform-prehero-source.py" "$q"
python "$x/transform-player-message-source.py" "$q"
python "$x/transform-player-save-root.py" "$q"
(cd "$q";sha256sum -c "$x/PLAYER-SAVE-CHARACTER-R107-STAGED-SOURCE-SHA256SUMS")
test "$(sha256sum "$q/build.py"|cut -d' ' -f1)" = 53c360ce2a402d64b09544711735bd45e6f2f5ee7ffc6c7ec85b48439e96e7a6
