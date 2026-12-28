# R238 — original shared ButtonDisplay static default order metadata

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #14633 ButtonDisplay::.cctor 24B. Exact actual source class static metadata initialization, not authored menu data, enum declaration order inference or actual input/dispatch. No actual array allocation, device/input/UI, graphics/render/resource/native/root/held or interrupted lane.

- 0000 literal10 then 0002 actual typed MenuButtons[] newarr (TypeDef #2690, Int32 enum verified). Original dup on same array; 0008 ldtoken FieldDef 0x04003147 actual private implementation static metadata field, 000d actual System.Runtime.CompilerServices.RuntimeHelpers.InitializeArray MemberRef0xb6, 0012 static DEFAULT_MENU_BUTTONS_ORDER backing field publication, original ret 0017. Actual distinct array allocation/occurrence and actual RuntimeFieldHandle for exact original source field required; no guessed handle or generic enum enumeration. Original same array passed to genuine typed InitializeArray source then published only after its return.
- FieldRVA table row for actual field 0x3147 points to RVA0xbc8e0; exact 40B original SHA256 94df1f09ba90c2238b90655f0c03bc540df75823159b5381931228b275aef738 (matches original PrivateImplementationDetails field name). Ten actual signed Int32 source values in order: 2,4,64,128,256,512,1,8,16,32. Actual enum metadata names MenuActionX, MenuActionY, MenuActionLB, MenuActionRB, MenuPause, MenuStart, Accept, Back, RS, Cancel; not inferred and no live input. Typed data explicitly supplied to actual InitializeArray provider with original field handle and same allocated array, no manual replacement state or invented default array. Canonical R215 order getter and R226 timer-array source need actual retained static field from this source, remain separate consumers.
- Actual class static occurrence, typed newarr, RuntimeFieldHandle and InitializeArray providers mandatory. No root/class initialization activation or actual array operation, source provider must supply real source receipt; C false unavailable/failed. No partial publication before initialization return, no retry/rollback. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **10/10 O0 and O2**. Abstract source tokens and typed source Int32 values verify exact source method/array length/field handle/InitializeArray/publish order, exact original 10 values, every reached callback failure, wrong/absent array receipt/visit/field handle rejection. No actual static array, controller, menu/render or native verification.

Reproduce:
    incs=();for dir in ../recovery-*;do incs+=("-I" "$dir");done
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_button_display_static_order.c test_button_display_static_order.c -o /tmp/r238-test && /tmp/r238-test
    done
