# R236 — original shared ButtonDisplay logical ID metadata methods

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #14624 FindMostSignificantBit, #14625 SetLocID, #14626 SetOverrideText, #14627 SetIcon. Exact generic logical source array/ID methods, no actual input/device/controller, UI, localization lookup, rendering, resource, audio, native/root/held or interrupted lane.

- #14624 original Int32 input repeatedly increments count and shifts via IL shr.un, then returns count-1. Logical unsigned 32-bit shift, not arithmetic signed shift, not lowest set bit or one-hot-only check. Original zero -> -1, combinations -> highest bit, bit31 or negative Int32 ->31, no invented clamping/validation. Actual MenuButtons original TypeDef2690 Int32.
- #14625 actual original _buttonLocID typed array field read first, same actual ButtonDisplay #14624 nonvirtual method visit, original nullable LocID argument stelem.ref at 000e, then actual direct _layoutDirty=true at 0011. #14626 same exact body using original _buttonOverrideText typed String[] and supplied nullable String. No clone/new ID, text/localization evaluation, input or actual menu. Source array/store callback must enforce genuine bounds/type/identity; no fixed current array length assumed. Original current array null is checked only after exact index source method; invalid source array/index/store leaves layout dirty unchanged. Prior R226 typed field identities reused.
- #14627 actual _iconID field read, same original #14624 index method, original ldelem.ref at 000d, actual existing AnimationID cell then virtual set_ID at 000f on same retained original ID. Direct unchanged R175 canonical #16785 method, with actual derived #17052 cache invalidation provider, corresponding base ID setter and property notification, original supplied nullable String preserved. No new Animator/ID, actual animation lookup/playback, or icon resource. Distinct genuine ID setter occurrence and same existing array cell required. Actual _layoutDirty=true only after reached complete setter source.
- Genuine original retained fields/array operation/typed identity and source qualification mandatory. All C false source unavailable/failed, possibly partial preceding source mutations (e.g. genuine nested cache invalidation); no retry/rollback. Original DLL not executed. No call from MenuContext.Init or other root.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **52/52 O0 and O2**, direct unchanged R175 C. Abstract source fixture verifies exact unsigned MSB behavior including zero, combination/high-bit/signed edge; actual supplied nullable refs and correct array fields, distinct source visits, exact existing ID setter/cache notification order, every reached failure/invalid array/cell/index and no layout dirty on fail. No actual arrays, IDs/menu/input/assets or native proof.

Reproduce:
    incs=();for dir in ../recovery-*;do incs+=("-I" "$dir");done
    P=../recovery-r175-shared-animation-id-resolver
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_button_display_id_metadata.c test_button_display_id_metadata.c "$P/marvel_original_animation_id.c" -o /tmp/r236-test && /tmp/r236-test
    done
