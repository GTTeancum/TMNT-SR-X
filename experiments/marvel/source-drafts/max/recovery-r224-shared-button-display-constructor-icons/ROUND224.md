# R224 — original shared ButtonDisplay logical Icons constructor and Origin

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #14581 ButtonDisplay ctor 530B, bounded [00d4,00ec), after completed actual same-occurrence R222/R223 logical prefix/defaults. Source logical child/prior qualified receipt only, no actual menu/renderer/resources/actor/audio/device/input/native/held or interrupted lane.

- At 00d5 actual new Animator2d default ctor #16808. Reserve actual typed separate child/constructor occurrence, require explicit same original child/source owner (including uniqueness from prior retained children) and directly link existing canonical R186 complete logical Animator constructor source. Original exact R186 field/getter/base setter order, no animation data/resource loaded, no playback, no duplicated constructor. At 00da publish original Icons backing field only after child source returns successfully.
- At 00e0 actual nonvirtual System.Object::.ctor on same retained ButtonDisplay receiver, following the actual child publication. Mandatory original external base callback, not assumed return.
- At 00e7 actual nonvirtual #14574 ButtonDisplay.set_Origin(arg1) on same retained ButtonDisplay. Exact source #14574 body only direct typed Origin backing field write and ret, independently reusable shared implementation; no layout dirty or additional coordinate transformation. Distinct actual setter source visit qualified, forward unchanged input typed vector from original #14581 argument, not prior constructor default resolution result from R223.
- Stops 00ec before EngineSettings.ButtonDisplayTextCase and typed optional color metadata. No full ButtonDisplay constructor receipt. C false means source unavailable or failed qualification/callback, possibly partial actual preceding writes, no retry or rollback. Actual DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **38/38 O0 and O2**, directly links unchanged R186 C and source fixture callbacks. Exact outer child/base/setter order and all nested R186 field order, every reached outer/child callback failure, actual child alias/visit and setter wrong receiver/occurrence, denied child ownership and shared standalone original direct setter. Existing R186 fixture's unused renamed main only receives narrow return-type suppression because main implicit return convention no longer applies. Abstract opaque refs and value trace, not actual Animator, ButtonDisplay, object/base execution, resource, renderer or native proof.

Reproduce:
    incs=();for dir in ../recovery-*;do incs+=("-I" "$dir");done
    P=../recovery-r186-shared-animation-constructors
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_button_display_constructor_icons.c test_button_display_constructor_icons.c "$P/marvel_original_animation_constructors.c" -o /tmp/r224-test && /tmp/r224-test
    done
