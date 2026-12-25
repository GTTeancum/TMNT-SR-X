#!/usr/bin/env bash
# Actual original FXB native mathematical interpreter fixture. Private
# output only; no source asset retrieval, no normal source Renderer claim.
set -euo pipefail
[[ $# == 4 ]] || { echo "usage: $0 <source-experiments-dir> <corrected-effect-program.c> <authorized-original-Content> <private-output-dir>" >&2; exit 2; }
src=$(realpath "$1"); program=$(realpath "$2"); content=$(realpath "$3"); out=$(realpath -m "$4")
self=$(cd "$(dirname "$0")" && pwd)
: "${NXDK_DIR:?Set exact verified NXDK_DIR and LLVM19 user-local PATH}"
[[ ! -e "$out" ]] || { echo "choose new private output directory" >&2; exit 2; }
grep -q 'shader_exp2' "$program"
mkdir -p "$out/disc/Marvel/Shaders" "$out/disc/MarvelNative/manifest" "$out/readback"
cp "$self/marvel_original_effect_scope_main.c" "$out/main.c"
cp "$program" "$out/marvel_original_effect_program.c"
cp "$src/marvel_original_effect_program.h" "$src/marvel_source_sha256.c" "$src/marvel_source_sha256.h" "$src/cooked_scene_read.h" "$out/"
cat > "$out/Makefile" <<'MK'
XBE_TITLE = Marvel\ source\ effect\ fixture
SRCS = $(CURDIR)/main.c $(CURDIR)/marvel_original_effect_program.c $(CURDIR)/marvel_source_sha256.c
CFLAGS += -DTMNX_XBOX
NXDK_LDFLAGS += -map:$(CURDIR)/effect-scope.map
include $(NXDK_DIR)/Makefile
MK
make -C "$out" -j4 >"$out/build.log" 2>&1
for key in IndexedEffect SimpleShaderEffect GradientFontEffect InnerOutlineFontEffect InnerGlowFontEffect TintedFlashEffect IndexedTintedFlashEffect OutlineEffect CRTFilterEffect;do
 [[ -f "$content/Shaders/$key.fxb" && ! -L "$content/Shaders/$key.fxb" ]]
 cp "$content/Shaders/$key.fxb" "$out/disc/Marvel/Shaders/"
done
python3 "$src/marvel_original_effect_source_manifest.py" "$content" "$out/disc/MarvelNative/manifest/OriginalEffects.msfx" >"$out/stage-effect.log"
echo "d1d758d2079b81fc29cbf6a47e16ea838d9a661a6f0a3b08603907e7fb304b6e  $out/disc/MarvelNative/manifest/OriginalEffects.msfx" |sha256sum -c -
cp "$out/bin/default.xbe" "$out/disc/default.xbe"
x="$NXDK_DIR/tools/extract-xiso/build/extract-xiso"
"$x" -c "$out/disc" "$out/effect-scope.iso" >"$out/iso-build.log" 2>&1
"$x" -x -d "$out/readback" "$out/effect-scope.iso" >"$out/iso-readback.log" 2>&1
python3 - "$out" <<'PY'
import pathlib,hashlib,sys
r=pathlib.Path(sys.argv[1])
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def f(p):return {str(x.relative_to(p)):(x.stat().st_size,sha(x)) for x in p.rglob('*') if x.is_file()}
assert f(r/'disc')==f(r/'readback') and len(f(r/'disc'))==11
print('11 actual exact XISO readback files')
print('XBE',sha(r/'bin/default.xbe'),'ISO',sha(r/'effect-scope.iso'))
PY
