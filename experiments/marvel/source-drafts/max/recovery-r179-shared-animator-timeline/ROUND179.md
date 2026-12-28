# R179 — shared original Animator2d logical timeline metadata

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Generic actual retained Animator source methods reusing R176–178, no actual playback/music/renderer/actor or Tick.

- #16869 CurrentAnimationDuration reads actual CurrentAnimationID then exact full #16958 duration.
- #16908 GetCurrentAnimTimeRatio reads actual current ID then full duration, actual CurrentFrame.Duration minus actual Delay (original Single), then for each earlier frame uses fresh CurrentFrameID loop bound and genuine AnimationData.Animations[CurrentAnimationID].Frames[i].Duration; adds in source order, divides by total. No clamp/zero default; original IEEE Single zero division produces infinity/NaN as appropriate. Null current frame is original failed access, not zero ratio.
- #16909 GetFrameIDAtTime: nonnegative explicit animation ID uses actual indexed AnimationData.Animations; negative ID uses actual #16855 CurrentAnimation. Actual retained local Animation and Frames.Count each loop, actual frame Duration subtraction then strict negative selects that frame (exact equality continues, NaN unordered continues). Reached tail independently reads Frames.Count again minus1, so empty count yields -1. Invalid actual indexed access is callback failure, not fallback.
- #16960 GetExactTimeInAnimation writes byref time from TimeToCurrentFrame then frame ID then delay, original separate outgoing writes. #16961 SetExactTimeInAnimation first sets supplied TimeToCurrentFrame, then actual full #16871 CurrentFrameID setter (which resets/recomputes time, do not preserve the supplied time as a correction), then supplied Delay, actual #16855 CurrentAnimation.Frames.Count, original input frame>=count sets Finished=true. It does not clear Finished on valid input. Original input frame, not clamped stored frame, controls completion.
- #16857 CurrentAnimationName setter invokes exact #16931 GetAnimationByName with original interned empty hint, then full #16854 CurrentAnimationID setter even for genuine -1 miss. No guessed name/animation or extra setter fallback.

Directly links unchanged R176 query C, R177 play request/name C and R178 source setter C. Actual original typed fields/metadata/callback proof required; no active binding. Transport false means original callback unavailable/failed, possibly after earlier byref/state writes, never valid zero/default or permission to retry. Shared original source methods are useful beyond combat; no authored ID or stage branch.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **97/97 O0 and O2**. Host fixture exact duration and ratio callback order and float sum, IEEE divide-by-zero, every reached ratio callback failure, frame-at-time exact boundary/negative/out-of-range/NaN/empty behavior, ordered byref time, SetExactTime true original input-vs-clamp completion and recomputation, CurrentAnimationName genuine miss through R177 and R178. Opaque local refs/scalars only. No actual actor, Animator, frames, gameplay, playback, output, native compile, guest, held or root work; original assembly never executed.

Reproduce:

    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$P" -I "$Q" -I "$S" \
        marvel_original_animator_timeline.c test_animator_timeline.c "$S/marvel_original_animator_setters.c" \
        "$P/marvel_original_animator_play_request.c" "$Q/marvel_original_animator_query.c" -lm \
        -o /tmp/animator-timeline-test && /tmp/animator-timeline-test
    done
