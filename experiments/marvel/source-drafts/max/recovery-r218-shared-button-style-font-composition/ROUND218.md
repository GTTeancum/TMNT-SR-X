# R218 — direct canonical FontID composition in ButtonDisplayStyle

Independent general frontend source. Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Exact original #14648 ButtonDisplayStyle ctor and #14622 SetupStyle via unchanged R216 source bodies, replacing only external logical FontID child providers with direct canonical R217 #16192/#9168/#9169 operations. No actual font lookup/resource, rendering, input, save, menu activation, root/native/held or interrupted source lane.

- Existing R216 common numeric object ref/source visit and R217 actual Mission canonical opaque representative ref+lifetime require explicit genuine cross-owner identity proof. Actual reserve/map callback returns same retained source FontID reference and actual method occurrence, with typed canonical owner. No numeric-to-pointer cast, guessed identity, duplicate indexed/source ctor, or synthetic ID. Actual #14648 FontID newobj direct #16192 whole default constructor via R217 and Wave canonical indexed source; publish exact same reserved ref only after child completed, then original remaining R216 fields unchanged.
- Original #14622 obtains actual source Style FontID and destination ButtonDisplay FontID by R216 exact outer body. Bridge actual fresh source FontID #9168 getter via R217 captures actual typed nullable String token. Genuine value→existing transport ref callback required only to carry R216 ref parameter, but final destination #9169 R217 setter receives exact captured typed source value unchanged, not rebuilt from numeric reference. Same source/destination FontID allowed iff both existing ref contracts agree on actual same object+lifetime; distinct refs cannot map to same representative, same refs cannot map to different representative. Source and destination occurrences still distinct. No FontID replacement or bypass of canonical index invalidation/property notifications/null repair. Remaining style field work forwarded verbatim to existing source callbacks with their original contexts.
- All actual providers external; optional composition source bodies directly call existing R216 and R217, no duplicate source order. No prior frozen file edits. If bridge fails before source operation or actual canonical operation fails, no fabricated success. No actual font index lookup/GetFontInfo, Renderer, assets or live source UI.
- Uses existing Wave canonical indexed patch exact two-file no-fuzz replay against frozen Mission R182 header/fixture; patched H SHA256 4a921d53b19bfa20bb719d5fa16448eff4e41ae2ba6f08044cc1fe246aff7fb2. Dependencies unchanged.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **47/47 O0 and O2**, directly linked unchanged R216/R217 C, canonical patched indexed source inline. Exact child/outer source sequence, all reached FontID bridge/canonical callback failures, nullable typed source ID repair, distinct and genuine same FontID, mismatched cross-owner identity/alias/visit, denied bridge. Reuses frozen R216 fixture callbacks (only unused renamed original test main has narrowly scoped GCC return-type suppression because main implicit return convention no longer applies). Abstract local opaque refs/scalars only, no actual FontID allocation, source menu, font assets, input/render/native. Original DLL not executed.

Reproduce:
    set -e
    B=../../mission/round182-shared-original-collection-id
    P=../../wave/recovery-shared-string-indexed-constructors
    S=../../mission/round160-shared-original-scene-get-player
    R=$(mktemp -d /tmp/style-font-indexed.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    C=../recovery-r216-shared-button-display-style
    F=../recovery-r217-shared-fontid-logical-owner
    K=../recovery-r200-shared-player-init-flash-definitions
    Q=../recovery-r176-shared-animator-query
    A=../recovery-r177-shared-animator-play-request
    for O in 0 2; do
    cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$R" -I "$S" -I "$C" -I "$F" -I "$K" -I "$Q" -I "$A" marvel_original_button_style_font_composition.c test_button_style_font_composition.c "$C/marvel_original_button_display_style.c" "$F/marvel_original_font_id_logical.c" -o /tmp/style-font-composition-test && /tmp/style-font-composition-test
    done
