#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3"
p="$d/xbox/recovery-r98-synchronous-alpha-proof";x="$d/xbox/recovery-r99-popup-cache-source";h="$d/high/recovery-r94";h2="$d/high/recovery-r104"
(cd "$r";sha256sum -c "$p/SAVING-PREFIX-ALPHA-R98-STAGED-SOURCE-SHA256SUMS")
(cd "$h";printf '%s  SHA256SUMS\n' aad3e493aff804dd3686c3a796943f0128a6ad9822f541eea46a5b08348875df|sha256sum -c -;sha256sum -c SHA256SUMS)
(cd "$h2";printf '%s  SHA256SUMS\n' 32483734107398c1741fda970157a2f23670b32358afd4c4481cfed48a2bb67d|sha256sum -c -;sha256sum -c SHA256SUMS)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done;cp "$r/build.py" "$q/build.py"
(cd "$q/egr-stage";patch -p1 --fuzz=0 < "$h/original-popup-warning-retained-texture-source.opt-in.patch")
for f in marvel_warning_source_texture.h marvel_warning_nine_source_owner.c marvel_warning_nine_source_owner.h;do cp "$h/$f" "$q/egr-stage/experiments/marvel/";done
for f in marvel_popup_warning_prefix_owner.c marvel_popup_warning_prefix_owner.h;do cp "$h2/$f" "$q/egr-stage/experiments/marvel/";done
python "$x/transform-popup-cache-source.py" "$q"
(cd "$q";sha256sum -c "$x/SAVING-POPUP-CACHE-R99-STAGED-SOURCE-SHA256SUMS")
