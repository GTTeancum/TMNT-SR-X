# R240 — original shared MenuContext.Init bounded named LocID metadata

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #13924 MenuContext.Init 157B, independent bounded logical source [003a,0085), with original initial null display branch to 0090. Genuine earlier same-occurrence source through 003a mandatory, including actual [0016,003a) ResetController/FSM.Init and actual _menu null branch or successful GameMenu.Init if reached. Earlier unresolved source is NOT invoked, manufactured, substituted or treated as complete. No actual menu/UI/input/controller, localization lookup/asset/resource/renderer/audio/native/root/held or interrupted lane.

- Original 003b retained _buttonDisplay field read, brfalse.s at 0040 ->0090 if actual null (report branch, no LocID work). Nonnull follows exact three original expressions: 0043 fresh field read, MenuButtons flag1, original managed literal mnuConfirm (token0x70001b31), #11573 LocID(named) at 004e, actual #14625 SetLocID at 0053. Then 0059 independent fresh field read, flag32, original mnuBack (0x70001b47), actual #11573 and #14625; 0070 independent fresh field read, flag8, original mnuHelp (0x7000a558), actual #11573 and #14625. Original flags and literals from actual source, not menu content guesses or input. Original flag indices 0,5,3 determined by exact shared R236 bit method. Three distinct actual typed LocID child allocations/source occurrences.
- Direct canonical Wave typed LocID named #11573 -> #9167 (actual named indexed base, distinct from FontID named default-base overload), genuine managed source string token unchanged, cross-owner actual typed identity and numeric source ref bridge; no duplicate ID source, localization lookup/actual text/font. Actual original evaluation constructs new LocID before the callvirt even if fresh receiver null, preserve that source order then fail closed at unavailable actual receiver. Actual retained display source visit and exact actual returned child identity mandatory.
- Direct unchanged R236 #14625 on actual retained display and actual newly returned child ref, original same shared highest-bit metadata, genuine typed array cell store, then layout dirty only on successful original store. No UI interaction, actual array or input. Stop at 0085 before original RefreshLayout, or actual null branch boundary 0090 before shader/AddStates. Explicit enum distinguishes unavailable source/actual branch, never claims complete Init. C false unavailable/failed source, possible earlier partial source writes, no retry/rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **90/90 O0 and O2**, direct unchanged R236/R175 C, exact Wave two-file zero-fuzz indexed patch replay and canonical typed LocID inline entry. Isolated bounded-source abstract provider fixture, prior completion callback is only test gate, not actual earlier source or simulated ResetController/FSM/GameMenu.Init. Exact three source literals/flags, independent field reads and typed constructor order, actual R236 source array slots/call order, every reached outer/nested callback failure, denied predecessor, initial null display skip, later null still named constructor then stop, duplicate child/visit. No actual completed preceding lifecycle, array or native proof.

Reproduce:
    set -e
    B=../../mission/round182-shared-original-collection-id
    P=../../wave/recovery-shared-string-indexed-constructors
    R=$(mktemp -d /tmp/menucontext-init-loc-indexed.XXXXXX)
    cp "$B"/marvel_original_collection_id.h "$B"/verify-original-collection-string-raise.c "$R"/
    patch --batch --fuzz=0 -d "$R" -p1 < "$P/string-indexed-constructors.opt-in.patch"
    incs=("-I" "$R" "-I" ../../wave/recovery-shared-indexed-id-ctor-entry);for dir in ../recovery-* ../../mission/round*;do incs+=("-I" "$dir");done
    srcs=(../recovery-r236-*/marvel_original_button_display_id_metadata.c ../recovery-r175-*/marvel_original_animation_id.c)
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menucontext_init_loc_id_metadata.c test_menucontext_init_loc_id_metadata.c "${srcs[@]}" -o /tmp/r240-test && /tmp/r240-test
    done
