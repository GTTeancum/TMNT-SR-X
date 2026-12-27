#!/usr/bin/env bash
set -euo pipefail
r="$1";d="$2";source="$3";private="$4"
p="$r/egr-stage/experiments/marvel";mkdir -p "$private"
gcc -std=c11 -fsanitize=undefined -fno-sanitize-recover=all -ffunction-sections -fdata-sections -I "$p" "$d/verify_button_source_cache.c" "$p"/{marvel_controller_source_paths,marvel_source_object_cache,cooked_deflate,marvel_source_sha256}.c -Wl,--gc-sections -lz -o "$private/verify"
"$private/verify" "$source"
