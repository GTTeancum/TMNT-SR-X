# R213 — original Character.Reset retained BodyComponent source callback ordering

Read-only original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #5379 exact bounded [02b2,0319) following actual initialized same-source R212 null-grab/retained-field completion. No completed Reset, actual displacement, collision, force, physics, movement, actor/combat/asset/native/root/held.

- First actual Actor2d.BodyComponent getter #9041. Genuine null takes original branch directly to 0319, no further getter or setter. Otherwise original three separate fresh actual BodyComponent getter / actual RigidBody.Displacement #13588 getter pairs with same retained body and displacement identity. First uses genuine Vector3.Zero typed source value then original exact set_Speed #17539. Second uses actual virtual Character.GravityAcceleration result then Vector3(0,0,value) typed source ctor→actual set_Acceleration #17537. Third uses actual virtual GravityMaxSpeed, same typed Vector3 ctor and exact set_MaxSpeed #17541. All original source getters repeated, no cached displacement substituted, no additional field, collision/physics/motion logic.
- Existing canonical R173 and R167/R168 retained BodyComponent/Displacement and exact source setter callbacks reused directly as contracts. Does not invoke the attack logic or R173 source formula. Actual #17539/#17541 direct field methods and #17537 mandatory original ordered nonnegative component assertion diagnostic then backing-field store must be genuinely supplied by provider; no new direct write that bypasses diagnostic. Actual vector/value and body owners remain external. No #13607 RigidBody.Enabled call in this source range, no reason to invoke one.
- Actual Character #5230/#5231 and Player true override #9564/#9565 gravity getters distinct original source implementations. Player gravity depends on current retained source CharacterInfo and exact FSM states; no held CharacterInfo reader, source default or invented factor. Complete actual virtual getter callback mandatory; no GameSettings shortcut from attack logic, no guessed class or clamping source value. Jump helper confirmed prior code already relies on these external actual getter contracts; no duplicate implementation.
- Strict source order only; C false genuine callback unavailable/failure, possible earlier source field effects, not permission to retry/rollback. No active native root binding. Next source offset0319 actual ContextManager/editor and flash/equipment reset branch, separate. Original binaries not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **25/25 O0 and O2**: four distinct original body getters, three exact fresh displacement getter pairs and vector/value/virtual source setter order, every reached callback failure, null body no-op, wrong body/displacement/visit and missing predecessor. Raw NaN/negative scalar arguments observed in fixture to prove no wrapper normalization; fixture does not model original assertion success, actual field writes, physical body or movement. No actual source actor or gameplay.

Reproduce with existing exact R168 source header correction (SHA256 695b7afe170edcf98b479667760e34fafac293c4775cb61bf3025cb0fb6f037c):

    R=/tmp/r168-replay/experiments/marvel/source-drafts/max/recovery-r167-shared-character-start-attack
    Q=../recovery-r176-shared-animator-query
    P=../recovery-r177-shared-animator-play-request
    V=../recovery-r173-shared-character-attack-vertical-movement
    U=../recovery-r170-shared-character-update-attack
    T=../recovery-r169-shared-character-stop-attack
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" -I "$P" -I "$R" -I "$V" -I "$U" -I "$T" \
        marvel_original_character_reset_body_fields.c test_character_reset_body_fields.c -o /tmp/char-reset-body-test && /tmp/char-reset-body-test
    done
