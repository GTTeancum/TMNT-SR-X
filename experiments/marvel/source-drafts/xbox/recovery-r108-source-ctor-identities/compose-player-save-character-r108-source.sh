#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";p="$d/xbox/recovery-r107-player-save-character-gate";x="$d/xbox/recovery-r108-source-ctor-identities"
(cd "$r";sha256sum -c "$p/PLAYER-SAVE-CHARACTER-R107-STAGED-SOURCE-SHA256SUMS")
test "$(sha256sum "$r/build.py"|cut -d' ' -f1)" = 53c360ce2a402d64b09544711735bd45e6f2f5ee7ffc6c7ec85b48439e96e7a6
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done;cp "$r/build.py" "$q/build.py"
for s in source-ctor-identities base-save-order root-identities directory-authority stats-publish-order player-publish-order;do python "$x/transform-$s.py" "$q";done
(cd "$q";sha256sum -c "$x/PLAYER-SAVE-CHARACTER-R108-STAGED-SOURCE-SHA256SUMS")
test "$(sha256sum "$q/build.py"|cut -d' ' -f1)" = 53c360ce2a402d64b09544711735bd45e6f2f5ee7ffc6c7ec85b48439e96e7a6
