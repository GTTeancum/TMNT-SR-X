#!/usr/bin/env bash
set -euo pipefail
q="$1";d="$2";sdk="$3";raw="$4";work="$5";s="$q/egr-stage/experiments/marvel"
mkdir -p "$work"
python - "$s/marvel_stage01_product_global_data.c" "$work/host-saving-global.c" <<'PY'
from pathlib import Path
import sys
v=Path(sys.argv[1]).read_text()
a=v.index('static MarvelCookedBytes key(');b=v.index('static bool fail(MarvelStage01ProductGlobalData*d)')
Path(sys.argv[2]).write_text('#include "marvel_stage01_product_global_data.h"\n#include "marvel_owned_files.h"\n#include "marvel_source_sha256.h"\n#include <stdlib.h>\n#include <string.h>\n'+v[a:b])
PY
cc -std=c11 -fsanitize=undefined -fno-sanitize-recover=all -DTMNX_MARVEL_MAIN_GAMEMENU_SOURCE \
 -I"$sdk/nxdk/lib/sdl/SDL2/include" -I"$s" -I"$s/owned-load-local" -I"$q/xbox/include" -I"$q/xbox/render" -I"$q/source" -I"$q/include" -I"$d" \
 "$d/verify-saving-source-cache.c" "$work/host-saving-global.c" "$q/experiments/marvel/owned-load-local/marvel_owned_files.c" \
 "$s/cooked_content_source.c" "$s/cooked_deflate.c" "$s/marvel_source_sha256.c" -Wl,-l:libSDL2-2.0.so.0 -lz -lm -o "$work/verify-saving-source-cache"
"$work/verify-saving-source-cache" "$raw"
