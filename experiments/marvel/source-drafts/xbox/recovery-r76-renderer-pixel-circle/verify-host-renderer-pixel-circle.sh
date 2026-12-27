#!/usr/bin/env bash
set -euo pipefail
r="$1";d="$2";source="$3";private="$4"
p="$r/egr-stage/experiments/marvel";mkdir -p "$private"
gcc -std=c11 -fsanitize=undefined -fno-sanitize-recover=all -ffunction-sections -fdata-sections -I "$p" "$d/verify_renderer_pixel_circle_source.c" "$p"/{marvel_source_object_cache,cooked_deflate,marvel_source_sha256}.c -Wl,--gc-sections -lz -o "$private/verify"
"$private/verify" "$source/Global/pixel.zxnb" "$source/Global/Circle.zxnb"
