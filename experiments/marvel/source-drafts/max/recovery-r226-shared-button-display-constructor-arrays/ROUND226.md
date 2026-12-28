# R226 — original shared ButtonDisplay typed constructor arrays

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #14581 ButtonDisplay ctor 530B, bounded [0150,01ca), after genuine same-occurrence original R222–225 receipt chain. Original typed array construction/publication order only. No actual input, UI/renderer, graphics/font/resource, native/root/held or interrupted lane.

- 0151 actual static DEFAULT_MENU_BUTTONS_ORDER MenuButtons[] (TypeDef2690) field, actual ldlen and conv.i4 length, new exact Single[] _heldButtonTimer (0158/015d). Length is actual retained source length, never inferred from constant 28, enum count or a selected controller. Null source array or actual negative conv.i4 result stops at reached original operation.
- Then 8 exact declared arrays, each original length 28: LocID[] _buttonLocID (0165/016a); String[] _buttonCachedText (0172/0177); independently String[] _buttonSecondaryCachedText (017f/0184); independently String[] _buttonOverrideText (018c/0191); AnimationID[] _iconID (0199/019e); List<LocID>[] _buttonSecondaryLocIDs (01a6/01ab); Int32[] _buttonSecondaryLocIDIndices (01b3/01b8); Nullable<Color>[] _buttonSecondaryColor (01c0/01c5). Original TypeDefs 2443 LocID, 2848 AnimationID; TypeSpec875 original generic class List<LocID>, not preinitialized lists; TypeSpec1174 original value type Nullable<Microsoft.Xna.Framework.Color>, not raw color or inferred default. Metadata field signatures verified against actual types.
- Each actual newarr callback requires genuine exact typed distinct zero-initialized array allocation/occurrence and same original owner; no actual allocator supplied. Original field publication after each separate successful allocation. Distinct array identities even same element type/length; no aliased parent/static/prior array. No array cell writes, no LocID/AnimationID constructors, which occur in next loop beginning 01ca; prior canonical typed child source owners not duplicated. No actual held input timer semantics or state changes.
- Stop at 01ca before loop, no full ButtonDisplay constructor receipt. C false source unavailable/failed original operation or owner, potentially preceding partial source writes, no retry/rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **61/61 O0 and O2**. Abstract opaque refs/scalars verify exact 9 allocation/source field order and all callback failures, timer length independent of fixed 28, zero/negative length, null static ref, denied prior chain, duplicate arrays and duplicate occurrence/no genuine allocation claim. No actual array allocation/content, controller, assets, rendering or native proof.

Reproduce:
    incs=();for dir in ../recovery-*;do incs+=("-I" "$dir");done
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_button_display_constructor_arrays.c test_button_display_constructor_arrays.c -o /tmp/r226-test && /tmp/r226-test
    done
