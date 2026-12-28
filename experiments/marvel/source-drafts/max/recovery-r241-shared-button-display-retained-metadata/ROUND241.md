# R241 — original shared ButtonDisplay retained logical metadata

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original reusable ButtonDisplay direct field methods relevant to constructor/style/layout prerequisites, no actual layout refresh, renderer, UI/resource, controller/input, audio/native/root/held or interrupted lane.

- Exact original #14600/14601 Background (NinePatchControl typed ref), #14608/14609 Icons (Animator2d typed ref), #14614/14615 Font (FontID typed ref). Direct actual nullable ref getter/setter. Only original set_Font performs original backing field write then _layoutDirty=true at 0009, even same/null value; no generated ID or resource, no additional dirty writes on Background/Icons. Actual #14608 getter now independently reusable for R227 source callback, no actual Animator.
- Exact #14569 StartPos, #14570 Size, #14573 Origin and #14590 DropShadowOffset typed Vector2 direct getters; #14591 DropShadowOffset setter direct field write. R224 existing Origin setter unchanged, no duplicate. Actual copied typed R216 vector values, no position calculation. #14602/14603 BackgroundPositionOffset and #14604/14605 BackgroundSizeOffset original XNA Point (two Int32 values, not Vector2) backing field getters/setters, no inferred scaling. #14606/14607 RenderPriority original Single field getter/setter, not int or actual renderer operation.
- Exact #14575/14576 Centered, #14577/14578 HideAccept, #14579/14580 HideCancel Boolean logical field getters/setters, no actual accept/cancel behavior. Exact #14582/14583 ButtonColor, #14592/14593 HoverColor, #14594/14595 FlashColor original typed Color backing field getters/setters, reuses R216/R200 shared typed source value. No actual hover/flash state or effects. No inferred dirty flag or color modification.
- All original direct instance method/field identities actual source qualification required. R215 ActiveButtons/order/vertical and R225 actual style setters unchanged, controller/held/click methods deliberately outside scope. C false unavailable/failed source, Font prior field write may remain if later dirty callback fails, no retry/rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **39/39 O0 and O2**. Abstract typed source values and source-owned refs verify exact method/field pairs and nullable source refs, only Font dirty order/every callback fail with partial write, Vector2, Point signed extrema, Single priority, Color value, booleans and wrong field rejection. No actual control/Animator/font/UI/resources/input/render/native proof.

Reproduce:
    incs=();for dir in ../recovery-*;do incs+=("-I" "$dir");done
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_button_display_retained_metadata.c test_button_display_retained_metadata.c -o /tmp/r241-test && /tmp/r241-test
    done
