# R231 — original shared MenuContext retained logical property methods

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. General source metadata methods adjacent to previous MenuContext constructor/retained source owners. Exact original literal returns and typed direct getters/setters, no actual rendering/target/resource/audio/controller/input/menu, held/native/root or interrupted lane.

- Original #13896 MenuContext.get_IsPopupMenu returns literal false; actual distinct derived Popup #9810 override returns literal true. Keep separate actual source method ownership, no defaulting unknown derived dispatch or simulating Popup activation.
- Exact original #13905/13906 ConfirmSound and #13907/13908 CancelSound SoundID references (actual TypeDef3103), #13911/13912 actual MenuController _controller (TypeDef3062), #13916/13917 AlphaMaskTexture (actual XNA Texture2D). Each original direct same receiver backing-field getter/setter and ret. Preserve actual nullable original reference; no SoundID construction/replacement, sound/playback, controller query/assignment beyond logical source field, actual texture/graphics.
- Exact #13899/13900 RenderViewport XNA Graphics.Viewport value, #13918/13919 AlphaMaskSampleRegion XNA Rectangle value; direct backing field read/write and ret. Original metadata fields are value types, not nullable reference; preserve genuine copied typed value token (same R160 representative convention as R230 Matrix), never guess field layout, transform region or calculate viewport. #13920/13921 AlphaMaskInvert Boolean direct backing field read/write and ret.
- Exact #13897/13898 RenderTarget static reference field read/write and ret, separate actual original static class method occurrence, not same actual instance or SecondaryTarget. No actual render target create/dispose/bind. Original nullable source ref preserved.
- Reuses R230 copied value/opaque reference schemes, explicit original source method qualification. R215 and R230 existing ButtonDisplay/projection/SecondaryTarget methods unchanged. C false unavailable/failed original callback, no invented field contents. Original DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **42/42 O0 and O2**, abstract logical reference/value fixture. Separate actual base/derived constant return, exact original method dispatch, genuine nullable refs/direct backing store/get, nonnull value token validation, typed field order, getter/setter failure/no inferred successful value, distinct static source occurrence. No actual retained menu/controller/sound/renderer/resource or native proof.

Reproduce:
    incs=();for dir in ../recovery-* ../../mission/round*;do incs+=("-I" "$dir");done
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menucontext_retained_properties.c test_menucontext_retained_properties.c -o /tmp/r231-test && /tmp/r231-test
    done
