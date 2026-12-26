#!/usr/bin/env bash
set -euo pipefail
sha(){ sha256sum "$1" | cut -d' ' -f1; }
root="$PWD";r="$root/marvel-runtime-recovered-v33";t="$root/marvel-toolchain";x="$t/xemu"
src="$root/marvel-verify/asset-host/product100-recovery-full-private"
inventory="$src.json"
[ "$(sha "$inventory")" = "${1:?approved private inventory sha256 required}" ]
d="$r/normal-v33-disc";readback="$r/normal-v33-readback";iso="$r/recovered-normal-v33.iso";v="$r/recovered-normal-v33"
[ "$(sha "$v.xbe")" = "${2:?verified actual V33 XBE sha256 required}" ]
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
"$t/nxdk/tools/extract-xiso/build/extract-xiso" -m -c "$d" "$iso" > "$r/normal-v33-pack.log" 2>&1
mkdir "$readback"; "$t/nxdk/tools/extract-xiso/build/extract-xiso" -x -d "$readback" "$iso" > "$r/normal-v33-readback.log" 2>&1
python "$root/marvel-recovered-source/experiments/marvel/verify_recovered_xiso_content.py" "$d" "$readback" "$root/marvel-assets/original/Marvel Cosmic Invasion/Content" --native-root "$src/MarvelNative" >> "$r/normal-v33-readback.log" 2>&1
sha256sum "$v.xbe" "$iso"
b="$x/authorized-user-inputs/extracted/MCPX/mcpx_1.0.bin";bios="$x/authorized-user-inputs/extracted/BIOS/xbox-4627_debug.bin";ee="$x/authorized-user-inputs/extracted/EEPROM/eeprom.bin";h="$x/xbox_hdd.qcow2"
python "$r/run_native_normal_logo_receipt.py" --bootrom "$b" --bootrom-sha256 "$(sha "$b")" --bios "$bios" --bios-sha256 "$(sha "$bios")" --eeprom "$ee" --eeprom-sha256 "$(sha "$ee")" --hdd "$h" --hdd-sha256 "$(sha "$h")" --iso "$iso" --iso-sha256 "$(sha "$iso")" --xemu "$x/squashfs-root/AppRun" --map-file "$v.map" --record-words 708 --actual-normal-main-record --actual-stage-list-startup --actual-stage-save-progress-join --actual-main-only-handoff --actual-title-native-producer --actual-passive-main-lifetime --normal-stall-stack-sampling --run-dir "$x/runs/product-normal-logo-v33" --timeout 2400 > "$r/normal-v33-run.log" 2>&1
