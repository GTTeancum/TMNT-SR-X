# R209 — original Character.Reset attack-reference clear and shared DamageTaker.Reset

Read-only Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #5379 bounded [0119,014d) after exact actual initialized Character.Reset shadow source phase. Earlier uninitialized genuine return cannot qualify. No entire Reset claim, actor/HP/damage/gameplay/physics/asset/native/root/held.

- Original 0119..013c five exact nullable clears in order: CurrentAttack #5234, CurrentAttackDamageInfo #5236, CurrentBodyAttack #5266, CurrentBodyAttackDamageInfo #5270, CurrentGrabDetectionDamageInfo #5238, each direct original backing field setter. Reuse actual R167/R168 existing common attack setter contracts for first two and same actual source object/visit, not new actor/attack owner. No stop-attack callback or damage generation added.
- At 013d actual Character._damageTaker same retained source via existing Character DamageState field getter, then actual virtual ResetHPOnReset resolves actual original #5007 Character true or #9408 Player false; no inferred class or fallback. Getter occurs after actual field read (including actual null check only before required instance call). Original actual #20147 DamageTaker.Reset(bool) follows. 
- Engine #20147 exact shared source Reset: actual #20132 set_MinHP(0) through canonical Character MinHP source dependency, same actual R206 setter provider. If resetHP true only, actual #20133 get_MaxHP then actual #20130 set_HP(max) using fresh actual retained HealthStat getter each method and actual virtual source dispatch. Exact base HealthStat #20169 max field getter and #20166 set_HP min/max read and original #12377 Int32 Clamp; genuine distinct .PlayerHealthStat #11227 getter/#11224 setter require complete external source callbacks, no flattening or invented HP. Unknown source method unavailable. Then actual #20138 set_CanBeHurt=true, direct _isInvulnerable=false and _blinkAccumulatedTime=0.f. Other source fields unchanged (no timer/feedback writes added).
- Character earlier source MinHP #20132/#20168/#11226 is direct shared dependency from Character agent, not duplicated. R206 existing actual DamageTaker/HealthStat callbacks shared. Existing R167 attack contract requires verified R168 nullable header correction. Source-specific qualification throughout; source return statuses are not actual gameplay or permission to retry.
- Stops before IL014d actual Freezable.Reset (separate R210), no complete Character.Reset or Player.Reset. Original binaries unexecuted. No actual actor HP state, input, asset, networking, native or held work.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **46/46 O0 and O2**, directly links actual canonical newly materialized Character MinHP source C from recovery-shared-character-ctor-dependencies, with unused independent ctor methods GC-sections excluded; no duplicate source MinHP. Exact original field/child chronology, actual source ResetHP true and false class branches, concrete base stat and qualified external derived class logic, every reached callback failure, unknown resolver, null DamageTaker, missing predecessor, wrong same attack visit and mismatched common MinHP provider. Opaque local tokens/scalars only. The separate root Character ctor dependency package's broader verification is independent; only its actual linked MinHP operation tested here.

Reproduce with canonical corrected R168 include (SHA256 695b7afe170edcf98b479667760e34fafac293c4775cb61bf3025cb0fb6f037c) first, then actual existing headers from frozen packages:

    R=/tmp/r168-replay/experiments/marvel/source-drafts/max/recovery-r167-shared-character-start-attack
    C=../../character/recovery-shared-character-ctor-dependencies
    incs=("-I" "$R")
    for dir in ../recovery-* ../../character/recovery-*; do incs+=("-I" "$dir"); done
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -ffunction-sections -fdata-sections "${incs[@]}" \
        marvel_original_character_reset_damage_taker.c test_character_reset_damage_taker.c "$C/marvel_original_character_ctor_dependencies.c" \
        -Wl,--gc-sections -o /tmp/character-reset-damage-test && /tmp/character-reset-damage-test
    done
