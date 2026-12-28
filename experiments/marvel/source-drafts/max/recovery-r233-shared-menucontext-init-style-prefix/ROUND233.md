# R233 — original shared MenuContext.Init style prefix

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #13924 MenuContext.Init 157B, bounded [0000,0016). Exact original source base/retained style request/order and direct canonical style composition, no actual menu/UI/resource/input/controller, renderer, audio, native/root/held or interrupted lane. No complete MenuContext.Init.

- Original 0001 nonvirtual #19966 Context.Init on same actual derived object. Original body 1B literal ret. New independently reusable exact base helper, actual source method and distinct same receiver base visit required. No arbitrary virtual base dispatch or assumed complete derived Init. Mission helper confirms prior Scene.Init source uses external base callback, no duplicate standalone original base helper.
- At 0007 original nonvirtual #13913 get_ButtonDisplay on same retained MenuContext and actual distinct method visit, direct existing R215 shared getter. At 000c original static #13868 MenuHelper.GetButtonDisplayStyle, still genuine complete external source callback (lazy default style if static ref null, actual final retained read). Original #13868 111B creates actual ButtonDisplayStyle, named FontID source literal PommeTilt, sets White/Black/Transparent/Black, Vector2(0,1), Case2, publishes static field and rereads it when null; existing nonnull skips initialization. No actual font/style asset, fake default, cached fallback or duplicate source body here. Exact original static source visit bound.
- At 0011 original virtual #14622 ButtonDisplay.SetupStyle with actual returned style on actual retained display. Direct unchanged canonical R218 composition, including R216 exact original field/getter/setter source and R217 canonical typed FontID get/set with original typed value propagation. No new source/target FontID or guessed style. Genuine returned display/style refs, actual distinct method visits and same source identity mandatory. Original evaluates the static style getter even if prior ButtonDisplay return null; preserve that source evaluation order, then fail closed on unavailable required real receiver/style identity (not claim exact CLR exception execution). No invocation beyond original style owner.
- Stop at 0016 before original ResetController source. C false unavailable/failed actual owner, possible preceding metadata source writes, no retry/rollback. Actual static MenuHelper source, typed callbacks and live occurrence/provider binding remain explicit unbound. DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **17/17 O0 and O2** linked actual unchanged R215/R216/R217/R218 C with exact canonical Wave indexed two-file zero-fuzz patch replay. Structural abstract fixture verifies direct original base and ButtonDisplay getter, static style call even nullable display, exact source visit identity and early callback failures, reaches actual R218 canonical SetupStyle first source ownership then stops (no invented complete style/source or resource). Standalone exact base literal ret independently qualified. Prior R218 separately verifies actual abstract nested style source callback order. No actual complete Init or successful full source runtime fixture.

Reproduce:
    set -e
    B=../../mission/round182-shared-original-collection-id
    P=../../wave/recovery-shared-string-indexed-constructors
    R=$(mktemp -d /tmp/menucontext-init-style-indexed.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    incs=("-I" "$R");for dir in ../recovery-* ../../mission/round*;do incs+=("-I" "$dir");done
    srcs=(../recovery-r215-*/marvel_original_menucontext_button_metadata.c ../recovery-r216-*/marvel_original_button_display_style.c ../recovery-r217-*/marvel_original_font_id_logical.c ../recovery-r218-*/marvel_original_button_style_font_composition.c)
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menucontext_init_style_prefix.c test_menucontext_init_style_prefix.c "${srcs[@]}" -o /tmp/r233-test && /tmp/r233-test
    done
