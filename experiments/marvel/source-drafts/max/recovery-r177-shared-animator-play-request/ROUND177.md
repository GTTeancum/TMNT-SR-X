# R177 — shared original Animator and animated-object play request source bodies

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Generic shared source order; no actual playback, tick, render, actor state, authored clip or asset format work.

- #16931 Animator2d.GetAnimationByName calls exact R176 #16932 TryGetAnimationByName. Genuine miss formats original diagnostic with requested name and hint, reads actual ContextManager.Singleton.EditorMode (result discarded), invokes actual Warn, returns source index -1. Does not suppress warning because EditorMode true. Actual format/manager/log providers external; never assert arbitrary diagnostic.
- #16910 Play(name,preserveProgress,Single speed,hint): reads actual CurrentFrameID, Delay, CurrentAnimationID in order; invokes #16931. >=0 actual CurrentAnimationID setter; missing does not select a substitute animation. Fresh CurrentAnimationID read and compare old. preserveProgress true restores original frame via actual CurrentFrameID setter then original delay. Otherwise unchanged current ID (including genuine missing-name case) invokes original #16911 Replay(false). Changed ID skips replay. Both then actual PlaySpeed setter, no normalization.
- #16911 Replay(resetReverse): first actual CurrentFrame, null returns. If resetReverse true writes actual _playReversed=false, then independent field read. If reversed actual CurrentAnimationFrameCount minus1, else zero; direct _currentFrame field store, HasJustChangedFrame=true, TimeToCurrentFrame=0, Visible=true, Paused=false, Finished=false, fresh actual CurrentFrame.Duration and Delay setter. Preserve source direct field write vs CurrentFrameID setter. No elapsed time advance.
- #17793 AnimatedGameObject.PlayAnimation: actual ReenableAnimationMessagesOnPlayAnimation; only true evaluates actual #17751 Animator.EnableAnimationMessages via getter. False-enabled path calls #17752 setter via independently read Animator. Then fresh Animator, actual virtual Name (hint), genuine Animator Play source occurrence. #17872 BasicAnimatedGameObject.PlayAnimation reads actual Animator and original interned empty hint, no message toggle/name. Separate actual object/source visit from Animator source visit, no derived override flattening or guessed target. Actual original Character #5451 delegates PlayAnimation(name,false,1), but its derived Enemy/EnemyBrawler/PossessedSilverSurfer bodies remain separate and are not changed.

Standalone source C/H, directly links R176 actual name resolution and uses its CurrentAnimationID/Frame.Duration providers. Source actual setter callbacks for CurrentAnimationID/CurrentFrameID remain external exact owner, as do actual source field setters, warning, animation-message hooks. C false means unavailable/failed actual callback/partial effects, not a valid miss or permission to retry. No integration, playback, guest, native compile, root or held scope.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **38/38 O0 and O2** linking actual R176 C. Fixture exact callback order and source changed/unchanged/current preservation/reverse replay/empty frame/missing name, actual editor getter despite true, actor wrapper message toggle and separate Animator visit, wrong visit rejected, every reached callback failure in full reverse replay path. Opaque local references and source trace only, no actual Animator, object, animation, user input, frame, log or playback. Original assembly never executed.

Reproduce:

    Q=../recovery-r176-shared-animator-query
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" \
        marvel_original_animator_play_request.c test_animator_play_request.c \
        "$Q/marvel_original_animator_query.c" -o /tmp/animator-play-test && /tmp/animator-play-test
    done
