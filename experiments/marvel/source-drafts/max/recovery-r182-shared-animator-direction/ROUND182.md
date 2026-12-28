# R182 — shared original Animator2d direction/visibility state utilities

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Five original logical state bodies #16917 PlayReversed, #16918 PlayForward, #16912 Stop, #16913 Resume, #16897 IsPlayingReversed. No actual playback, tick, audio, renderer, dispatch, actor or authored animation.

#16917/#16918 both 72-byte source methods differ only initial constant: direct actual _playReversed=true/false. Then actual AnimationData.Animations[CurrentAnimationID].Frames.Count; actual CurrentFrameID; original unchecked Int32 Count-oldFrame-1, then full original #16871 CurrentFrameID setter (R178; source clamp and time recomputation). Both mirror the frame even if direction already equals requested value: do not add optimization/skip. Fresh original #16873 CurrentFrame.Duration then actual Delay setter. Explicitly preserve unchecked Int32 wrap before original clamp (host safe widening and reduction; no new movement or time advance). Missing source data/current frame is failed original access, not a fallback; initial reverse flag may already have been changed.

#16912 original Stop writes actual Visible=false followed by Paused=true. #16913 Resume writes Visible=true followed by Paused=false. Do not clear Finished or change any other fields. #16897 is actual _playReversed field read only.

Direct reuse of original R176 query and R178 actual CurrentFrameID/CurrentFrame C bodies and R177 common field callback types. Actual Animator and source visit/body proof required. Actual typed list/field/property callbacks remain external; C false means unavailable/failed original provider, including partial real writes, not permission to reset/retry. No active root binding.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **81/81 O0 and O2** linking unchanged R178 and R176 C. Exact mirror callback order, both directions and unchanged-direction request, actual frame/time/delay, unusual INT32_MIN wrap into original clamp, null-data/empty-frame failure after direction write, unchanged Finished and unrelated fields, Stop/Resume order, actual flag getter, failure at every reached callback in full mirrored state request. Opaque local test refs and scalar trace only; no actual Animator, actor, audio, render, playback, dispatch, native compile, guest, root or held work; original assembly not executed.

Reproduce:

    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$P" -I "$Q" -I "$S" \
        marvel_original_animator_direction.c test_animator_direction.c "$S/marvel_original_animator_setters.c" \
        "$Q/marvel_original_animator_query.c" -o /tmp/animator-direction-test && /tmp/animator-direction-test
    done
