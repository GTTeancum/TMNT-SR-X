# Original shared SubMenu and SelectionMenuControl metadata getters

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #14405/14407, #15330/32/36/40/42/44/46/68/78/85/87/89 original retained metadata getters. #15336 directly uses actual shared MenuObject #14051, #15387 reads actual animator ref then virtual #16841. Extend canonical R178 Animator setter owner with its exact existing field getter, no new storage or duplicate behavior. Int32 flags/enums and nullable refs preserved; no actual selected item, menu activation or input/resource/render.

2-file opt-in patch on original R178 C/H, no fuzz and byte-identical replay. Host strict C11 O2 UBSan PASS15 actual shared source tests, original R178 83 regression unchanged. Actual shared menu property source linked; unrelated unused setter methods GC-sections. No runtime, native or held.

    P=marvel-drafts/character/recovery-shared-selection-control-metadata
    C=marvel-drafts/character; M=marvel-drafts/max; S=marvel-drafts/mission
    R=$(mktemp -d /tmp/selection-control-verify.XXXXXX)
    cp "$M/recovery-r178-shared-animator-setters/"marvel_original_animator_setters.[ch] "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/animator-path-getter.opt-in.patch"
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -ffunction-sections -fdata-sections -I"$R" $(for d in "$C"/recovery-* "$M"/recovery-* "$S"/round*; do printf '%s ' "-I$d"; done) "$P/"*.c "$R/marvel_original_animator_setters.c" "$C/recovery-shared-menu-object-properties/marvel_original_menu_object_properties.c" -Wl,--gc-sections -o /tmp/root-selection-control-meta && /tmp/root-selection-control-meta
