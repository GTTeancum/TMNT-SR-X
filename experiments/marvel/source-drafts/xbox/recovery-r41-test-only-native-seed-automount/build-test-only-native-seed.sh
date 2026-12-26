#!/usr/bin/env bash
set -euo pipefail
d="$PWD/marvel-drafts/xbox/recovery-r41-test-only-native-seed-automount"; p="$d/private"; mkdir -p "$p"
f="$PWD/marvel-verify/asset-host/test-only-port-reopen-r65/mci-port-v1.sav"
python - "$f" "$p/marvel_private_seed_fixture.h" <<'PY'
import pathlib,hashlib,sys
b=pathlib.Path(sys.argv[1]).read_bytes();h=hashlib.sha256(b).digest()
assert len(b)==1991 and h.hex()=="4befb79188b4b67084065057f74abdd69210d79c207bd1cd01401ebca221d5d5"
pathlib.Path(sys.argv[2]).write_text("static const uint8_t fixture[]={"+",".join(map(str,b))+"};\nstatic const uint8_t fixture_sha[32]={"+",".join(map(str,h))+"};\n")
PY
r="$PWD/marvel-future-owned-reopen-source"; t="$PWD/marvel-toolchain"; n="$t/nxdk"
export NXDK_DIR="$n" PATH="$n/bin:$t/debian-local/usr/lib/llvm-19/bin:$t/debian-local/usr/bin:$PATH" LD_LIBRARY_PATH="$t/debian-local/usr/lib/x86_64-linux-gnu:$t/debian-local/usr/lib/llvm-19/lib:${LD_LIBRARY_PATH:-}"
nxdk-cc -std=gnu11 -ffunction-sections -fdata-sections -fno-fast-math -O1 -DTMNX_XBOX -DXBOX -D__XBOX__ -DTMNX_MARVEL_PRODUCT_BOOT_INPUT_CTOR -DTMNX_MARVEL_TEST_ONLY_PRIVATE_SEED -I"$r/xbox/compat" -I"$r/xbox/include" -I"$r/egr-stage/experiments/marvel" -I"$p" -c "$d/marvel_test_only_port_seed_main.c" -o "$p/seed.obj"
libs=(libnxdk_automount_d libpbkit libSDL2 libzlib libnxdk libnxdk_hal libwinapi libpdclib libxboxrt libnxdk_net nxdk_usb winmm libpng libjpeg); a=(); for k in "${libs[@]}";do a+=("$n/lib/$k.lib");done
nxdk-link -errorlimit:0 -out:"$p/seed.exe" -map:"$p/seed.map" -opt:ref -opt:icf -entry:WinMainCRTStartup -stack:524288 -include:_automount_d_drive "$p/seed.obj" "$r/context-obj/"{marvel_port_save_codec,marvel_port_save_storage,marvel_source_sha256,xbox_fs,decimal}.obj "${a[@]}" "$n/lib/xboxkrnl/libxboxkrnl.lib"
"$n/tools/cxbe/cxbe" -OUT:"$p/seed.xbe" -TITLE:"Marvel TEST ONLY Native Owned Fixture" "$p/seed.exe"
grep -q '_automount_d_drive ' "$p/seed.map"; grep -q '_marvel_port_save_store_new ' "$p/seed.map"; ! grep -q '_marvel_port_save_replace_owned ' "$p/seed.map"
mkdir "$p/disc" "$p/readback"; cp "$p/seed.xbe" "$p/disc/default.xbe"
x="$n/tools/extract-xiso/build/extract-xiso"
"$x" -m -c "$p/disc" "$p/seed.iso"; "$x" -x -d "$p/readback" "$p/seed.iso"
cmp "$p/seed.xbe" "$p/readback/default.xbe"; [ "$(find "$p/readback" -type f|wc -l)" = 1 ]
