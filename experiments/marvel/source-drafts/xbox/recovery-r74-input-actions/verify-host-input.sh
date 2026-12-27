#!/usr/bin/env bash
set -euo pipefail
r="$1";d="$2";tool="$3";source="$4";private="$5"
p="$r/egr-stage/experiments/marvel";mkdir -p "$private"
python - "$source" "$private" <<'PY'
import zlib,sys,hashlib
from pathlib import Path
root,out=map(Path,sys.argv[1:])
expected=[
("Global/EngineSettings",687,"0ed96ab499640b34c7a8ac5cac71121627b786fcee2914e067cc6ed586fe3aad",1457,"8e79a1131a2efbd793586ad0f23c73a651840edc69fc3871c8e6c849a1bbad24"),
("Global/InputActionSets",81,"7d295650cad76a97240c9c357e7924769e93f34a2ae02dfa894d2f40c4fa6b9b",185,"ee96471531017e883b836145b0ab4404ea149cc493fc5eb2832d1af6f9b0d2a8"),
("InputActions/Menu",446,"ec20f5d4768baef7a004499ecf738d7e160dccee2e093a9492cbcd4321ea7093",4226,"24572238af3b5bf137a9f3ee05b7f643e81d37d40f186e0a1c0ff9936e1fc139"),
("InputActions/Player",416,"204650823171b819efec8d587ad1ceb8b5d9f2c65a648cfc008f6c650a1c4734",3320,"5b3f6a91930d3f3f14631cec47f6feca5f5d09fb3ae8698272989b31db907c1a")]
for i,(k,n,h,m,g) in enumerate(expected):
 a=(root/(k+'.zpbn')).read_bytes();assert len(a)==n and hashlib.sha256(a).hexdigest()==h
 z=zlib.decompressobj(-15);b=z.decompress(a)+z.flush();assert z.eof and not z.unused_data and not z.unconsumed_tail
 assert len(b)==m and hashlib.sha256(b).hexdigest()==g
 (out/f'{i}.bin').write_bytes(b)
PY
gcc -std=c11 -DTMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT -fsanitize=undefined -fno-sanitize-recover=all -ffunction-sections -fdata-sections -I "$p" -I "$r/xbox/include" -I "$tool/nxdk/lib/sdl/SDL2/include" "$d/verify_input_source_phases.c" "$p"/{marvel_stage01_source_input_registry,marvel_source_object_cache,marvel_stage01_source_menu,cooked_boot_settings,cooked_player_input_catalog,cooked_scene_read}.c -Wl,--gc-sections -lm -o "$private/verify"
"$private/verify" "$private"/{0,1,2,3}.bin
