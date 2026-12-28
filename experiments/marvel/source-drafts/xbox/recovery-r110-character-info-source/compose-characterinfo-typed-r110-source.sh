#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";x="$d/xbox/recovery-r110-character-info-source";h="$d/high/recovery-r127-character-typed-reader"
(cd "$r";sha256sum -c "$d/xbox/recovery-r108-source-ctor-identities/PLAYER-SAVE-CHARACTER-R108-STAGED-SOURCE-SHA256SUMS")
test "$(sha256sum "$r/build.py"|cut -d' ' -f1)" = 53c360ce2a402d64b09544711735bd45e6f2f5ee7ffc6c7ec85b48439e96e7a6
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done;cp "$r/build.py" "$q/build.py"
for s in character-cache character-root character-helper-bind;do python "$x/transform-$s.py" "$q";done
(cd "$h";sha256sum -c SHA256SUMS)
(cd "$q/egr-stage";patch --batch --fuzz=0 -p1 < "$h/original-character-lazy-speed-reader.opt-in.patch";patch --batch --fuzz=0 -p1 < "$h/original-character-source-read-visits.opt-in.patch")
for f in marvel_character_info_source_read.c marvel_character_info_source_read.h marvel_character_info_ctor_specs.inc;do cp "$h/$f" "$q/egr-stage/experiments/marvel/";done
