# Original Scene2d constructor final static Texture2D dependency

Exact original ParisEngine #13022 IL0192–01b0 (ret IL01af), final range following R203 logical construction. ParisEngine.dll SHA ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Source-only typed callback, no actual asset load, graphics/resource allocation, scene/root/native/guest/held operation.

Exact metadata correction: MethodSpec0x3c4 resolves original ContextManager.LoadContent<T> #20055 instantiated with Microsoft.Xna.Framework.Graphics.Texture2D (generic signature 0a01128625). Original static _emptyPixelTexture field 0x1efa signature 06128625 is the same Texture2D, NOT ReloadableTexture and not a generic GetResource method. R203 descriptive resource shorthand was before this range; its source code stops before it and is unchanged. #20055 parameters are path, global, forceReload; original concrete call below is global=true, forceReload=false.

Original IL:
- 0192 actual static _emptyPixelTexture getter. If nonnull, branch directly to 01af ret. No ContextManager read, reload, replacement, dispose, resource validation or rendering.
- 0199 actual ContextManager.Singleton.
- 019e original literal path Global\transparentpixel (data string only, no asset opened/read).
- 01a3 true and 01a4 false: actual LoadContent<Texture2D>(path,global=true,forceReload=false). Genuine #20055 logic is original path normalization and original global/ordinary content manager choice, no forceReload for this call. This draft leaves that exact typed loader as required original callback; no new loader or resource processing.
- 01aa original static Texture2D field store of returned actual reference, including nullable return if actual source provider returns null (original tests no result before store). Then ret. No invented texture or failure forced solely on a genuine nullable source return.
- Actual retained same Scene/constructor occurrence and prefix completion authority required; genuine loader method/body on the actual ContextManager explicitly requalified before and after call. Missing/failed callback cannot publish a fake result.
- Scoped callback sequence complete does not produce a real constructor return receipt. No asset, renderer or actual loader provider installed. No claim actual texture exists.

Host GCC C11 Wall Wextra Werror UBSan PASS12. Existing cached texture skips loader entirely, null texture source exact path/type callback and args, same returned ref store, genuine nullable returned abstract ref store, each reached failure, unavailable context, missing/revoked actual loader ownership, stale constructor occurrence and missing owner. Abstract fixture never reads a file or creates graphics resource.

Compile from this directory:
    m=..
    cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I "$m/round157-shared-original-scene-ready-method" -I "$m/round160-shared-original-scene-get-player" -I "$m/round172-shared-original-scene-screen-visibility" -I "$m/round186-shared-original-camera-reset-lifecycle" -I "$m/round203-shared-original-scene-constructor-prefix" verify-original-scene-constructor-tail.c -o /tmp/verify-r205 && /tmp/verify-r205

R203 original logical prefix manifest 0a235c444f4d47ec538abd02c2f4dd8617d8134ef063ad69809c4ddd7f6e0a1e; shared actual constructor occurrence type. No copied loader or authored resource fallback.
