# R225 — original shared ButtonDisplay constructor style settings

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #14581 ButtonDisplay ctor 530B, bounded [00ec,0150), following genuine actual same-occurrence R222–224 constructor prefix/child/defaults. Only original read-only setting source requests and retained metadata setter methods, no actual settings, rendering, resources, audio, input, native/root/held or interrupted lane.

- At 00ed fresh EngineSettings.Singleton #18582, virtual #18524 get_ButtonDisplayTextCase, original nonvirtual #14572 set_TextCase. Exact reusable shared #14572 implementation simply original same receiver typed Int32 TextCase backing field store, no clamping or layout changes.
- At 00fd fresh EngineSettings singleton, virtual actual #18526 get_ButtonDisplayTextColor; then actual #17335 OptionalColorID.GetColor on exact typed returned object; nonvirtual actual #14585 set_TextColor. Independently fresh same source sequence for outline (0112 #18532, #14589), gradient (0127 #18528, #14587), drop shadow (013c #18530, #14597). Five independent original settings reads, not cached. All four #14585/14589/14587/14597 setters have exact direct original corresponding Color backing field store and ret. Shared reusable setter implementation uses R216 actual typed Color/field contract, no dirty/layout/invalidation effects. Original virtual sources and same retained distinct setter visits mandatory.
- #17335 actual GetColor body reads NamedColor #17331, calls virtual generic IsEmpty; true obtains #17333 ColorWhenEmpty; otherwise fresh NamedColor and actual virtual #17323 ColorID.GetColor. R225 requires the complete genuine method callback, does not implement/assume named color resolution, skip the nested branch, infer fallback, inspect/mutate actual settings or load assets. Null EngineSettings/OptionalColorID stops at reached instance call; nullable color is not invented. Exact actual same source values forwarded unchanged.
- Stop at 0150 prior typed constructor arrays/IDs. Not whole ButtonDisplay ctor or actual runtime receipt. C false source unavailable/failed, potentially partial earlier actual field writes, no retry or rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **52/52 O0 and O2**. Abstract source fixtures verify exact callback order, five distinct fresh settings references, original getter/setter method sequence, unchanged Int32/typed Color values, every reached callback failure, each null settings or OptionalColorID stop, incorrect same retain setter receiver, duplicate setter visit and prior completion denial. No actual settings field inspection/change, color lookup/renderer, UI or native proof.

Reproduce:
    incs=();for dir in ../recovery-*;do incs+=("-I" "$dir");done
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_button_display_constructor_style_settings.c test_button_display_constructor_style_settings.c -o /tmp/r225-test && /tmp/r225-test
    done
