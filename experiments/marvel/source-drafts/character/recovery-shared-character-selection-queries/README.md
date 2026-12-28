# Original read-only CharacterSelectionPanel and container queries

Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Actual original #1676–83 panel FSM predicates, #1690 retained nullable PlayerInfo getter, #1734 actual nonnull predicate, container #2106/#2114/#2115/#2116 original read-only traversal. Direct actual R192 #9754 shared FSM source, actual nullable PlayerInfo check, literal false #1680 palette predicate, actual fresh panel array and count reads for EveryoneReady vs one captured array for AnySelecting. No transitions, selection, controller input, actual roster, Save, CharacterManager or held CharacterInfo. No actual startup game state claimed.

Host strict C11 O2 UBSan PASS18 abstract logical callback/retained source cases, direct existing R192 C link; no live selection or actor. Missing/wrong panel/actual index failure does not publish false readiness. No actual device, input, native, or held.

    P=marvel-drafts/character/recovery-shared-character-selection-queries
    M=marvel-drafts/max; C=marvel-drafts/character; F=$(find "$M" -name marvel_original_fsm_state_requests.c)
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -ffunction-sections -fdata-sections $(for d in "$M"/recovery-* "$C"/recovery-*; do printf '%s ' "-I$d"; done) "$P/"*.c "$F" -Wl,--gc-sections -o /tmp/root-selection-queries && /tmp/root-selection-queries
