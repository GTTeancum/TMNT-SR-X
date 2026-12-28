# R176 — shared original Animator2d queries and frame-duration overloads

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Generic actual original Animator2d receiver, not a Character/room/clip implementation. Independent source-only C/H, actual provider contract and host fixture.

- #16846 Finished is actual backing field getter; do not synthesize name- or time-based completion. #16858 AnimationCount tests actual AnimationData then repeats the getter and actual Animations.Count, else zero.
- #16855 CurrentAnimation tests actual AnimationData, null returns actual null. Otherwise fresh AnimationData.Animations, actual CurrentAnimationID, actual list indexed getter. #16856 CurrentAnimationName tests data itself; absent returns actual source interned empty string object (not null), otherwise calls #16855 and actual Animation.Name; name may be genuinely null. No invented name or list bounds fallback.
- #16932 TryGetAnimationByName tests actual AnimationData then repeats actual getter and AnimationIndexesByName dictionary lookup; genuine false resets output=-1; actual true returns dictionary integer. Separate from R175's AnimationID byref cached slot semantics.
- #16958 GetAnimationDuration(index) and #16959 GetAnimationDuration(index,prefix) both first test actual AnimationData, then index>=0, then actual #16858 Count; invalid returns source 0. Full overload starts Single sum0 and checks fresh actual AnimationData.Animations[index].Frames.Count for every loop condition; each reached iteration freshly reads actual AnimationData.Animations[index].Frames[i].Duration and adds to sum in unique source order. Prefix overload first reads actual frame Count, selects prefix if strictly below, otherwise repeats fresh Count (even equality), then evaluates fixed chosen count while preserving per-frame getter sequence. Negative prefix gives zero without frame reads. No timer normalization, frame duration clamp, guessed FPS, playback, or asset-format work.
- Actual source list/dictionary/AnimatorData/Frame getter identity, retained Animator and source occurrence required. Genuine output null/zero/false distinct from transport callback failure. Any provider failure stops (no fake missing item), no fallback or active integration.

R170 Finished/current-name providers and R174 GetAnimationDuration may delegate to this owner only when actual original Animator/source method is qualified. Generic shared body supports ordinary original Animator2d objects beyond combat. R175 dictionary distinction preserved.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **55/55 O0 and O2**. Host fixture exact getter/method order for null data, empty-string vs null name, Finished, found/missing name, invalid index, full/prefix sum, dynamic count proof of repeated list reads, negative/equal/greater prefix boundaries, unusual NaN duration, and failure at every reached full-loop callback. Fixture opaque refs and scalar source value traces only, no actual Animator, frame list, actor, animation, physics or guest. No original binary execution, root/native/held work.

Reproduce:

    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        marvel_original_animator_query.c test_animator_query.c -o /tmp/animator-query-test && /tmp/animator-query-test
    done
