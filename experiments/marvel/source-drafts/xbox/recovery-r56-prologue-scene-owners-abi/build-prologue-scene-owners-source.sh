#!/usr/bin/env bash
set -euo pipefail
r="$1";t="$2"
export NXDK_DIR="$t/nxdk" PATH="$t/nxdk/bin:$t/debian-local/usr/lib/llvm-19/bin:$t/debian-local/usr/bin:$PATH" LD_LIBRARY_PATH="$t/debian-local/usr/lib/x86_64-linux-gnu:$t/debian-local/usr/lib/llvm-19/lib:${LD_LIBRARY_PATH:-}"
unset MARVEL_RECOVERY_REUSE_VERIFIED
# context-obj must contain exact genuine compatible native platform seed objects.
python "$r/build.py" --source-root "$r" --stage "$r/egr-stage" --objects "$r/context-obj" --output "$r/future-prologue-scene-owners-compile-only" --mvis-sha 49a9da5e150a193e88e304e278910ad5f635a121c01a20fb21c73f9ec3840e59 --mart-sha 9aa807967f260a0b4cdc10e6570d630ee68a8c772e86957d6130d63262fb38fe --audio-catalog-sha df577e55995dfcd6f45dc2cc2c6d97b94672d4f3de0885dd074baf86443cd997 --joint --shared-master --remaining --dumpster --full-room --full-postreset --full-visibility --product-shell-compile --product-boot-compile --original-ctor --original-context-prefix --original-normal-continuation --native-sdl-atomics --original-stage-save-progress-join --future-original-physical-title-source-compile-only --future-prologue-source-compile-only --future-prologue-roster-source-compile-only --future-prologue-transport-source-compile-only --future-prologue-physical-owners-compile-only --future-prologue-scene-owners-compile-only > "$r/future-prologue-scene-owners-source-compile.log" 2>&1
