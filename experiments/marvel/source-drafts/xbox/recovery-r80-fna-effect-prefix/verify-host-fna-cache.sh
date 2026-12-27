#!/usr/bin/env bash
set -euo pipefail
r="$1";d="$2";private="$3";p="$r/egr-stage/experiments/marvel";mkdir -p "$private"
gcc -std=c11 -fsanitize=undefined -fno-sanitize-recover=all -I "$p" "$d/verify_fna_cache.c" "$p/marvel_source_fna_cache.c" -o "$private/verify"
"$private/verify"
