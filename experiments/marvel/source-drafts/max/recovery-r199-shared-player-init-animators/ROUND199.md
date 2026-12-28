# R199 — shared original Player.Init actual retained Animator continuation

Read-only original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. #9592 Player.Init 718B, exact bounded original [0x0088,0x0119), following R198 [0,0x88). Requires genuine completed R198 lease for this actual same actor/visit, no re-run of parent or AddStates. C/H composes existing exact R184 #16842 SetAnimationSetPath (actual typed loader external), R183 #16898 Init (actual shared metadata logic), R179 #16857 CurrentAnimationName (actual name/setter chain). No actual asset load, playback, audio, renderer, state/actor activation, native/root/held. Partial source, not complete Player.Init.

- At 0089 actual retained _specialHUDAnimator; actual GameSettings.Singleton and source SpecialHUDAnimationSet then SetAnimationSetPath at 0098. Fresh same field then Init at 00a3. Source permits nullable path from settings; no invented fallback.
- At 00a9 actual retained _playerSpawnIDAnim; source literal Animations\\HUD\\Players\\Players then SetAnimationSetPath at 00b3; fresh same field then Init 00be.
- At 00c4 actual retained _swapOutFX; source literal Animations\\FX\\Swap\\Swap then SetAnimationSetPath at 00ce; fresh same field then Init 00d9; fresh same field, literal SparkSwap then CurrentAnimationName setter at 00e9.
- At 00ef actual retained _swapInFX; same original Swap literal path then SetAnimationSetPath at 00f9, fresh same field Init 0104, fresh same field, literal SparkAssist then CurrentAnimationName setter at 0114. No Play call. Actual distinct original four Animator references (constructor #9581 four separate newobj) and fresh same field reads each occurrence. Explicit exact operation offset/method/receiver source visit; original literal tokens, not authored instance names. Genuine callback failure stops before next occurrence. Source owner must provide actual loader and source metadata, no data invented, no fake source completion. Prefix callback qualifies exact earlier occurrence, not arbitrary source result.
- Next source offset0119 starts original Color[] flash definition and later per-instance flash/CombatRing/editor-mode trail/HUD/attack registration. Not implemented here, no overall init completion. The isolated test uses a genuine nullable typed loader return contract (abstract opaque refs, no actual loaded metadata), exercises actual R184 SetAnimationData and R183 unloaded warning branches and R179 missing-name warning then original negative-ID setter, not successful loaded animation. Existing loaded metadata and positive frame query fixtures are separate.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **199/199 in both O0/O2**, direct unchanged R184/R183/R181/R179/R178/R177/R176 source bodies linked. Uses R197 enum to preserve field identity, no duplicate class owner. Exact source chronology, ten child visits, four distinct refs, two exact names, every reached callback failure, missing prior prefix, wrong child visit, false field alias stops before further effect. No live original objects or animation. Original executable not executed.

Reproduce from package folder:
    set -e
    R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    T=../recovery-r179-shared-animator-timeline
    U=../recovery-r197-shared-player-retire-reload-hook
    for O in 0 2; do
    cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$T" -I "$U" \
    marvel_original_player_init_animators.c test_player_init_animators.c "$R/marvel_original_animation_metadata_registration.c" "$M/marvel_original_animation_metadata_init.c" "$L/marvel_original_animator_data_lifecycle.c" "$P/marvel_original_animator_play_request.c" "$Q/marvel_original_animator_query.c" "$S/marvel_original_animator_setters.c" "$T/marvel_original_animator_timeline.c" -o /tmp/player-init-animators-test && /tmp/player-init-animators-test
    done
