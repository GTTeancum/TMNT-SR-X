# Optional native compiler-atomic path in pinned SDL

V12 actual normal guest showed repeated SDL_AtomicLock/SDL_AtomicTryLock user
PCs and the original SDL_atomic.obj hash lock slot 19 (of 32), with an
unchanged startup progress receipt while the Audio worker was in its genuine
endpoint preparation. Source file qualification is also present in earlier
sampled PCs. This is evidence of a contended fallback spin lock, not proof
that the source worker is deadlocked or the original audio endpoint failed.
Original `SDL_AtomicLock` spins 32 iterations then uses `SDL_Delay(0)`; source
comments explicitly warn that a timeslice yield is not guaranteed.

The opt-in patch builds an additional explicit object from the *existing*
pinned NXDK SDL2 `src/atomic/SDL_atomic.c` source, checking source SHA-256
`6f54a70806f6b565d726a048d4e247b7e21e8c5b841d65b9cd1a749e4cf52ac1`.
The source's own `HAVE_GCC_ATOMICS` path uses compiler native atomic CAS,
exchange, add and load rather than the shared fallback hash spin locks. No
source from any title, workers, messages, caller gates, source asset read,
thread ordering, source audio event, or original game resource is changed.
No SDK file or shared archive is mutated. The object is linked before the
unchanged library archive; the complete nine public definitions match the
original SDL_atomic.obj ABI. Do not use a stale opt-in object in a default
build; the builder explicitly rejects this. Stock/default paths unchanged.

Apply to the exact current source-only normal boot builder as `patch -p1
--fuzz=0 < original-native-sdl-sdk-atomics.opt-in.patch`, then use the
normal original continuation switches and explicit `--native-sdl-atomics`.
Do not apply to a running guest. This is a normal boot compatibility option,
not a separate native test or evidence of progress through source Logo.

Verification: actual pinned SDL source compiled native NXDK Clang i386 COFF
with `-std=gnu11 -O2 -DXBOX -D__XBOX__ -DHAVE_GCC_ATOMICS=1` and its own
include path. Original/opt-in `llvm-nm --defined-only --extern-only` symbol
sets exactly equal. Native object has no undefined symbols, no `_locks`
array, no `SDL_AtomicLock` calls. Native disassembly independently shows
locked cmpxchg for int/pointer CAS, memory xchg for exchange, locked xadd
for add, and aligned i386 mov loads (source __atomic_load_n seq_cst). Memory
barrier exports remain. No runtime SDK object or executable is committed.

Host contract fixture (not emulator/source occurrence):
```
S="$NXDK_DIR/lib/sdl/SDL2"
cc -std=gnu11 -O2 -fsanitize=undefined -fno-sanitize-recover=all \
  -DHAVE_GCC_ATOMICS=1 -D__clang_analyzer__ -include string.h \
  -I"$S/include" verify_native_sdl_atomic_sdk_path.c \
  "$S/src/atomic/SDL_atomic.c" -pthread -o /tmp/verify-atomic
/tmp/verify-atomic
```
Using the actual SDK implementation, wrong expected int/pointer CAS leaves
value unchanged, valid CAS, exchange old value, negative add, pointer get
and null transitions, four real concurrent threads (400,000 add and CAS
increments each) pass UBSan. Exact builder patch applies no fuzz and Python
syntax passes. No claim that this fixes V12 or yields native original
playback until the next actual normal startup candidate reaches it.
