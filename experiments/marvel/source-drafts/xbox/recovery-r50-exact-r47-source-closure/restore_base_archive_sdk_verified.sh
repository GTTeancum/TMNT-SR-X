#!/usr/bin/env bash
# Source recovery only; real archived base source compile seed, never guest.
set -euo pipefail
[[ $# == 3 ]] || { echo 'usage <canonical verified source root> <new private input copy> <new private base stage output>' >&2;exit 2; }
d=$(cd "$(dirname "$0")" && pwd);src=$(realpath "$1");copy=$(realpath -m "$2");out=$(realpath -m "$3");[[ ! -e "$copy" && ! -e "$out" ]]
: "${NXDK_DIR:?official SDK archive root required}"
sdk=$(realpath "$NXDK_DIR");t=$(dirname "$sdk")
python3 "$d/verify_canonical_build_closure.py" "$src" "$d/CANONICAL-NATIVE-SOURCE-GIT-BLOBS.txt"
python3 "$d/verify_nxdk_archive_pin.py" "$t"
export MARVEL_RECOVERY_NXDK_PIN_VERIFIER="$d/verify_nxdk_archive_pin.py"
cp -a "$src" "$copy"
# Remove only our own recovery scratch temporaries from the private COPY, not original source.
find "$copy" -type f \( -name "*.restore-b64" -o -name "*.new-b64" -o -name "*.restore-tmp" -o -name "*.restore-new-tmp" -o -name "*.priority-b64" -o -name "*.priority-tmp" -o -name "*.prio-tmp" \) -delete
# The archived SDK guard expects a Git checkout. The actual official public
# FETCH_HEAD is separately verified along with every installed tracked root
# file and all exact Gitlink archive files. No fake HEAD or source runtime gate.
python3 - "$copy/experiments/marvel/owned-load-local/build_copied_marvel_resource_gate.sh" <<'PY'
import pathlib,sys
p=pathlib.Path(sys.argv[1]);s=p.read_text()
old='''if [[ $(git -C "$NXDK_DIR" rev-parse HEAD) != "$pin" ]]; then
  printf 'This Xbox HAL/audio patch expects nxdk %s. See xbox/README.md.\\n' "$pin" >&2; exit 2
fi'''
new='''# Recovery-only official public archive source pin proof.
if ! python3 "${MARVEL_RECOVERY_NXDK_PIN_VERIFIER:?actual official archived SDK verifier needed}" "$(dirname "$NXDK_DIR")"; then
  printf 'This Xbox HAL/audio patch expects nxdk %s. See xbox/README.md.\\n' "$pin" >&2; exit 2
fi'''
assert s.count(old)==1,'archived exact SDK pin guard changed; do not bypass'
p.write_text(s.replace(old,new))
PY
# Existing exact base source patch creator and archived native platform seed.
bash "$copy/experiments/marvel/restore_recovered_base_stage.sh" "$copy" "$out"
