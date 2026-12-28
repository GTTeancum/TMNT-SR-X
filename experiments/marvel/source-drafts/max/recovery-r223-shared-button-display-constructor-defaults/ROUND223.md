# R223 — original shared ButtonDisplay constructor logical defaults

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #14581 ButtonDisplay ctor 530B, bounded [0045,00d4), after original same-occurrence R222 prefix. Original logical constructor defaults and exact source provider order only, no actual settings change, menu, display, font/icon asset, renderer/audio, input/network, native/root/held or interrupted lane.

- 0046 actual EngineSettings.Singleton #18582 and virtual #18416 GetGameResolution; original independent source read inside ButtonDisplay constructor (not retained parent R221 resolution). Actual Vector2 ctor(-9.0f,-9.0f) then Vector2.op_Addition with genuine resolution left operand; directly store exact computed Origin backing field at 0064. Use shared R216 typed value and source callbacks, no screen assumption or mutation/set_Origin invocation yet.
- 006a actual Color.White then ButtonColor field; independently 0075 Color.White then TextColor; independently 0080 Color.Transparent then TextGradientColor; independently 008b Color.Transparent then TextOutlineColor. All direct constructor backing field writes, no setter/dirty side effects, never cached literal or inferred channel packing. Existing R216/R200 typed source Color used.
- 0096 actual Vector2.Zero, DropShadowOffset backing field; then 00b0 Color::.ctor(Int32,Int32,Int32) with source 208,208,208 and HoverColor store; 00ca same actual three-Int32 constructor with 172,172,172 and FlashColor store. Signature original MemberRef 0x89f (3 Int32, void), no inferred alpha, exact typed source return from actual RGB constructor.
- Stop 00d4 before Animator2d. No complete ctor/receipt, actual rendering, source asset or actual actor. Genuine same retained initialization/typed source settings and value providers mandatory. C false unavailable/failed source, possibly prior partial original writes, no retry/rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **26/26 O0 and O2**. Opaque source/scalar fixtures verify exact every reached method/field order and callback failure; independent literal reads forwarded separately (distinct test value tokens), exact RGB source args, negative/fractional input resolution values, same-occurrence prefix denial and null settings failure. Abstract source provider tokens only; not evidence of actual backed colors, renderer, settings, native or live menu.

Reproduce:
    incs=();for dir in ../recovery-*;do incs+=("-I" "$dir");done
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_button_display_constructor_defaults.c test_button_display_constructor_defaults.c -o /tmp/r223-test && /tmp/r223-test
    done
