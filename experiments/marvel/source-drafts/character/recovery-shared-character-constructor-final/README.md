# Original Character constructor final source sequence

Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58 and ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Exact #4989 IL03b9–0400. Mandatory genuine prebase completion, direct R191 #9027 base on same actual receiver with independent actual source completion, virtual #9034 collision box (0,0,1,1), original #5319 MinHP(0), R206 #5317 MaxHP(1), fresh retained DamageTaker fields #20140 and #20142 false, actual new StatusEffectList #3880 with same receiver owner; publish only completed child, actual ret0400 qualified externally. Source-only logical callback composition; not native/root binding, does not prove actual constructor returned.

Host strict C11 O2 UBSan PASS3: missing prebase receipt, mismatched base actor, and actual R191 source admission refusal. All canonical actual C dependencies linked. No positive simulated constructor completion or body/actor/resource creation.

Reproduce at workspace root:
    P=marvel-drafts/character/recovery-shared-character-constructor-final
    M=marvel-drafts/max; C=marvel-drafts/character; D=$C/recovery-shared-character-ctor-dependencies
    gcc -O2 -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all $(for d in 176 177 178 181 183 184 185 186 188 189 190 191 206 175; do printf '%s ' "-I$(find "$M" -maxdepth 1 -type d -name "recovery-r$d-*")"; done) -I"$D" -I"$C/recovery-shared-damage-state" -I"$C/recovery-shared-character-component-lifecycle" -I"$C/recovery-shared-status-list" "$P/"*.c "$D/marvel_original_character_ctor_dependencies.c" "$M/recovery-r206-shared-player-constructor-postbase/marvel_original_player_constructor_postbase.c" "$M/recovery-r191-shared-actor-fsm-constructor/marvel_original_actor_fsm_constructor.c" "$M/recovery-r186-shared-animation-constructors/marvel_original_animation_constructors.c" -o /tmp/root-char-ctor-final && /tmp/root-char-ctor-final
