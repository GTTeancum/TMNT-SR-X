# R188 — shared original AnimatedGameObject and BasicAnimatedGameObject Reset

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. #17765 AnimatedGameObject.Reset, #17857 BasicAnimatedGameObject.Reset, #17860 ApplyShaderPaletteIndex. Genuine distinct shared class source methods, actual base/metadata callbacks and previous reusable source owners. No actual actor, asset load, playback, renderer/audio, native or held work.

- #17765 actual nonvirtual GameObject2d.Reset first (external base), fresh Animator → R181 #16900 Reset. Actual EnableAnimationMessagesOnStart and #17752 setter independently reads actual Animator then writes #16885 source property. MasterVisibility=true, InvisibleFromBlinking=false, actual virtual FaceRightOnStart then actual virtual object HorizontalFlipped=!FaceRight. Fresh Animator, actual virtual object Position then AnimationOffset, source Vector3 addition, original #16905 SetPosition(Vector3)→#12402 To2D (X,Y-Z) and logical Position2D setter. Fresh Animator then actual retained _animColor value to actual typed setter via callback; no rendered color or actor movement.
- #17857 separate original GameObject2d.Reset then direct Basic fields AnimationOffset=Vector3.Zero, FadeDuration0, FadeState0; fresh Animator → R181 Reset; fresh Animator and retained AnimColor setter. StartActive false short-circuits StartVisible; retain actual visibility bool. First independent ContextManager.Singleton.EditorMode read; noneditor applies actual fresh Animator.Visible. Actual _animation field and genuine IsEmpty; only nonempty fresh Animator then fresh same field/actual R175 #17054 GetAnimID, result even -1 invokes full R178 #16854 setter. Actual #17860 palette gate; fresh Animator then actual InitialFrame and R178 #16871 setter. Actual HorizontalFlip → virtual object setter; fresh Animator and VerticalFlip setter; fresh Animator and Rotation degrees, original #12352 scalar conversion .01745329238474369f*degrees and setter. Second independent actual editor singleton/read; editor returns. Noneditor repeats actual fresh Animator.Visible with original local bool, then actual UseRandomFrame. True retains first actual Animator for setter and independently reads second actual Animator for R178 #16872 CurrentAnimationFrameCount, external original ParisMath.GetRandom(0,count-1) result then full #16871 setter on first receiver. No local RNG, forced frame or fabricated input/body; #12317/#12318 source owner remains external.
- #17860 actual fresh Animator.AnimationData; null return. Present fresh Animator and fresh AnimationData; actual HasIndexedShader (#16987 _indexedShaderData!=null). Only true fresh Animator then actual authored ShaderPaletteIndex and original logical palette-index setter; no actual shader/texture/renderer operation.

Standalone C/H directly links unchanged R181/R178/R176/R175 C and R185 identity contract. Distinct actual object, Animator and AnimationID source visits required, actual callback not performed if wrong identity. C false is source provider unavailable/failed, possibly partial effects, not synthetic success or permission to retry. Actual typed base, field, source RNG, and color/property providers remain external. No active integration.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **80/80 O0 and O2**. Fixture exact shared Animated and Basic Reset order through actual linked R181/R178/R175 bodies (nullable Animator-data source scope), logical source vector sum/projection, original actual visibility/editor gates, genuine nonempty ID route, random callback original bounds and setter source, palette standalone null/nonindexed/indexed, wrong child identity and every reached Basic callback failure. Opaque local reference tokens/scalar test fields only, no actual actor, RNG, animation, frame, renderer/audio, asset or native execution. Original assembly never executed.

Reproduce:

    O=../recovery-r185-shared-animated-object-init
    R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    I=../recovery-r175-shared-animation-id-resolver
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$O" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" \
        marvel_original_animated_object_reset.c test_animated_object_reset.c \
        "$L/marvel_original_animator_data_lifecycle.c" "$S/marvel_original_animator_setters.c" \
        "$Q/marvel_original_animator_query.c" "$I/marvel_original_animation_id.c" \
        -o /tmp/animated-object-reset-test && /tmp/animated-object-reset-test
    done
