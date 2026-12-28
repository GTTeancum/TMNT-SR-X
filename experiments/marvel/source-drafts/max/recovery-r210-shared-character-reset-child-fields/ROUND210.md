# R210 — original Character.Reset retained Freezable/Pushback/Shakable child fields

Read-only Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #5379 Character.Reset bounded [014d,016e): actual complete preceding same initialized source damage continuation R209 must qualify. Calls actual _freezable.Reset → _pushback.Reset → _shakable.Reset in order. Each actual retained child same source ref, separate genuine occurrence, distinct from actor and other child. R167/R168 common actual retained pushback getter reused, no second movement owner.

- Engine #20158 Freezable.Reset complete outer source body: direct actual #20161 StopFreeze first (external complete source owner; includes original diagnostic, owner pause, optional actual displacement Enabled and WantsReplication source effects, NOT a fake no-op); then _ignoreTimer=0.f and _justStartedFreeze=false. Missing real StopFreeze stops. No physical displacement, scene or actor activation.
- Engine #20220 Pushback.Reset exact source logical retained fields: Vector3.Zero to _dir, _initialSpeed, initobj actual typed Impulse (not a guessed force), _instigator=null, Vector3.Zero _lastPosition, _isMirrored=false, _checkForMirror=false, _waitFrameForMirror=false (actual Boolean metadata), _decelOverrideTimer=0.f. No physical position/velocity application, solve, impulse dispatch or target. Distinct real field/provider identity required.
- Engine #20229 ShakableSimple.Reset calls actual #20232 StopShake (complete shared source here: _timer=0.f, actual _owner, Vector3.Zero actual owner.AnimationOffset setter) then _dir=0.f. Source owner null fails before required instance call. No actual renderer or animation playback.
- Stops before IL016e original CurrentAttackPhase setter and rest of #5379. No complete source Reset, root/native/held, damage, actor/physics/gameplay execution. Original binaries not executed. C false genuine missing/failing callback or scope mismatch, no retry/rollback.
- Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **36/36 O0 and O2**. Exact source chronology and all reached callback failures, missing previous exact continuation, wrong/reused child visit, alias, missing source Shake owner, missing complete StopFreeze. Opaque local refs/scalar traces only. Existing R167 with verified R168 header correction is required shared contract; no duplicate attack or physics source.

Reproduce with existing exact R168 no-fuzz replay (canonical corrected header SHA256 695b7afe170edcf98b479667760e34fafac293c4775cb61bf3025cb0fb6f037c, Git f580a434a12894d50338843260e06f5f9ade70ed):

    R=/tmp/r168-replay/experiments/marvel/source-drafts/max/recovery-r167-shared-character-start-attack
    Q=../recovery-r176-shared-animator-query
    P=../recovery-r177-shared-animator-play-request
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" -I "$P" -I "$R" \
        marvel_original_character_reset_child_fields.c test_character_reset_child_fields.c -o /tmp/char-reset-child-test && /tmp/char-reset-child-test
    done
