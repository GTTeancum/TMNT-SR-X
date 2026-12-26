#!/usr/bin/env bash
set -euo pipefail
sha(){ sha256sum "$1"|cut -d' ' -f1; }
q="$PWD/marvel-native-owned-reopen-r66";x="$PWD/marvel-toolchain/xemu"; seed="$x/runs/test-only-native-owned-seed-r41/disk.qcow2"
b="$x/authorized-user-inputs/extracted/MCPX/mcpx_1.0.bin";bios="$x/authorized-user-inputs/extracted/BIOS/xbox-4627_debug.bin";ee="$x/authorized-user-inputs/extracted/EEPROM/eeprom.bin"
[ "$(sha "$seed")" = d4f92d4f955ba3938ceba8d269f980775ca4b15b50c9e71c1bedc782dedd42c9 ]
[ "$(sha "$x/xbox_hdd.qcow2")" = eb35d069715dfc0d37cfac086a0b73a89a02e8f12519cd8eda82ad479d1a4eed ]
[ "$(sha "$q/owned-reopen-native-r66.iso")" = 56f8c780520e4a7d55b2697a0ca3d7a1dea2d5daf24adbbcaa5d7741967bcb7a ]
[ "$(sha "$q/owned-reopen-native-r66.map")" = 5a1641c20d64487ff262c3128a47d8b3fe0093096148a8258292e4afeee872ac ]
python "$q/run_native_owned_reopen_receipt.py" --bootrom "$b" --bootrom-sha256 "$(sha "$b")" --bios "$bios" --bios-sha256 "$(sha "$bios")" --eeprom "$ee" --eeprom-sha256 "$(sha "$ee")" --hdd "$seed" --hdd-sha256 "$(sha "$seed")" --iso "$q/owned-reopen-native-r66.iso" --iso-sha256 "$(sha "$q/owned-reopen-native-r66.iso")" --xemu "$x/squashfs-root/AppRun" --map-file "$q/owned-reopen-native-r66.map" --record-words 658 --actual-normal-main-record --actual-native-owned-reopen-record --expected-owned-fixture-sha256 4befb79188b4b67084065057f74abdd69210d79c207bd1cd01401ebca221d5d5 --expected-owned-fixture-size 1991 --normal-stall-stack-sampling --run-dir "$x/runs/product-normal-owned-reopen-r66" --timeout 2400
