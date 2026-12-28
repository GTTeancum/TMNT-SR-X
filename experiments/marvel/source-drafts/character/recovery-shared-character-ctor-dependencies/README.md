# Original shared Character constructor retained dependencies

Original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58 and ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Exact dependency source for Character constructor #4989 IL03b9–0400; independent shared methods only.

- Character #5319 → actual DamageTaker #20132 → genuine virtual HealthStat #20168 or PlayerHealthStat #11226. Original base clamps supplied MinHP to zero, writes field, then reads HP/min/max and writes original clamped HP. Derived source owner distinct and required. Reuses actual R206 health/taker provider; same MaxHP owner unchanged.
- Exact DamageTaker #20140/#20142 Boolean field setters; no damage application or actual actor.
- Actor2d #9034 store collision box, actual ContextManager.Singleton guard and fresh lookup, optional editor virtual #9062 via existing R191 source then actual BodyComponent guard and fresh actual #13613 CollisionRect setter. No live body/physics/actor creation in fixture.
- StatusEffectList #3880 genuine new List<StatusEffect> → store → Object ctor → same retained owner setter #3879; requires external actual typed child provider, no synthetic allocation in production.
- Host GCC C11 O2 Werror UBSan PASS13 abstract source cases linked actual R191/R186. Tests exact source HP/flags, nullable ContextManager/body and fresh body, missing editor callback, status storage/owner and rejected reused visit. No whole Character ctor, no native/held.

Reproduce at workspace root:
    P=marvel-drafts/character/recovery-shared-character-ctor-dependencies
    M=marvel-drafts/max; C=marvel-drafts/character
    gcc -O2 -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all $(for d in 176 177 178 181 183 184 185 186 188 189 190 191 206 175; do printf '%s ' "-I$(find "$M" -maxdepth 1 -type d -name "recovery-r$d-*")"; done) -I"$C/recovery-shared-damage-state" -I"$C/recovery-shared-character-component-lifecycle" -I"$C/recovery-shared-status-list" "$P/"*.c "$M/recovery-r191-shared-actor-fsm-constructor/marvel_original_actor_fsm_constructor.c" "$M/recovery-r186-shared-animation-constructors/marvel_original_animation_constructors.c" -o /tmp/root-char-ctor-deps && /tmp/root-char-ctor-deps

