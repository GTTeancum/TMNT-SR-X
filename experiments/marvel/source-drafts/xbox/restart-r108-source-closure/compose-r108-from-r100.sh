#!/usr/bin/env bash
set -euo pipefail
# Inputs: independently restored verified R100 source root, staged source-draft root,
# and an empty new output parent. No native binaries/asset bytes are read or copied.
test "$#" = 3 || { echo 'Usage: compose-r108-from-r100.sh VERIFIED_R100_SOURCE DRAFT_ROOT NEW_OUTPUT_PARENT' >&2; exit 64; }
r=$(realpath "$1"); d=$(realpath "$2"); out=$(realpath -m "$3"); test ! -e "$out"; mkdir "$out"
for name in recovery-r100-popup-warning-root recovery-r103-popup-info-source recovery-r105-titletext-controller-source recovery-r107-player-save-character-gate recovery-r108-source-ctor-identities; do (cd "$d/xbox/$name" && sha256sum -c SHA256SUMS); done
bash "$d/xbox/recovery-r103-popup-info-source/compose-popup-info-r103-source.sh" "$r" "$out/r103" "$d"
bash "$d/xbox/recovery-r105-titletext-controller-source/compose-titletext-controller-r105-source.sh" "$out/r103" "$out/r105" "$d"
bash "$d/xbox/recovery-r107-player-save-character-gate/compose-player-save-character-r107-source.sh" "$out/r105" "$out/r107" "$d"
bash "$d/xbox/recovery-r108-source-ctor-identities/compose-player-save-character-r108-source.sh" "$out/r107" "$out/r108" "$d"
(cd "$out/r108" && sha256sum -c "$d/xbox/recovery-r108-source-ctor-identities/PLAYER-SAVE-CHARACTER-R108-STAGED-SOURCE-SHA256SUMS")
