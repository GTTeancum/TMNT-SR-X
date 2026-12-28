# Original shared MenuTextControl, FloatTextControl and FloatString construction
ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #14825 [0000,005d) and #14734 [0000,006e) exact retained prebase fields, direct shared FontID/LocID/OptionalColorID child source, typed String literals, distinct newobj child refs; original #17372 FloatString source literals "0", "{0}" then genuine Object. MenuText original named Loc "mnuConfirm" and Int32.MaxValue; FloatText raw default Loc, format and display caches, scale1. Direct actual #14049 MenuObject base wrapper, no actual #9330 completion or original MenuText suffix claimed. No actual text evaluation, UI, renderer, assets, native or held operation.

Strict GCC C11 O2 UBSan PASS10 abstract direct FontID/LocID source, incomplete child/base and order/identity boundary cases. No positive full parent completion.

Reproduce exact canonical Wave indexed/render/group header chain to R.
    M=marvel-drafts/mission; X=marvel-drafts/max; C=marvel-drafts/character; W=marvel-drafts/wave
    P=$C/recovery-shared-text-control-constructors
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -ffunction-sections -fdata-sections -Wl,--gc-sections -I "$R" -I "$W/recovery-shared-indexed-id-ctor-entry" $(for d in "$M"/round* "$X"/recovery-* "$C"/recovery-*; do printf '%s ' "-I$d"; done) "$P/"*.c "$C/recovery-shared-optional-color-id/marvel_original_optional_color_id.c" "$X/recovery-r217-shared-fontid-logical-owner/marvel_original_font_id_logical.c" "$C/recovery-shared-menu-base-constructors/marvel_original_menu_base_constructors.c" -o /tmp/root-text-ctor && /tmp/root-text-ctor
