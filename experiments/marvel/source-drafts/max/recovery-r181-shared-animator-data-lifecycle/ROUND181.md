# R181 — shared original Animator2d SetAnimationData / Reset source lifecycle

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #16901 SetAnimationData, #16900 Reset, #16903 ClearAnimMessageHandler, #16930 HasAnimationByName. Generic actual Animator source lifecycle, direct R178 original animation ID setter and R176 query reuse. No actual playback, renderer, audio, event dispatch, asset conversion or authored instance.

- #16901 sets supplied nullable AnimationData (#16816 actual backing field), direct _currentFrame=0 then TimeToCurrentFrame=0. Actual AnimationData test; present repeats getter for actual Animations.Count. Positive count reads actual _currentAnimationID then independently repeats data/list/count, source #12377 signed Clamp to 0..count-1 (inverted interval collapses to 0). No data or no animations gives local target0. Force=true skips old ID comparison; otherwise fresh actual _currentAnimationID>target qualifies reset, not inequality. Qualifying branch direct actual ID=-1, invokes full original #16854 setter(target), reads original AnimationTextureIDMin to actual CurrentAnimationTextureID setter, then original ShaderPaletteIndexMin to actual CurrentShaderPaletteIndex setter. Unqualified branch does not repair negative ID or invoke setters. Finally Delay=0, Finished=false even if original animation setter previously established frame duration, reads actual captured nullable AnimationDataChanged event delegate once and invokes only nonnull with same Animator sender and null args through genuine external event provider.
- #16900 Reset: actual EnableAnimationMessages getter, writes false, actual ID clamp signed 0..INT_MAX; direct ID=-1 then full #16854 setter(clamped), restore previous enable value. No synthetic rollback on failure. Original Color.White to AnimColor source property; texture/palette min getter/setters as above; BlinkType enum0, BlinkTexture0, original Color.White to BlinkColor, BlinkTime=.1f, Scale=1, HorizontalFlipped=false, VerticalFlipped=false, Rotation=0, PlaySpeed=1, direct _loopedOnce=false, _loopingSound=null. Color.White source production + typed setter retained in qualified actual callback (no color format or renderer); looping sound only metadata null write, no playback/sound action.
- #16903 clears actual string-message event handler field then custom-message event handler field, both null; no invocation. #16930 uses exact R176 TryGetAnimationByName and discards index, returns genuine bool. Original source metadata confirms actual Texture/Palette IDs are Int32, SetAnimationData nullable typed ref and bool argument.

Standalone source C/H uses actual same Animator/source visit and source-body proof, external actual data/property/event owners and no guessed metadata. C false means provider fail, possibly partial effects; no fabricated no-op/rollback/retry or active binding. Can serve actual source lifecycle callers only when their genuine provider qualifies.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **100/100 O0 and O2** linking unchanged R178 setter C and R176 query C; R177 shared header. Host fixture exact SetAnimationData normal/nullable/negative/clamped/forced branch, original Delay overwrite and captured nullable delegate, every reached forced-path callback failure, Reset full logical chronology, data-null Reset, clear handlers and genuine found/miss. Opaque refs and scalar trace only; no actual Animator, event dispatch, texture/palette load, render, audio/playback, guest, native compile, root or held work. Original assembly not executed.

Reproduce:

    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$P" -I "$Q" -I "$S" \
        marvel_original_animator_data_lifecycle.c test_animator_data_lifecycle.c "$S/marvel_original_animator_setters.c" \
        "$Q/marvel_original_animator_query.c" -o /tmp/animator-data-lifecycle-test && /tmp/animator-data-lifecycle-test
    done
