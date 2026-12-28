# R194 — shared original Player.AddStates source registration body

Exact original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58 and ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original Game.exe #9582 Player.AddStates (974B) and ParisEngine #9052 Actor2d.AddStates literal ret. Generic actual source class registration body; not selected Player #9596 start state, not per-hero flattened diagnostic state table, no actual registration/activation.

Original #9582 first nonvirtual Actor2d.AddStates (actual body literal return), then exactly 41 independent FSM.AddState source occurrences. Every occurrence loads actual Player same retained _fsm, same actual Player source delegate target, original ldftn direct method or ldvirtftn actual class resolution, original State newobj, then actual #9753 AddState. Original order in this shared owner comes solely from source method token rows, 24 virtual and 17 nonvirtual. It includes the original nonnumeric ordering of LevelCelebration #9818 at source ordinal2, Land #9784 at ordinal10, Grab/AirGrab sequence before Hurt etc., FallInHole #9817 before SwapOut #9816. These are original shared class methods, not authored player/room names or a hardcoded roster.

Virtual slots require actual class-resolved source method provider, including actual inherited/overridden body. Direct slots use original MethodDef unchanged. Actual State delegate creation callback gets same object target, original MethodDef and actual resolved MethodDef; no new fake delegate, no inferred actor/name binding. Actual retained FSM source visit separately qualified per occurrence; wrong identity fails. Calls unchanged R192 original #9753 exact retained collection Add. No list reset, count assumption, duplicate guard or synthetic assignment beyond original. Actual typed FSM/Player/State delegate providers remain external. C false means unavailable/failed source callback or incorrect identity, not permission to retry partially registered source list.

Existing verified R160-era native hero class metadata remains diagnostic evidence and is not replaced or reused as actual source registration. This source implementation does not create per-hero copies. Original derived AddStates bodies remain genuinely separate (e.g. WebUsingPlayer #9970 calls #9582 then appends its own original methods; Spiderman/Venom append via that base, CosmicGhostRider distinct direct Player base). No derived registrations authored here, no duplication of Jump #9596 or actual state activation. R190 actual AddStates callback may delegate to this shared body only when actual source method resolution qualifies.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **277/277 O0 and O2**, directly links unchanged R192 C. Host fixture verifies independently recovered all 41 source method order/virtual positions and 24 genuine virtual resolution callback occurrences, actual R192 retained collection add, original nonvirtual base literal return, local abstract actual source Web Land resolution case (#9991 independently verified), unresolved virtual/incorrect FSM callback failure, and failure at every reached whole registration callback. Opaque local tokens and trace only, no actual Player, FSM, State delegate, state registration, class initialization, activation, native or gameplay proof. Original assemblies not executed; no root/guest/held work.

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
        marvel_original_player_add_states.c test_player_add_states.c "$T/marvel_original_fsm_state_requests.c" \
        -o /tmp/player-add-states-test && /tmp/player-add-states-test
    done
