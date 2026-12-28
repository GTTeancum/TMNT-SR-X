# Original shared Character constructor prebase defaults

Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58 and ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original Character #4989 IL00d7–02cc: exact 39 field stores including actual #3006 Range (two Single fields, no normalization), #18371 Impulse typed value ctor (two direct stores, no physical force application), 17 distinct genuine AnimationID constructor occurrences through canonical R186 (9 named,8 default, including explicit empty string), exact source constants, genuine prior prefix proof and distinct child admission. Stops before final prebase tail, no actual actor/asset or whole ctor completion. Exact R186 nested ctor claims verified for each original ID (17049/50,16777/78,9156/57).

Strict GCC C11 O2 UBSan PASS10 abstract source cases, direct unchanged R186 C link; genuine prior-scope missing gates, missing settings, color failure, distinct ID/visit failures, raw typed value stores. No native, live actors, rendering or held.

Reproduce at workspace root:
    P=marvel-drafts/character/recovery-shared-character-constructor-defaults
    M=marvel-drafts/max; C=marvel-drafts/character; R=/tmp/r168-replay/experiments/marvel/source-drafts/max/recovery-r167-shared-character-start-attack
    gcc -O2 -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I"$R" $(for d in 169 170 172 175 176 177 178 181 183 184 185 186; do printf '%s ' "-I$(find "$M" -maxdepth 1 -type d -name "recovery-r$d-*")"; done) -I"$C/recovery-shared-character-component-lifecycle" "$P/"*.c "$M/recovery-r186-shared-animation-constructors/marvel_original_animation_constructors.c" -o /tmp/root-char-ctor-defaults && /tmp/root-char-ctor-defaults
