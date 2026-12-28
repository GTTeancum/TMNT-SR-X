# R234 — original shared MenuHelper lazy default ButtonDisplay style

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. General original static #13868 MenuHelper.GetButtonDisplayStyle 111B. Exact source logical default-style initialization and retained static field reread, no actual menu/UI, font resource, render, input, audio, assets, root/native/held or interrupted lane.

- Original 0000 static _buttonDisplayDefaultStyle read, nonnull branches directly to 0069 fresh retained static field read and ret (not cached local; fresh reread may differ/null). Actual null branch original 0007 ButtonDisplayStyle default newobj #14648, genuine same source reserve/ownership, direct existing R218 constructor composition (R216 logical ctor, canonical R217 default FontID #16192). Only default FontID reservation capture/qualification forwarded through bridge, no duplicate constructor or extra source getter; actual exact previously reserved child used to reject a substituted/aliased later newobj.
- At 000d actual managed source string literal PommeTilt (token0x7000a500), 0012 separate named FontID #16193 newobj, direct canonical R217 named constructor (original default #9166 then exact named set_ID), distinct actual typed FontID allocation/occurrence from prior default child. Actual name token unchanged, no guessed font/path/load or resource lookup. At 0017 actual #14635 set_Font uses actual newly constructed child reference, not modifying prior default object. Direct R216 typed setter, actual distinct same source visit, no actual font asset.
- Then independent actual Color.White at 001d -> #14637 TextColor; actual Color.Black at 0028 -> #14639 OutlineColor; actual Color.Transparent at 0033 -> #14641 GradientColor; actual Color.Black at 003e -> #14643 DropShadowColor. All four actual independent typed value getters, original exact distinct real setter visits, direct existing R216 shared metadata setters. 0049/004e original Vector2(0,1) typed construction 0053 -> #14645 DropShadowOffset. 005e original literal Case2 -> #14647 Case. All source values forwarded exactly, no inferred packed values or extra layout behavior.
- Original 0064 publication of actual retained static style after complete source newobj/setter chain. Always original 0069 fresh static field reread and ret, preserving genuine nullable returned ref. Genuine static owner, typed instance/object/FontID/source refs, source setter visits and managed values mandatory. C false unavailable/failed original callback/qualification, possible earlier partial source child writes, no retry/rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **106/106 O0 and O2** directly links unchanged R216/R217/R218 source C; exact canonical Wave indexed two-file zero-fuzz patch replay. Abstract logical fixture verifies exact static/constructor/named FontID and source setter orders, distinct default vs named typed FontID and value writes, every reached outer/style/ID callback failure, nonnull cache skip and mandatory fresh read incl changed/null, wrong default visit, duplicate named reference/setter visit and denied constructor ownership. Opaque source refs/scalars only, no actual font/style allocation, UI, rendering, resource or native. Runtime source providers remain unbound.

Reproduce:
    set -e
    B=../../mission/round182-shared-original-collection-id
    P=../../wave/recovery-shared-string-indexed-constructors
    R=$(mktemp -d /tmp/menuhelper-style-indexed.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    incs=("-I" "$R");for dir in ../recovery-* ../../mission/round*;do incs+=("-I" "$dir");done
    srcs=(../recovery-r216-*/marvel_original_button_display_style.c ../recovery-r217-*/marvel_original_font_id_logical.c ../recovery-r218-*/marvel_original_button_style_font_composition.c)
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menuhelper_default_style.c test_menuhelper_default_style.c "${srcs[@]}" -o /tmp/r234-test && /tmp/r234-test
    done
