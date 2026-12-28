# Original shared Player retained lifecycle metadata

Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Exact #9439/40 IsLeavingGame, #9450/51 FinishCelebration (setter writes original argument then fresh backing field and clears ShouldCelebrate only if actual true), #9442/43 UInt8 PlayerIndex, #9514/15 CombatRing ref, #9470/71 direct PlayerInfo getters and #9478 CurrentSave original nullable PlayerInfo then genuine base getter and castclass, including null. Same existing field contracts, no actual actor, index assignment/selection, save content access, mutation, game object allocation or runtime activation.

Strict C11 O2 UBSan PASS26 abstract typed source metadata cases, exact original nullable and failure handling, castclass identity semantics. No native, held, or actual actor/save operations.

    P=marvel-drafts/jump/recovery-shared-player-lifecycle-properties
    J=marvel-drafts/jump; M=marvel-drafts/max; C=marvel-drafts/character
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all $(for d in "$J"/recovery-* "$M"/recovery-* "$C"/recovery-*; do printf '%s ' "-I$d"; done) "$P/"*.c -o /tmp/root-player-lifecycle-props && /tmp/root-player-lifecycle-props
