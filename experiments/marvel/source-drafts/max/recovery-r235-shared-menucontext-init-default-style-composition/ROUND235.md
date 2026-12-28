# R235 — original MenuContext.Init direct MenuHelper style composition

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #13924 MenuContext.Init [0000,0016), direct unchanged R233 parent, actual static #13868 at 000c direct unchanged R234 source. Optional logical composition; no actual menu/UI/style resource/font/renderer/input/controller, native/root/held or interrupted lane.

- Direct R233 original parent with prior exact #19966 base literal ret, existing R215 #13913 ButtonDisplay field getter, and R218 actual SetupStyle source. Only R233 static get_button_display_style transport replaced; all other parent callbacks forwarded unchanged original context and same source receiver/occurrence. Actual static #13868 source occurrence claim distinct from original parent/base/getter source visits before entering helper. No fabricated actual instance for static source.
- Direct R234 original MenuHelper lazy default static source with actual cache read, conditional exact nested style/font ctor/setter source (R216/R217/R218), and mandatory fresh final retained static field read. Parent actual static completion source owner must qualify actual returned ref including nullable, exact same static occurrence, same parent original call, and genuine complete helper source receipt after direct source return. Only then original parent receives returned value and actual static occurrence. No old callback substitute, invented style or unproven source return.
- Preserve actual source evaluation: static helper executes even when original Display getter is null, then R233 stops at unavailable required receiver. Preserve genuine fresh null returned style as original value, no fake default; R233 stops before unqualified SetupStyle. Actual SetupStyle direct canonical source only when actual refs and visits qualify. Does not claim CLR exception execution or completed Init. Stop at original 0016 before ResetController, no actual device/controller.
- Missing runtime actual static helper lease/receipt, typed CLR/FontID/style providers and original SetupStyle source binding remain explicit. C false source unavailable/failed, possible prior actual partial source writes, no retry or rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **19/19 O0 and O2**, directly links unchanged R233/R234/R215/R216/R217/R218 C and exact canonical Wave indexed two-file zero-fuzz patch replay. Structural abstract fixture uses a preexisting opaque static ref token and executes direct canonical static two-field-read path, exact returned ref/source visit into receipt gate, then actual R218 SetupStyle first source ownership is denied. No fake successful prefix or full Init fixture. All reached callback failures, duplicate static visit, denied completion proof, fresh null return, null display static helper still evaluated, lazy branch stops at missing genuine constructor provider. R234 prior independent full abstract lazy source tests remain separate. No actual UI/assets/controller/renderer/native proof.

Reproduce:
    set -e
    B=../../mission/round182-shared-original-collection-id
    P=../../wave/recovery-shared-string-indexed-constructors
    R=$(mktemp -d /tmp/menucontext-init-helper-indexed.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    incs=("-I" "$R");for dir in ../recovery-* ../../mission/round*;do incs+=("-I" "$dir");done
    srcs=(../recovery-r233-*/marvel_original_menucontext_init_style_prefix.c ../recovery-r234-*/marvel_original_menuhelper_default_style.c ../recovery-r215-*/marvel_original_menucontext_button_metadata.c ../recovery-r216-*/marvel_original_button_display_style.c ../recovery-r217-*/marvel_original_font_id_logical.c ../recovery-r218-*/marvel_original_button_style_font_composition.c)
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menucontext_init_default_style_composition.c test_menucontext_init_default_style_composition.c "${srcs[@]}" -o /tmp/r235-test && /tmp/r235-test
    done
