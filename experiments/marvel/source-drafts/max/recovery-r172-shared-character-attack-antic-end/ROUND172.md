# R172 — shared original Character.OnAttackAnticEnd

Independent source-only implementation of original Game.exe Character method #5462 (139-byte body), exact authorized SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; corroborating original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Metadata method-name inspection finds only Character.OnAttackAnticEnd, no separate named derived body. Genuine actual source body ownership is nevertheless required. This is a generic Character lifecycle, not authored Player/room/attack code.

Original method first sets CurrentAttackPhase=2, then fresh CurrentAttack. Genuine null returns. Otherwise actual virtual IsOnGround, and only false evaluates fresh CurrentAttack.BypassGroundCheckForDisplacement. If permitted, fresh row.HorizontalDisplacement value, Impulse.IsEmpty. Engine #18373 is exactly Speed==0 AND Deceleration==0 (float equality, including signed zero, NaN not empty); #18371 confirms two Single fields. Nonempty then actual virtual IsStationary; only true evaluates fresh row.DisplacementWhenStationary. If permitted, again fresh row.HorizontalDisplacement (not cached first value), actual GameObject2d.HorizontalValue (engine #9437 calls actual virtual HorizontalFlipped and returns -1 or 1), then source Vector3.UnitX scalar multiplied by converted Single sign. Actual virtual InitializePushback(Impulse,Vector3) and ApplyPushback(null), followed by fresh row.AttackerVerticalMovementEnabledDelivery independent of all preceding displacement decisions. True invokes existing ApplyAttackVerticalMovement callback, false returns. Original Character #5347/#5348 delegate to actual retained _pushback; EnemyRusher #7968/#7969/#7970 also has concrete methods and is not flattened into generic physics. No implementation of those physical providers or invented pushback target.

Reuses R170 actual current attack, R167/R168 actual typed row, phase setter, and vertical movement contract. Branch-local reads retained, typed current row proof required each reached dereference; repeated actual row values are not replaced by stale cached ones. Original source owner must supply actual retained receiver and actual visit; C false means callback unavailable/failed, not no-op, rollback, or permission to retry partially completed effects. Shared source #18373 Impulse predicate exposed separately. R170 actual OnAttackAnticEnd callback may delegate to this owner if actual resolved source and receiver qualify; no root or active integration made.

Strict C11 -Wall -Wextra -Werror -pedantic UBSan host fixture **38/38 at O0 and O2**. Exact full callback chronology, ground bypass/empty/stationary skip, independent vertical tail, repeated new value/row, sign and signed-zero components, fail at every reached callback of full path, NaN and signed zero Impulse predicate. Fixture opaque local source reference tokens, no actual actor, attack, body, movement, physics, player, input, guest or native state. Original managed binaries not executed. R168 correction remains required for common header.

Reproduce from this folder:

    C=/path/to/R168-corrected-R167
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$C" -I ../recovery-r169-shared-character-stop-attack \
        -I ../recovery-r170-shared-character-update-attack \
        marvel_original_character_attack_antic_end.c test_character_attack_antic_end.c \
        -o /tmp/attack-antic-end-test && /tmp/attack-antic-end-test
    done

No native compilation, build, gameplay activation, guest, held verification, authored asset or product root modification.
