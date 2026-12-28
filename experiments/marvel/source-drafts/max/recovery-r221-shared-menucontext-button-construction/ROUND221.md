# R221 — original shared MenuContext ButtonDisplay construction request

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. General #13895 MenuContext ctor 220B, bounded [0060,0095), following exact completed same-occurrence R219 + R220 prefix chain. Only original logical call/order and actual retained ButtonDisplay metadata; no actual menu, load, graphics, font/icon, audio, network, input, native/root/held or interrupted lane.

- Original 0061 EngineSettings.Singleton #18582, virtual actual #18416 get_GameResolution at 0066. Original source Vector2 ctor operands -9.0f, -9.0f (0075), actual Vector2.op_Addition at 007a, original resolution left operand and offset right. Reuse R216 typed Vector2 metadata representation and genuine source constructor/addition provider; no display resolution assumed, no render coordinate invented.
- At 007f original complete typed ButtonDisplay newobj #14581 receives exact preceding vector result. Genuine complete original #14581 mandatory external source owner, including its actual logical children, settings, arrays and ID sources; not a blank struct or fabricated ctor completion. Returned actual distinct ButtonDisplay receiver/constructor visit qualified; original _buttonDisplay field publication 0084 only after completed child.
- At 008a original _buttonDisplay field fresh reread. Require same retained newly published child occurrence, actual distinct setter visit; original 0090 #14611 set_ActiveButtons with unchanged Int32 flags from caller (arg1), direct shared R215 exact C existing method: backing field store then _layoutDirty=true, even if same value. No menu selection, input query, controller event or button press.
- Stop 0095 before Matrix.Identity/RenderProjection and SecondaryTarget/Renderer. C false unavailable/failed original ownership, possibly partial earlier original writes, not completion. Actual source callback/retained identity qualifications mandatory. No original DLL execution.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **23/23 O0 and O2** linked actual unchanged R215 C, uses R216 typed logical Vec2. Abstract token fixtures cover exact same receiver/child visit source sequence, every reached callback failure, independent typed resolution values including negative/fractional values, arbitrary original Int32 flags, prior source denial, missing settings, parent/child alias, wrong field/child/setter identities and callback order. Not proof of actual ButtonDisplay construction, menu, input, resource or native execution.

Reproduce:
    P=../recovery-r215-shared-menucontext-button-metadata
    incs=(); for dir in ../recovery-*;do incs+=("-I" "$dir");done
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menucontext_button_construction.c test_menucontext_button_construction.c "$P/marvel_original_menucontext_button_metadata.c" -o /tmp/r221-test && /tmp/r221-test
    done
