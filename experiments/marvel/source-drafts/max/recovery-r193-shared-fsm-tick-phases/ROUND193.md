# R193 — shared original FSM logical PreTick/Tick/PostTick/Render phase source wrappers

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #9749 PreTick (16B), #9750 Tick (38B), #9751 PostTick (53B), #9752 Render (42B). #9752 is actual Render rather than Tick. Exact generic retained source FSM and StateStep semantics, not a selected actor or authored state. No actual state activation, tick effects, render, playback, native or held work.

- #9749 actual CanChangeBetweenTicks getter; true returns preserving HasChanged; false direct _hasChanged=false. Source has no generic clear-next or state transition.
- #9750 actual current Byte field test !=255. If non-sentinel actual _states collection and fresh current Byte field, original actual indexed State delegate then source Invoke(StateStep.Tick=1, actual dt). No count check, no generic invalid-state fallback.
- #9751 same source current/list/fresh-current delegate path, phase2 with original dt. Then independent actual CanChangeBetweenTicks getter, true setter false. Sentinel skips delegate but still reaches tail. Actual callback failure stops before tail, no synthetic cleanup. A reached delegate may update the flag; source reads it afterward, not cached before.
- #9752 same original current/list/fresh-current delegate path, phase3 with original dt literal0; no actual renderer, no output or frame. Render wrapper is logical source callback only. No actual source state body invocation in the host fixture.
- Uses same actual Byte fields, typed state collection, delegate and StateStep Int32 source callback contract as R192, actual HasChanged field setter as R191. Distinct actual source FSM/body/visit proof required. True means source occurrence completed, false means actual callback unavailable/failed, never synthetic state success or retry permission.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **20/20 O0 and O2**. Host fixture exact PreTick guard, Tick/PostTick/Render logical callback phase and dt, genuine sentinel and nullable delegate access, independent current getters (including altered second read), actual PostTick flag read/write after delegate and sentinel path, failure at every reached full PostTick callback. Opaque local references/scalar trace only; no actual FSM, actor, state activation, dispatch, audio/render/output, native/guest/held scope. Original DLL not executed.

Reproduce:

    T=../recovery-r192-shared-fsm-state-requests; F=../recovery-r191-shared-actor-fsm-constructor
    C=../recovery-r186-shared-animation-constructors; B=../recovery-r190-shared-actor2d-lifecycle
    G=../recovery-r189-shared-game-object-lifecycle; O=../recovery-r188-shared-animated-object-reset
    A=../recovery-r185-shared-animated-object-init; R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init; L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request; Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters; I=../recovery-r175-shared-animation-id-resolver
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$T" -I "$F" -I "$C" -I "$B" -I "$G" -I "$O" -I "$A" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" \
        marvel_original_fsm_tick_phases.c test_fsm_tick_phases.c -lm -o /tmp/fsm-tick-phases-test && /tmp/fsm-tick-phases-test
    done
