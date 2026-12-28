# R190 — shared original Actor2d Init/Uninit/Reset source lifecycle

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #9051 Actor2d.Init (38B), #9060 Actor2d.Uninit (44B), #9061 Actor2d.Reset (115B). Generic shared retained actor source lifecycle, not selected hero or authored room/body. No actual actor, body, FSM, collision, renderer, audio, playback, asset load, native or held work.

- #9051 original actual virtual CreateBody first (external actual class-resolved body source provider), actual _fsm then actual FSM.Init, original ParisObject.Initialized (fresh after FSM Init), only false actual virtual AddStates (external actual original resolved method, not invented state registrations). Then nonvirtual AnimatedGameObject.Init #17760, direct R185 source body composition; its base call binds to exact R189 GameObject2d.Init→ParisObject.Init.
- #9060 nonvirtual AnimatedGameObject.Uninit #17764 via R185 and exact R189 base return, then actual _fsm.Uninit. Actual BodyComponent test; genuine null returns; present fresh actual BodyComponent and source Destroy, then actual BodyComponent setter null. No earlier body destroy, actor removal or duplicate disposal.
- #9061 nonvirtual AnimatedGameObject.Reset #17765 via R188 and exact R189 base return, direct _timeOffGround=0, actual virtual FaceRightOnStart then actual virtual HorizontalFlipped=!value (source repeats this after AnimatedGameObject.Reset, not optimized away). Actual BodyComponent test. Null genuine return. Present independently reacquires actual BodyComponent for source Reset, then same source body's Enabled setter with actual StartActive, then FallThru=false, then actual actor Position and body Position setter, then actual BodyComponent.Displacement and Enabled=true. Exactly six BodyComponent reads including initial test; no invented movement, physics, reset simulation, or replacement body.

C/H directly calls unchanged R185/R188 source bodies and uses common genuine object/visit/Vec3 contracts. Those shared AnimatedGameObject owners must bind their nonvirtual GameObject2d base callbacks to qualified R189 source bodies (fixture directly links and invokes actual R189 C); actual FSM, body, actor fields and virtual class-specific providers remain external. No active binding. C false means original source unavailable/failed, possibly after earlier real effects, not synthetic source completion or permission to retry.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **93/93 O0 and O2** actual R189/R188/R185/R184/R183/R181/R178/R176/R175 C linked. Fixture original complete Actor2d→AnimatedGameObject→GameObject2d→ParisObject source lifecycle callbacks in order, noninitialized vs retained initialized pool branch, body present vs null reset/uninit, six genuine provider access occurrences, wrong nested Animator visit, failure at every reached full body-reset callback. Opaque local references/scalar trace only, no actual actor, body/FSM, collision, events, native or gameplay. Original DLL never executed.

Reproduce:

    G=../recovery-r189-shared-game-object-lifecycle
    O=../recovery-r188-shared-animated-object-reset
    A=../recovery-r185-shared-animated-object-init
    R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    I=../recovery-r175-shared-animation-id-resolver
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$G" -I "$O" -I "$A" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" \
        marvel_original_actor2d_lifecycle.c test_actor2d_lifecycle.c "$G/marvel_original_game_object_lifecycle.c" \
        "$O/marvel_original_animated_object_reset.c" "$A/marvel_original_animated_object_init.c" \
        "$R/marvel_original_animation_metadata_registration.c" "$M/marvel_original_animation_metadata_init.c" \
        "$L/marvel_original_animator_data_lifecycle.c" "$S/marvel_original_animator_setters.c" \
        "$Q/marvel_original_animator_query.c" "$I/marvel_original_animation_id.c" \
        -o /tmp/actor2d-lifecycle-test && /tmp/actor2d-lifecycle-test
    done
