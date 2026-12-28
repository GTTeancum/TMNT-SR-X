# R169 — shared original Character.StopAttack, homing clear and Player stop tail

Reusable original gameplay source C/H and abstract host fixture. Original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Source-only, no actual actor/input/attack effects/passive use/network/packet, native compile, root/guest or held startup work.

## Exact original source lifecycle

- Game.exe #5464 Character.StopAttack(isContinuingAttack): actual retained _keepAttackDataOnPacketRead guard true returns immediately (field read only, not packet handling). Otherwise if not continuing, actual Character.CurrentAttack=null; continuing keeps current row. Read actual Character.CurrentAttackDamageInfo once, if nonnull invoke actual virtual DamageInfo.Reset. Then actual CurrentAttackDamageInfo=null, CurrentAttackPhase=0, AttackLoopTimer=absent Nullable<Single>, original nonvirtual ClearAttackHoming, AttackShotIndex=0 and _isAttackArmorActive=true. Preserve the original true armor reset, not false; clear damage info even if source null; do not replace absent timer with present zero.
- #5465 ClearAttackHoming original two-channel loop i=0,1: actual _homingTimer[i]=Nullable<Single> default absent; _homingTarget[i]=null; _homingSpeedY[i]=0f; actual virtual Character.Replication getter then same actual ReplicateHomingData[i]=false. Read actual Replication separately for each channel. Two is actual source method literal, not authored roster/room count. Actual checked array/replication callback ownership required; no invented target/physics or packet transmission.
- #5463 Character.OnAttackRecoveryStart actual CurrentAttackPhase=3, reusable exact source recovery body.
- #9720 Player.StopAttack inherited override before Character base: set actual _currentTeamSwapSettings=null, then source UsePassiveOnFirstMeleeAttack, actual virtual IsPassiveAbilityReady, IsPassiveUnlocked and !IsInSpecialAttack, short-circuit exactly. Only qualified branch reads actual nullable CurrentAttack; nonnull retrieves actual ProjectileAttackSteps and Count. Count==0 invokes actual virtual ConsumePassiveAbility(false). Null row is source false, not empty projectile list. Then direct Character.StopAttack with original continuing flag (including when source Character keep guard is true). No passive mechanism or projectile behavior invented.
- Other actual original StopAttack overrides include SheHulk #4633, Enemy #7302 and PossessedSilverSurfer #5789; their distinct inherited tails must remain actual virtual-owner work. Shared Character/Player methods here are original base bodies, not blanket virtual override substitutes.

## Implementation boundary and required common correction

marvel_original_character_stop_attack.{c,h} implements exact shared source order. Generic Character call lease and real property/replication setter contracts are reused from R167 StartAttack, with R168 required nullable correction. ADT/typed source callbacks must qualify same actual Character/source visit and source method body; no level-specific actor ID, selected roster assumption, constructed attack or stock actor. Nullable timer absent remains distinct from present 0. Actual provider failure stops; no automatic fallback/retry or rollback of earlier real effects.

The header includes shared corrected marvel_original_character_start_attack.h (R168 patched header Git f580a434a12894d50338843260e06f5f9ade70ed SHA256 695b7afe170edcf98b479667760e34fafac293c4775cb61bf3025cb0fb6f037c), not the frozen pre-correction R167 header. Apply R168's exact opt-in patch to an authorized separate source checkout/copy, retaining original frozen backup. No provided actor/DamageInfo/Homing state/replication/passive ability callbacks are currently claimed active.

## Verification

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan PASS 53/53 at -O0 and -O2 against exact R168-corrected common source header. Fixture verifies source keep guard, continuing vs noncontinuing, nullable damage Reset, absent nullable timer, two independent actual replication reads/channel ordering, armor true/shot/phase, direct ClearAttackHoming and RecoveryStart, Player's exact passive short-circuit/null/list/count logic and base ordering, failure at every reached full method callback and missing reached/unreached callbacks. Opaque test refs and trace counters only; no real state, passive, damage/physics, replication or packet effects. No production root/SDK/native/guest work.

Reproduce against exact corrected R167 header:

    cc -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I /path/to/R168-corrected-R167 marvel_original_character_stop_attack.c test_character_stop_attack.c -o /tmp/stop-attack-test
    /tmp/stop-attack-test

Original full UpdateAttack and nonconstructor BaseStateAttack remain separate future source owner tasks; this is reusable original ending/cleanup and recovery-start methods, not a completed playable attack loop.
