# R222 — original shared ButtonDisplay constructor prefix

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #14581 ButtonDisplay ctor 530B, bounded [0000,0045), before EngineSettings or other style metadata. Genuine logical child/field setup, supports later actual R221 complete typed constructor dependency; not complete ctor receipt. No actual menu, font resources, graphics, audio, network, inputs, native/root/held or interrupted lane.

- At 0001 get_Vector2.Zero then _startPos field store; independent 000c get_Vector2.Zero then _size store. Original two distinct source reads, shared R216 typed Vector2 metadata, no coordinate/display assumption.
- At 0017 original FontID default ctor #16192 newobj, exact typed child/occurrence bridge via established R218 MarvelOriginalStyleFontChild, direct canonical R217 source C -> actual Wave indexed #9166 plus inherited ID setter/normalization. Same typed actual allocation and lifetime required, no numeric/pointer cast, no duplicate FontID source. Publish original _font at 001c only after complete child. No resource/font query.
- 0023 _hoverButtonIndex = -1, 002a _flashButtonIndex = -1. These are source metadata sentinels, not hovered/pressed state. Then original System.Text.StringBuilder default ctor at 0030, store _stringBuilder at 0035; actual generic List<Int32> default ctor 003b (MemberRef 0x4f6, TypeSpec1009 resolves System.Collections.Generic.List`1<Int32>), store _tempButtonList at 0040. Both require genuine complete typed child ctor callbacks and actual distinct source object/occurrence refs; no fake buffers or managed collection contents. Parent, FontID, StringBuilder and List identities remain distinct.
- Stop 0045 before EngineSettings.Singleton access. No full ButtonDisplay construction/receipt, actual allocation, asset loads or new runtime behavior. Failure is source unavailable/incomplete, partial original writes may precede failure, no retry or rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **37/37 O0 and O2**, direct unchanged R217 C and Wave canonical indexed patch exact two-file zero-fuzz replay against Mission R182 header/fixture (patched H SHA256 4a921d53b19bfa20bb719d5fa16448eff4e41ae2ba6f08044cc1fe246aff7fb2). Test uses canonical opaque typed ID fixture callbacks unchanged, covers every reached outer and nested shared constructor callback failure, exact order, both negative sentinels, wrong/duplicate child identity or occurrence and denied FontID owner. Abstract opaque references and scalar traces only; no actual retained UI object, physical resources, native test or root binding.

Reproduce:
    set -e
    B=../../mission/round182-shared-original-collection-id
    P=../../wave/recovery-shared-string-indexed-constructors
    R=$(mktemp -d /tmp/button-display-indexed.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    incs=("-I" "$R");for dir in ../recovery-* ../../mission/round*;do incs+=("-I" "$dir");done
    F=../recovery-r217-shared-fontid-logical-owner
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -ffunction-sections -fdata-sections "${incs[@]}" marvel_original_button_display_constructor_prefix.c test_button_display_constructor_prefix.c "$F/marvel_original_font_id_logical.c" -Wl,--gc-sections -o /tmp/r222-test && /tmp/r222-test
    done
