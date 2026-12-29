# R242 — original shared MenuHelper default TextSelectionStyle logical source

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #13867 static GetDefaultTextSelectionStyle 230B. Genuine static source lazy metadata only: no actual menu/UI/input/graphics/font/resource/native/root/held or interrupted lane.

- Original static _textSelectionDefaultStyle read; nonnull branches directly to 00e0 mandatory fresh static read. Genuine null branch original #15111 TextSelectionStyle ctor at 000a, required complete original constructor callback (Character's independent shared exact owner pending materialization, no duplicated body), genuine retained style and original default FontID child receipt. Actual original managed literal Groundhog (token0x7000a4ec) then separate #16193 named FontID ctor and exact same original #15084 set_Font. Direct canonical unchanged R217 named constructor, default base #9166 then named virtual set_ID; no inferred font resource.
- Original six exact source color setters: independently source Color(Int32,Int32,Int32,Int32) RGBA (247,211,7,255) twice, then (147,147,147,255), then independent Color.Black getter three times; actual setter methods #15086/88/90/92/94/96. Next three independent source Vector2(0,1) constructors, offset setters #15104/106/108, then original literal Case2 #15110. Genuine same typed style receiver and distinct actual setter method visits; actual source method callbacks mandatory (Character shared owner not duplicated). No shadow color overwrite, actual renderer or inferred packed color.
- Original 00db actual static style publication only after all source child/setter callbacks, final 00e0 fresh static ref read (may differ/null), ret00e5. No local cache substitute. Actual external typed source providers remain unbound; C false source unavailable/failed, prior partial writes possible, no retry/rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **77/77 O0 and O2**, actual unchanged R217 FontID source with canonical Wave indexed patch exact two-file zero-fuzz replay. Abstract typed token fixture checks source cache/constructor/named ID/eleven distinct setter order and source callback failures, denied complete style receipt, duplicate/alias and nonnull cached fresh-null return. Fixture external TextSelectionStyle constructor/setters are abstract only, not actual prior lifecycle or completed live UI. Reuses canonical indexed fixture tokens for FontID logical source; no actual Groundhog resource, font or native.

Reproduce:
    B=../../mission/round182-shared-original-collection-id
    P=../../wave/recovery-shared-string-indexed-constructors
    R=$(mktemp -d /tmp/menuhelper-text-selection-indexed.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    incs=("-I" "$R");for dir in ../recovery-* ../../mission/round*;do incs+=("-I" "$dir");done
    P=../recovery-r217-shared-fontid-logical-owner
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menuhelper_default_text_selection_style.c test_menuhelper_default_text_selection_style.c "$P/marvel_original_font_id_logical.c" -o /tmp/r242-test && /tmp/r242-test
    done
