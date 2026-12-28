# R215 — original shared MenuContext/ButtonDisplay retained layout metadata

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Independent general frontend metadata scope only, unrelated to held startup or previous Reset operation. No controller/input, actual saved state, visual rendering, asset loading, menu activation, native/root, live actor or gameplay. Original MenuButtons enum TypeDef2690 actual underlying Int32 metadata verified; arbitrary source mask preserved, not a hardcoded authored menu.

- ButtonDisplay #14610 get_ActiveButtons exact retained _activeButtons field; #14611 set_ActiveButtons writes actual incoming enum flags then always sets _layoutDirty=true (even if equal). Original #14616/#14617 IsVertical and #14618/#14619 OverrideMenuButtonOrder getter/setter pairs follow same layout-dirty pattern for setters. Override order is actual nullable managed array reference, not a constructed/synthetic default.
- #14568 MenuButtonsOrder getter reads _overrideMenuButtonsOrder; actual null branch reads exact static DEFAULT_MENU_BUTTONS_ORDER field. Actual nonnull branch reads the override field a second independent time and returns that actual result (even null), no fallback/reconstruction or sorting by name. No actual static initialization or authored menu button list.
- MenuContext #13909/#13910 ActiveButtons getter/setter read actual retained _buttonDisplay then direct original shared #14610/#14611 through exact source child receiver and visit. Actual field null cannot invoke instance getter/setter, returns failure, not default flags. #13913 ButtonDisplay getter directly returns actual field including genuine null. No duplicate ActiveButtons owner or direct context flag write.
- MenuContext #13914/#13915 DisableInput and #13922/#13923 DisableButtonFlashing directly read/write actual backing bool fields only. No physical input enable/dispatch, flashing effect, playback or trigger; no added side effects. Actual source method/instance providers required for every operation, no active menu/root binding. C false means unavailable/failed source provider, not a successful default or permission to replay. Original binary not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **27/27 O0 and O2**. Exact delegated get/set order, every reached set callback failure, null display and wrong child ref/visit, distinct nullable order/default and fresh second read (including genuine null), dirty flag regardless equal value, direct context bools. Opaque local source callback tokens/scalars only, no actual controller/input/render/menu object. Recovery MenuController metadata group is distinct, not duplicated.

Reproduce:

    Q=../recovery-r176-shared-animator-query
    P=../recovery-r177-shared-animator-play-request
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" -I "$P" \
        marvel_original_menucontext_button_metadata.c test_menucontext_button_metadata.c -o /tmp/menucontext-button-metadata-test && /tmp/menucontext-button-metadata-test
    done
