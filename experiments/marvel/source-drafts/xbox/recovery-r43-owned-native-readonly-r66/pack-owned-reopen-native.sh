#!/usr/bin/env bash
set -euo pipefail
sha(){ sha256sum "$1" | cut -d' ' -f1; }
root="$PWD";r="$root/marvel-native-owned-reopen-r66";t="$root/marvel-toolchain";x="$t/xemu"
src="$root/marvel-verify/asset-host/product100-recovery-full-private"
inventory="$src.json"
[ "$(sha "$inventory")" = "${1:?approved private inventory sha256 required}" ]
d="$r/owned-readonly-r66-disc";readback="$r/owned-readonly-r66-readback";iso="$r/owned-reopen-native-r66.iso";v="$r/owned-reopen-native-r66"
[ "$(sha "$v.xbe")" = "${2:?verified actual R66 read-only XBE sha256 required}" ]
python - "$src" "$inventory" <<'PY'
import hashlib,json,pathlib,sys
p=pathlib.Path(sys.argv[1]); j=json.load(open(sys.argv[2])); rows=j['files']
assert j['actual_master_sha256']=='544419e18acd1e06973b6b731f604c1001472d58ff4e244d58a0190d68176078' and j['actual_master_sets']==100
actual={str(q.relative_to(p)):q for q in p.rglob('*') if q.is_file()}
assert actual.keys()==rows.keys()
for k,q in actual.items():
 assert not q.is_symlink() and q.stat().st_size==rows[k]['extent']
 with q.open('rb') as f: assert hashlib.file_digest(f,'sha256').hexdigest()==rows[k]['sha256'],k
print('Full independently reread exact private inventory',len(actual),'files,',sum(q.stat().st_size for q in actual.values()),'bytes',flush=True)
PY
mkdir "$d"; cp -al "$src/Marvel" "$src/MarvelNative" "$d/"; cp "$v.xbe" "$d/default.xbe"
"$t/nxdk/tools/extract-xiso/build/extract-xiso" -m -c "$d" "$iso" > "$r/owned-readonly-r66-pack.log" 2>&1
mkdir "$readback"; "$t/nxdk/tools/extract-xiso/build/extract-xiso" -x -d "$readback" "$iso" > "$r/owned-readonly-r66-readback.log" 2>&1
python "$root/marvel-recovered-source/experiments/marvel/verify_recovered_xiso_content.py" "$d" "$readback" "$root/marvel-assets/original/Marvel Cosmic Invasion/Content" --native-root "$src/MarvelNative" >> "$r/owned-readonly-r66-readback.log" 2>&1
sha256sum "$v.xbe" "$iso"
