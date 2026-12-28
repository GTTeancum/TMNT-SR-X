# R216 — original shared ButtonDisplayStyle metadata constructor and SetupStyle

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Independent general frontend shared style source, no actual font load/resource, input, save, menu activation, render/native/root/held or previously interrupted source operation.

- Original .ButtonDisplayStyle #14648 ctor (73B): genuine new FontID default ctor #16192 with actual #9166/#9156 base chain externally qualified, publish same typed FontID field. Source Color.White→TextColor, Black→OutlineColor, Transparent→GradientColor, Black→DropShadowColor, actual Vector2.Zero→DropShadowOffset, then Object ctor. No additional Case/default or layout work. Actual source typed Color value representation reuses R200 common value interface; no guessed channels or generated graphics.
- Original #14634–#14647 Style getter/setter pairs exact retained fields: Font, four typed colors, drop shadow offset, TextCase. Original TextCase TypeDef2662 underlying Int32 verified; no normalization or extra setters. Font setter in Style is direct nullable reference store, not ButtonDisplay setter nor implicit load.
- Original ButtonDisplay.SetupStyle #14622 (95B): actual display.get_Font #14614 first; actual supplied style argument's get_Font #14634; actual complete virtual FontID #9168 get_ID then same existing destination FontID #9169 set_ID. Preserve arbitrary nullable source ID and its genuine existing index invalidation/property notification behavior through external complete source provider. Actual null destination FontID fails only after reached Style Font and source ID getter; actual null style fails at first needed style getter, no invented default. No actual FontID resource load, Font object replacement, repeated/new font, or shortcut to ButtonDisplay.set_Font (#14615 would set layoutDirty, not called here).
- Remaining original SetupStyle calls in exact order source TextColor→display #14585, OutlineColor→#14589, GradientColor→#14587, DropShadowColor→#14597, DropShadowOffset→#14591, Case→#14572. All display setters are actual simple retained backing-field stores, no dirty flag/renderer/appearance changes beyond original logical field operations. Actual source owner/argument/callback method proof required; no authored menu names.
- Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **61/61 O0 and O2**. Exact ctor and SetupStyle callback order and each reached failure, null source ID and nullable FontID/style failure order, wrong actual style argument, direct Style setter semantics and invalid color selector. Abstract opaque refs/typed scalar values only; no actual font asset, controller/input, playback, drawing, source runtime or native. Original DLL not executed.

Reproduce:

    Q=../recovery-r176-shared-animator-query
    P=../recovery-r177-shared-animator-play-request
    F=../recovery-r200-shared-player-init-flash-definitions
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" -I "$P" -I "$F" \
        marvel_original_button_display_style.c test_button_display_style.c -o /tmp/button-display-style-test && /tmp/button-display-style-test
    done
