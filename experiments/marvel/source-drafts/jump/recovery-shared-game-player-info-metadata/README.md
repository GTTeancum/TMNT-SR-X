# Original read-only GamePlayerInfo and Player metadata

Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Actual #560 CurrentHeroIndex Int32, #562 JustSwapped bool, #564 HeroLimit Int32 direct retained getter bodies. Player #9533 read-only nullable source comparison: actual shared #9471 PlayerInfo; if nonnull actual #560, always actual #9442 UInt8 PlayerIndex, original signed comparison plus HasValue. No roster, hero choice, actual actor or mutation. Exact shared prior Player source and distinct original child visits required.

C11 strict O2 UBSan PASS19 abstract metadata refs, null and signed edge behavior and each reached source callback failure. Actual existing Player lifecycle source linked, no Save content, input/native/held.

    P=marvel-drafts/jump/recovery-shared-game-player-info-metadata
    J=marvel-drafts/jump; M=marvel-drafts/max; C=marvel-drafts/character
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all $(for d in "$J"/recovery-* "$M"/recovery-* "$C"/recovery-*; do printf '%s ' "-I$d"; done) "$P/"*.c "$J/recovery-shared-player-lifecycle-properties/marvel_original_player_lifecycle_properties.c" -o /tmp/root-game-player-info && /tmp/root-game-player-info
