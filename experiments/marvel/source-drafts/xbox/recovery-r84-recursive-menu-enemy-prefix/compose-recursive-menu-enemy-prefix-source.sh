#!/usr/bin/env bash
set -euo pipefail
r="$1";q="$2";d="$3";s="$q/egr-stage/experiments/marvel"
x="$d/xbox/recovery-r84-recursive-menu-enemy-prefix";p="$d/xbox/recovery-r83-renderer-tail";w="$d/wave/recovery-r122-sprite-effect"
(cd "$r";sha256sum -c "$p/PROLOGUE-RENDERER-INIT-TAIL-STAGED-SOURCE-SHA256SUMS")
for f in "$d/high/recovery-r88" "$d/mission/round102-prologue-diagnostic-rusher-prefix" "$d/mission/round103-prologue-enemy-base-prefix";do (cd "$f";sha256sum -c SHA256SUMS);done
(cd "$w";printf '%s\n' '4bd2383fc009b0ef5d97c2f162d930b70319a5a6bab13f82a78c0e9becc4be85  marvel_original_sprite_effect.c' 'cd7f73bca9d38dad9af93e73381c5fb5fc5808e7f72ec0663f02e5709b3c864b  marvel_original_sprite_effect.h' | sha256sum -c -)
mkdir "$q";for f in egr-stage experiments include source tools xbox;do cp -a "$r/$f" "$q/";done
for p in "$d/high/recovery-r88/original-recursive-menu-source.opt-in.patch" "$d/mission/round102-prologue-diagnostic-rusher-prefix/original-prologue-diagnostic-row10-rusher-prefix.opt-in.patch";do
 patch --batch --forward --fuzz=0 --dry-run -p1 -d "$q/egr-stage" < "$p"
 patch --batch --forward --fuzz=0 -p1 -d "$q/egr-stage" < "$p"
done
cp "$d/high/recovery-r88"/marvel_recursive_menu_reader.{c,h} "$s/"
cp "$d/mission/round102-prologue-diagnostic-rusher-prefix"/marvel_prologue_diagnostic_rusher.{c,h} "$s/"
p="$d/mission/round103-prologue-enemy-base-prefix/original-prologue-diagnostic-enemy-ctor-prefix.opt-in.patch";patch --batch --forward --fuzz=0 --dry-run -p1 -d "$q/egr-stage" < "$p";patch --batch --forward --fuzz=0 -p1 -d "$q/egr-stage" < "$p"
cp "$d/mission/round103-prologue-enemy-base-prefix"/marvel_enemy_ctor_settings.{c,h} "$d/mission/round103-prologue-enemy-base-prefix"/marvel_prologue_diagnostic_enemy_ctor.{c,h} "$s/"
cp "$w"/marvel_original_sprite_effect.{c,h} "$s/"
cp "$x/build-recursive-menu-enemy-prefix-compile-only.py" "$q/build.py"
(cd "$q";sha256sum -c "$x/PROLOGUE-RECURSIVE-MENU-ENEMY-PREFIX-STAGED-SOURCE-SHA256SUMS")
