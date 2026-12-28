# Original shared menu object property and retained position getters

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805 and Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Actual #14050/57 literal bool, #14051/53/55 retained bool, #14059/61/75 nullable source reference. #9384/#9389 original retained position values, #14063 virtual get_Position dispatch, #14065/#14067 direct source base getter, #1694 original nullable panel or actual source Vector3.Zero then exact virtual getter if nonnull. No position mutation, rendering, live actor/input, hierarchy activation or selection; only actual source typed owners and direct/virtual method resolution.

Strict C11 O2 UBSan PASS16 abstract source getter cases and source failure gates, exact geometry types, no actual native/held.

    P=marvel-drafts/character/recovery-shared-menu-object-properties
    C=marvel-drafts/character; M=marvel-drafts/max; S=marvel-drafts/mission
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all $(for d in "$C"/recovery-* "$M"/recovery-* "$S"/round*; do printf '%s ' "-I$d"; done) "$P/"*.c -o /tmp/root-menu-object-props && /tmp/root-menu-object-props
