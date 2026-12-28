# R230 — original shared MenuContext logical projection and SecondaryTarget branch

Read-only original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. General original #13895 MenuContext ctor 220B, bounded [0095,00a7) following genuine completed same-occurrence R219–221/R229 preceding source. Original logical Matrix value and retained static reference branch only. No renderer, RenderTarget allocation, graphics, UI, resources, input, audio, native/root/held or interrupted lane.

- 0096 actual Microsoft.Xna.Framework.Matrix.Identity value getter (MemberRef0x818). Existing Mission R191 convention uses actual copied XNA Matrix value token in shared R160 MarvelOriginalRepresentativeRef type; use same typed source token, no inferred matrix bytes, renderer or projection calculation. 009b original #13902 set_RenderProjection on exact same actual MenuContext receiver, separate source visit and unchanged typed original value. Original #13901 getter and #13902 setter actual simple corresponding backing field read/store and ret, independently reusable. No renderer callback.
- 00a0 original static #13903 get_SecondaryTarget (actual class static backing field read and ret, no instance receiver), then brtrue.s direct original ret at 00db. Shared original #13903 and #13904 static getter/setter exact logical ref field read/store; separate genuine class-static method occurrence, not fabricated MenuContext receiver. Preserve nullable original target reference and no allocation or disposal. Only getter is called in this ctor scope; #13904 shared direct method available for separate genuine source owner.
- Nonnull actual retained target -> report original branch to ret at 00db; null -> report original source boundary 00a7 before Renderer.Singleton/GraphicsDevice/EngineSettings/XNA RenderTarget2D construction. Do not fabricate new render target or skip null branch, no actual renderer or resources. Explicit enum distinguishes unavailable source from actual null/nonnull retained branch. No claim of whole MenuContext completion or genuine source-root return, still requires actual preceding owner/retained field providers/receipts and actual downstream renderer owner if null.
- Actual original callback failures/invalid owner stop, potentially preceding original writes, no retry or rollback. DLL not executed.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **18/18 O0 and O2**. Abstract token fixture verifies both source branch outcomes, exact callback order and every reached failure, missing matrix/wrong same receiver or distinct source visits/denied predecessor, and separate reusable instance Matrix and static nullable ref getter/setter. No actual Matrix bytes/resources/graphics/target, no actual MenuContext or native execution.

Reproduce:
    incs=();for dir in ../recovery-* ../../mission/round*;do incs+=("-I" "$dir");done
    for O in 0 2;do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined "${incs[@]}" marvel_original_menucontext_projection_metadata.c test_menucontext_projection_metadata.c -o /tmp/r230-test && /tmp/r230-test
    done
