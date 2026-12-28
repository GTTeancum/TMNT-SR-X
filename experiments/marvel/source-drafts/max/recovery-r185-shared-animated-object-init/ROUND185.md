# R185 — shared original animated-object initialization and animation ID binding

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #17760 AnimatedGameObject.Init, #17853 BasicAnimatedGameObject.Init, #17764/#17861 Uninit. Genuine original class lifecycle and source registration, not an authored stage or actor. Directly links unchanged R184/R183/R181/R178/R176/R175 source C.

- #17760 original nonvirtual GameObject2d.Init first (external actual base owner), fresh actual AnimatedGameObject.Animator then original #16898 Init (R183). Fresh actual Animator read for each separate actual event accessor: AnimationStringMessageTriggered add with same actual object target and source ldftn #17761, then AnimationCustomMessageTriggered add with same target #17762. This is metadata registration only, no event execution, no synthetic delegate or handler.
- #17853 same original base Init, actual BasicAnimatedGameObject.Animator followed by actual virtual AnimationSet; original #16842 AnimationSetPath setter (R184, actual typed loader stays external). Fresh actual Animator and R183 #16898 Init. Two independent Animator reads for source string/custom event add delegates targeting same object with actual ldftn #17854/#17855. Then actual retained _animation ID field before fresh Animator read, original #16780 BaseAnimationCollectionID.Source setter (R175; actual event/cache invalidation/typed SourceData). Next independent retained _animationTexture ID and fresh Animator, same source setter. Actual animation versus texture cache virtual resolution remains genuine R175 data/type, not inferred class/field.
- #17764/#17861 actual Animator getter and original #16899 Uninit literal-return (R183), then actual GameObject2d.Uninit base callback. No forced event removal/release or reset absent from original.
- Each nested actual Animator/ID source call uses actual receiver and qualified child occurrence, distinct from retained AnimatedGameObject source visit; wrong identity fails. Actual original base owner, Animator reference, event registration, typed load, data and ID providers remain external. No active integration. C false means unavailable/failed provider and possible partial effects, never synthetic success or retry/rollback.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **76/76 O0 and O2**, actual unchanged R184/R183/R181/R178/R176/R175 C linked. Host fixture exact two class init/uninit chronologies, distinct original event method IDs and same actual target mapping, Basic null AnimationSet genuine no-load branch with retained data and actual R183 data-init guard, both real shared R175 SetSource/cache method paths and prior same-source remove/re-add, wrong nested visit rejection, every reached Basic callback failure. Opaque reference tokens/state trace only, not actual objects, asset load, source event registration or execution, actor, render/audio/playback or native. Original DLL not executed; no root/guest/held scope.

Reproduce:

    R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    I=../recovery-r175-shared-animation-id-resolver
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" \
        marvel_original_animated_object_init.c test_animated_object_init.c \
        "$R/marvel_original_animation_metadata_registration.c" "$M/marvel_original_animation_metadata_init.c" \
        "$L/marvel_original_animator_data_lifecycle.c" "$S/marvel_original_animator_setters.c" \
        "$Q/marvel_original_animator_query.c" "$I/marvel_original_animation_id.c" \
        -o /tmp/animated-object-init-test && /tmp/animated-object-init-test
    done
