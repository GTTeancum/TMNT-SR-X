# R186 — shared original Animator, animated-object, ID and metadata constructors

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Generic source constructor owners, actual newobj/CLR/base callbacks external. No actual actor, allocation, asset load, renderer, audio, playback, native or held work.

- #16808 Animator2d ctor: pre-base actual blinkOriginalColor=Color.White, direct AnimationSetPath=interned empty, direct EnableAnimationMessages=true. System.Object ctor; PlaySpeed=1, Visible=true, Position2D=Vector2.Zero, HasJustChangedFrame=false, horizontal/vertical flip false, Delay=0, Finished=false, IsBlinking=false, AnimColor=Color.White, IsVisibleOnScreen=true, IsAudibleOnScreen=true, actual AnimationData backing setter null, AlignScreen=false, OverrideTexture=null, Scale=1. Reuses R181/R184/R177 source field/property contracts; no high-level SetAnimationData or animation path loader call for direct constructor stores.
- #17718 AnimatedGameObject ctor source pre-base fields: FaceRightOnStart=true, AnimColor White, AnimationOffset Vector3.Zero, AudibilityZone Rectangle.Empty, EnableAnimationMessagesOnStart=true, ReenableAnimationMessagesOnPlayAnimation=true, MasterVisibility=true; actual GameObject2d base ctor; original newobj Animator2d #16808, then actual set_Animator. #17804 BasicAnimatedGameObject ctor has distinct pre-base order: AnimColor White, newobj AnimationID #17049 then retained _animation, newobj AnimationTextureID #16797 then retained _animationTexture, shader palette index1, TriggeredColor White, StartVisible=true, newobj Animator2d #16808 then direct retained Animator field, ParallaxSpeed Vector2.Zero, actual GameObject2d base ctor, actual UseRandomFrame=true setter, actual RenderPriority.ID set to original global class-name literal "BasicAnimatedGameObject". No random frame chosen or render performed. Actual typed child allocation receipt, source visit and distinct identities required; source constructor completes before child publication; base methods stay external.
- #17049/#17050 AnimationID ctor direct _animIndex=-1 before respective #16777/#16778 BaseAnimationCollectionID ctor; #16797/#16798 AnimationTextureID same with _textureID=-1. Both base overloads call matching #9156/#9157 CollectionIDString ctor then actual external generic string collection-ID base ctor. Overload identity distinguished even nullable explicit argument. R175 same cache field setter contract reused, no ID name guessed.
- #16967 Animator2dData ctor source creates/stores typed Animations, TextureFilenames, sets IsShaderPaletteEnabled=true, creates/stores PaletteNames, Textures, direct Path=interned empty, obtains actual StringComparer.OrdinalIgnoreCase, creates/stores AnimationIndexesByName dictionary with that comparer, then Object ctor. #17048 Animation ctor creates/stores actual Frames list then Object ctor. #17035 Frame ctor creates/stores actual AttackBoxes, VulnerabilityBoxes, AnchorPoints, Messages lists and AttackBoxesByName, VulnerabilityBoxesByName, AnchorPointsByName dictionaries with original default constructors (do not reuse animation-name comparer), then Object ctor. R183 consumers' dictionaries therefore require distinct actual source types and comparer semantics, no synthetic dictionary or guessed ordering.

All source typed static framework value getter/store pairs retained explicit callback contract, no CLR layout guessed; actual metadata typed collection constructors remain external genuine allocations. C false is unavailable/failed source callback or wrong identity, potentially after earlier source writes; not permission to retry or fake completion. Source only; product root not bound.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **77/77 O0 and O2**, common R185/R184/R183/R181/R178/R177/R176/R175 headers. Isolated host fixture exact complete Animator and both object source constructor orders (pre-/post-base), child ctor-before-publish, duplicate/wrong visit rejection, distinct default vs explicit nullable ID overloads, actual comparer argument only on animation-name dictionary, exact list/metadata constructors, fail every reached Basic and Data ctor callback. Opaque local refs and scalar trace, no actual object/collection/actor/asset or renderer/audio/playback. Original DLL never executed. No native/guest/root/held verification.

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
        marvel_original_animation_constructors.c test_animation_constructors.c -o /tmp/animation-constructors-test && /tmp/animation-constructors-test
    done
