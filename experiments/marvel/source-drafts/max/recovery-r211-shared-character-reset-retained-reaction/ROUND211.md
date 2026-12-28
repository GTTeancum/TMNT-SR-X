# R211 — original Character.Reset retained reaction and shared armor/LastAttacker setters

Read-only original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #5379 exact bounded [016e,0220), after actual preceding same initialized source R210 child resets. No complete Character.Reset, no actor/damage/attack/force/network/physics/asset/native/root/held.

- Source CurrentAttackPhase=0 (#5297), then direct null pending/current/instantaneous HitReceivedResult refs, HasStartedHitReaction=false (#5334), _isKnockdownHitPaused=false, two exact initobj Nullable<Impulse> custom knockdown fields (actual absent, not concrete zero force), _knockdownPostRecoveryIgnoreTimer=0.f, _hasBounced=false, CanDoDamage=true (#5198 logical flag), HasArmor=false (#5004). No damage actually dealt, no force or impulse applied.
- Source #5014 set_ReinforcedArmorMaxHP(0) then actual virtual ReinforcedArmorHP setter(0). Reusable shared #5011 exact base Clamp(supplied,0,actual MaxHP #5013) using original #12377 behavior (negative MaxHP collapses upper to zero). Only other actual original override #7604 Boss: original supplied-vs-actual virtual getter comparison (not clamped value) sets retained SendUpdateBossHPMessage=true via #7590 if different, then actual nonvirtual base #5011. Same value does not clear already true flag. No actual replication/send, no damage or boss selection. Unknown resolved source class method fails. Actual Boss override retained, no base flatten.
- Original set_ReinforcedArmorRepairDamageThreshold=0 (#5018) before counter=0 (#5016); repair time limit=0.f (#5022) before timer=0.f (#5020). Reuses shared R167/R168 actual _isAttackArmorActive=true, then IsTurningAround=false (#5203), AttackAlternateCounter=0 (#5246), LastAttacker=null (#5272).
- Actual shared #5272 source setter stores incoming _lastAttacker first, actual virtual Replication getter (R167/R168 common actual retained callback), actual Engine #9376 CanReplicate = virtual Role==1, then source ReplicateLastAttacker backing flag. Role evaluated even if actual returned replication reference null; original instance field store cannot proceed on null. No packet/network transmission, no invented role or replication object.
- Actual next source offset0220 is thrown nullable impulse initialization and grab/other retained resets. Not implemented here. Original binaries not executed. All callbacks on same actual source observer/receiver/visit, prior complete child reset occurrence required, no synthetic early source completion.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **43/43 O0 and O2**. Exact source order and each reached base path failure, Boss override distinct pre-clamp comparison and logical flag, source clamp negative bound, unknown setter class, actual role predicate/null replication field failure, missing preceding real source. Abstract opaque refs/scalars only, no actual actor, armor effect/gameplay/network/physics or native. Reuses verified R167/R168 corrected header and actual shared phase, alternate-counter, replication and attack armor field callbacks without duplicated attack source.

Reproduce with existing exact R168 corrected header SHA256 695b7afe170edcf98b479667760e34fafac293c4775cb61bf3025cb0fb6f037c (Git f580a434a12894d50338843260e06f5f9ade70ed):

    R=/tmp/r168-replay/experiments/marvel/source-drafts/max/recovery-r167-shared-character-start-attack
    Q=../recovery-r176-shared-animator-query
    P=../recovery-r177-shared-animator-play-request
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" -I "$P" -I "$R" \
        marvel_original_character_reset_retained_reaction.c test_character_reset_retained_reaction.c -o /tmp/char-reset-reaction-test && /tmp/char-reset-reaction-test
    done
